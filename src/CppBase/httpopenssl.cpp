/*
Copyright 2022 João Elson
jetmorju@gmail.com

Web-site: https://cppbrasil.com.br

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/


#include "httpopenssl.h"

#include <QHostAddress>

namespace {

void closeSocket(HttpOpenSSL::TSocket sock)
{
#ifdef _WIN32
    closesocket(sock);
#else
    close(sock);
#endif
}

#ifdef _WIN32
const HttpOpenSSL::TSocket INVALID_SOCK = INVALID_SOCKET;
#else
const HttpOpenSSL::TSocket INVALID_SOCK = -1;
#endif

}

HttpOpenSSL::HttpOpenSSL(const CppCrypto* crypto, const int &timeout,
                         const bool &verifyMode) : HttpClient(crypto)
{
    this->m_timeout = timeout;
    this->m_verifyMode = verifyMode;

    //pkey
    QByteArray _pkeyDER = crypto->get_pkeyDER();
    BIO *_bpkey = BIO_new_mem_buf(_pkeyDER.data(), _pkeyDER.length());
    if (!(m_pkey =  d2i_PrivateKey_bio(_bpkey, NULL)))
    {
        emit errorOccurred("Erro ao obter chave privada de streaming.");
    }
    BIO_free(_bpkey);

    //cert
    QByteArray _certDER = crypto->get_certDER();
    BIO *_bcert = BIO_new_mem_buf(_certDER.data(), _certDER.length());
    if (!(m_cert =  d2i_X509_bio(_bcert, NULL)))
    {
        emit errorOccurred("Erro ao obter chave publica de streaming.");
    }
    BIO_free(_bcert);

    //CA certs
    m_ca = sk_X509_new_null();
    foreach (const QByteArray &item, this->m_crypto->get_caDER())
    {
        BIO *_biocert = BIO_new_mem_buf(item.data(), item.length());
        X509 *_cert = NULL;
        if (!(_cert = d2i_X509_bio(_biocert, NULL)))
        {
            emit errorOccurred("Erro ao obter certificado AC de streaming.");
            BIO_free(_biocert);
            break;
        }
        sk_X509_push(m_ca, X509_dup(_cert));
        BIO_free(_biocert);
        X509_free(_cert);
    }

}

HttpOpenSSL::~HttpOpenSSL()
{
    if (this->m_pkey != NULL)
        EVP_PKEY_free(this->m_pkey);
    if (m_cert != NULL)
        X509_free(m_cert);
    if (m_ca != NULL)
        sk_X509_pop_free(m_ca, X509_free);
}

QByteArray HttpOpenSSL::send(const QByteArray &host, const QByteArray &data)
{
    this->m_data.clear();

    //host, porta e caminho vêm da URL do webservice (porta padrão 443)
    const QUrl _url(QString::fromUtf8(host.trimmed()));
    if (!_url.isValid() || (_url.scheme().toLower() != QLatin1String("https")) || _url.host().isEmpty())
    {
        emit errorOccurred("Endereço do webservice inválido: " + QString::fromUtf8(host));
        return "";
    }
    const QByteArray _h = _url.host(QUrl::FullyEncoded).toUtf8();
    const bool _isIp = !QHostAddress(_url.host()).isNull();

#ifdef _WIN32
    WSADATA _wsaData;
    if (WSAStartup(MAKEWORD(2,2), &_wsaData) != 0)
    {
        emit errorOccurred("Erro ao iniciar o Winsock.");
        return "";
    }
    struct WsaGuard { ~WsaGuard() { WSACleanup(); } } _wsaGuard;
#endif

    //timeout de envio e leitura (mesmo padrão do HttpQt)
    const int _timeout = (this->m_timeout > 0) ? this->m_timeout : 15000;
    TSocket _sock = connectHost(_h, _url.port(443), _timeout);
    if (_sock == INVALID_SOCK)
        return "";
    //fecha o socket em qualquer retorno
    std::unique_ptr<TSocket, void(*)(TSocket*)> _sockGuard(&_sock, [](TSocket *s) { closeSocket(*s); });

    OPENSSL_init_ssl(OPENSSL_INIT_LOAD_CONFIG |
                     OPENSSL_INIT_LOAD_SSL_STRINGS |
                     OPENSSL_INIT_LOAD_CRYPTO_STRINGS, NULL);
    std::unique_ptr<SSL_CTX, decltype(&SSL_CTX_free)> _ctx(SSL_CTX_new(TLS_client_method()), SSL_CTX_free);
    if (!_ctx)
    {
        emit errorOccurred("Erro ao criar contexto SSL.");
        return "";
    }
#ifdef SSL_OP_IGNORE_UNEXPECTED_EOF
    //servidores que fecham a conexão sem close_notify
    SSL_CTX_set_options(_ctx.get(), SSL_OP_IGNORE_UNEXPECTED_EOF);
#endif
    //versão única pedida em set_protocoloSSL; as demais opções usam o padrão do OpenSSL
    const int _versao = (this->m_protocol == QSsl::TlsV1_2) ? TLS1_2_VERSION :
                        (this->m_protocol == QSsl::TlsV1_3) ? TLS1_3_VERSION : 0;
    if (_versao != 0)
    {
        SSL_CTX_set_min_proto_version(_ctx.get(), _versao);
        SSL_CTX_set_max_proto_version(_ctx.get(), _versao);
    }
    if (SSL_CTX_use_cert_and_key(_ctx.get(), m_cert, m_pkey, m_ca, 0) != 1)
    {
        emit errorOccurred("Erro ao carregar certificado na conexão SSL.");
        return "";
    }

    std::unique_ptr<SSL, decltype(&SSL_free)> _ssl(SSL_new(_ctx.get()), SSL_free);
    if (!_ssl)
    {
        emit errorOccurred("Erro ao criar SSL.");
        return "";
    }

    SSL_set_fd(_ssl.get(), static_cast<int>(_sock));
    if (!_isIp)
        SSL_set_tlsext_host_name(_ssl.get(), _h.constData()); //SNI
    if (!configVerify(_ctx.get(), _ssl.get(), _h))
        return "";

    ERR_clear_error();
    int _ret = SSL_connect(_ssl.get());
    if (_ret <= 0)
    {
        int _err = SSL_get_error(_ssl.get(), _ret);
        const long _verify = SSL_get_verify_result(_ssl.get());
        if (this->m_verifyMode && (_verify != X509_V_OK))
        {
            emit errorOccurred("Certificado do servidor " + QString::fromUtf8(_h) + " não confiável: " +
                               QString::fromUtf8(X509_verify_cert_error_string(_verify)) +
                               " (" + QString::number(_verify) + ").");
            return "";
        }
        QString _detail = getSslErrorText();
        emit errorOccurred("Erro ao criar conexão SSL :" + QString::number(_err) + " - " + getErrorName(_err) +
                           (_detail.isEmpty() ? QString() : " - " + _detail));
        return "";
    }

    if (sendPacket(_ssl.get(), getCommand(_url, data)))
        receivePacket(_ssl.get());

    SSL_shutdown(_ssl.get());

    return this->m_data;
}

HttpOpenSSL::TSocket HttpOpenSSL::connectHost(const QByteArray &host, const int &port, const int &timeout)
{
    //getaddrinfo: IPv4 e IPv6, tenta cada endereço retornado até conectar
    struct addrinfo _hints;
    memset(&_hints, 0, sizeof(_hints));
    _hints.ai_family = AF_UNSPEC;
    _hints.ai_socktype = SOCK_STREAM;
    _hints.ai_protocol = IPPROTO_TCP;
    struct addrinfo *_res = NULL;
    const int _rc = getaddrinfo(host.constData(), QByteArray::number(port).constData(), &_hints, &_res);
    if ((_rc != 0) || (_res == NULL))
    {
#ifdef _WIN32
        const QString _msg = "código " + QString::number(_rc);
#else
        const QString _msg = QString::fromLocal8Bit(gai_strerror(_rc));
#endif
        emit errorOccurred("Erro ao identificar o host " + QString::fromUtf8(host) + ": " + _msg + ".");
        return INVALID_SOCK;
    }

#ifdef _WIN32
    DWORD _tv = timeout;
#else
    struct timeval _tv;
    _tv.tv_sec = timeout / 1000;
    _tv.tv_usec = (timeout % 1000) * 1000;
#endif

    TSocket _sock = INVALID_SOCK;
    for (struct addrinfo *_ai = _res; _ai != NULL; _ai = _ai->ai_next)
    {
        _sock = socket(_ai->ai_family, _ai->ai_socktype, _ai->ai_protocol);
        if (_sock == INVALID_SOCK)
            continue;
        setsockopt(_sock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&_tv, sizeof(_tv));
        setsockopt(_sock, SOL_SOCKET, SO_SNDTIMEO, (const char *)&_tv, sizeof(_tv));
        if (::connect(_sock, _ai->ai_addr, static_cast<int>(_ai->ai_addrlen)) == 0)
            break;
        closeSocket(_sock);
        _sock = INVALID_SOCK;
    }
    freeaddrinfo(_res);

    if (_sock == INVALID_SOCK)
        emit errorOccurred("Erro ao conectar ao servidor " + QString::fromUtf8(host) + ":" + QString::number(port) + ".");
    return _sock;
}

bool HttpOpenSSL::configVerify(SSL_CTX *ctx, SSL *ssl, const QByteArray &host)
{
    //mesmo parâmetro do HttpQt: ConfWebServices::set_verificarSslSocket
    if (!this->m_verifyMode)
    {
        SSL_set_verify(ssl, SSL_VERIFY_NONE, NULL);
        return true;
    }

    //raízes confiáveis do sistema; falha aqui não é fatal, a cadeia do A1 completa abaixo
    SSL_CTX_set_default_verify_paths(ctx);
#if defined(_WIN32) && (OPENSSL_VERSION_NUMBER >= 0x30200000L)
    SSL_CTX_load_verify_store(ctx, "org.openssl.winstore:");
#endif
    //cadeia do certificado A1 (ICP-Brasil), que costuma faltar no repositório do sistema
    X509_STORE *_store = SSL_CTX_get_cert_store(ctx);
    for (int i = 0; i < sk_X509_num(m_ca); ++i)
        X509_STORE_add_cert(_store, sk_X509_value(m_ca, i));
    //AC intermediária da cadeia do A1 vale como âncora mesmo sem a raiz
    X509_STORE_set_flags(_store, X509_V_FLAG_PARTIAL_CHAIN);
    ERR_clear_error();

    //confere o nome (ou IP) do servidor no certificado
    X509_VERIFY_PARAM *_param = SSL_get0_param(ssl);
    X509_VERIFY_PARAM_set_hostflags(_param, X509_CHECK_FLAG_NO_PARTIAL_WILDCARDS);
    const int _ok = QHostAddress(QString::fromUtf8(host)).isNull()
                    ? SSL_set1_host(ssl, host.constData())
                    : X509_VERIFY_PARAM_set1_ip_asc(_param, host.constData());
    if (_ok != 1)
    {
        emit errorOccurred("Erro ao configurar a verificação do certificado do servidor " + QString::fromUtf8(host) + ".");
        return false;
    }
    SSL_set_verify(ssl, SSL_VERIFY_PEER, NULL);
    return true;
}

bool HttpOpenSSL::sendPacket(SSL *ssl, const QByteArray &buf)
{
    int _len = SSL_write(ssl, buf.constData(), buf.size());
    if (_len <= 0)
    {
        int _err = SSL_get_error(ssl, _len);
        emit errorOccurred("Erro ao enviar dados :" + QString::number(_err) + " - " + getErrorName(_err));
        return false;
    }
    return true;
}

void HttpOpenSSL::receivePacket(SSL *ssl)
{
    int _len;
    int _err = SSL_ERROR_NONE;
    bool _timedOut = false;
    QByteArray _data;
    QByteArray _buf;
    _buf.resize(1024 * 8);
    //lê até o fim da resposta: Content-Length completo, último chunk ou conexão fechada
    while (!responseComplete(_data))
    {
        _len = SSL_read(ssl, _buf.data(), _buf.size());
        if (_len <= 0)
        {
#ifdef _WIN32
            //no Winsock o SO_RCVTIMEO expirado retorna WSAETIMEDOUT, que o OpenSSL informa
            //como SSL_ERROR_SYSCALL; ler antes de qualquer outra chamada
            const int _sysErr = WSAGetLastError();
#endif
            _err = SSL_get_error(ssl, _len);
#ifdef _WIN32
            _timedOut = (_err == SSL_ERROR_SYSCALL) && (_sysErr == WSAETIMEDOUT);
#endif
            break;
        }
        _data.append(_buf.constData(), _len);
    }

    if (_timedOut || (_err == SSL_ERROR_WANT_READ) || (_err == SSL_ERROR_WANT_WRITE))
    {
        //socket bloqueante: só acontece quando o SO_RCVTIMEO expira
        emit errorOccurred("Erro ao ler dados retornados: tempo de resposta esgotado (timeout).");
        return;
    }
    if ((_err != SSL_ERROR_NONE) && (_err != SSL_ERROR_ZERO_RETURN))
    {
        emit errorOccurred("Erro ao ler dados retornados :" + QString::number(_err) + " - " + getErrorName(_err));
        return;
    }

    int _end = _data.indexOf("\r\n\r\n");
    if (_end < 0)
    {
        emit errorOccurred("Erro ao ler dados retornados: resposta HTTP incompleta.");
        return;
    }

    QByteArray _body = _data.mid(_end + 4);
    if (headerValue(_data.left(_end), "Transfer-Encoding").toLower().contains("chunked"))
        _body = decodeChunked(_body);

    this->m_data.append(_body.trimmed());
}

bool HttpOpenSSL::responseComplete(const QByteArray &data)
{
    int _end = data.indexOf("\r\n\r\n");
    if (_end < 0)
        return false;

    QByteArray _header = data.left(_end);
    int _sizeBody = data.size() - (_end + 4);

    if (headerValue(_header, "Transfer-Encoding").toLower().contains("chunked"))
        return data.endsWith("\r\n0\r\n\r\n") || (_sizeBody >= 5 && data.mid(_end + 4).startsWith("0\r\n\r\n"));

    bool _ok = false;
    int _length = headerValue(_header, "Content-Length").toInt(&_ok);
    if (_ok)
        return _sizeBody >= _length;

    return false; //sem tamanho: lê até o servidor fechar a conexão
}

QByteArray HttpOpenSSL::headerValue(const QByteArray &header, const QByteArray &name)
{
    const QList<QByteArray> _lines = header.split('\n');
    for (const QByteArray &_line : _lines)
    {
        int _i = _line.indexOf(':');
        if ((_i > 0) && (_line.left(_i).trimmed().toLower() == name.toLower()))
            return _line.mid(_i + 1).trimmed();
    }
    return QByteArray();
}

QByteArray HttpOpenSSL::decodeChunked(const QByteArray &body)
{
    QByteArray _res;
    int _pos = 0;
    while (_pos < body.size())
    {
        int _eol = body.indexOf("\r\n", _pos);
        if (_eol < 0)
            break;
        bool _ok = false;
        //tamanho em hexa, podendo ter extensões depois de ';'
        int _size = body.mid(_pos, _eol - _pos).split(';').first().trimmed().toInt(&_ok, 16);
        if (!_ok || _size <= 0)
            break;
        _res.append(body.mid(_eol + 2, _size));
        _pos = _eol + 2 + _size + 2;
    }
    return _res;
}

QByteArray HttpOpenSSL::getCommand(const QUrl &url, const QByteArray &data)
{
    QByteArray _http;

    QByteArray _path = url.path(QUrl::FullyEncoded).toUtf8();
    if (_path.isEmpty())
        _path = "/";
    if (url.hasQuery())
        _path += "?" + url.query(QUrl::FullyEncoded).toUtf8();

    //IPv6 literal vai entre colchetes; porta só quando não for a padrão
    QByteArray _host = url.host(QUrl::FullyEncoded).toUtf8();
    if (_host.contains(':'))
        _host = "[" + _host + "]";
    if (url.port(443) != 443)
        _host += ":" + QByteArray::number(url.port());

    _http.append("POST " + _path + " HTTP/1.1\r\n");
    _http.append("Host: " + _host + "\r\n");
    _http.append("Content-Type: " + m_contentType + "\r\n");
    _http.append("Content-Length: " + QByteArray::number(data.size()) + "\r\n");
    _http.append("Connection: close\r\n\r\n");
    _http.append(data);

    return _http;
}

QString HttpOpenSSL::getSslErrorText()
{
    QString _txt;
    char _buf[256];
    unsigned long _e;
    while ((_e = ERR_get_error()) != 0)
    {
        ERR_error_string_n(_e, _buf, sizeof(_buf));
        if (!_txt.isEmpty())
            _txt += "; ";
        _txt += QString::fromUtf8(_buf);
    }
    return _txt;
}

QString HttpOpenSSL::getErrorName(const int &err)
{
    QString _erroName;
    switch (err)
    {
        case SSL_ERROR_SSL:
            _erroName = "SSL_ERROR_SSL";
            break;
        case SSL_ERROR_WANT_READ:
            _erroName = "SSL_ERROR_WANT_READ";
            break;
        case SSL_ERROR_WANT_WRITE:
            _erroName = "SSL_ERROR_WANT_WRITE";
            break;
        case SSL_ERROR_WANT_X509_LOOKUP:
            _erroName = "SSL_ERROR_WANT_X509_LOOKUP";
            break;
        case SSL_ERROR_SYSCALL:
            _erroName = "SSL_ERROR_SYSCALL";
            break;
        case SSL_ERROR_ZERO_RETURN:
            _erroName = "SSL_ERROR_ZERO_RETURN";
            break;
        case SSL_ERROR_WANT_CONNECT:
            _erroName = "SSL_ERROR_WANT_CONNECT";
            break;
        case SSL_ERROR_WANT_ACCEPT:
            _erroName = "SSL_ERROR_WANT_ACCEPT";
            break;
        case SSL_ERROR_WANT_ASYNC:
            _erroName = "SSL_ERROR_WANT_ASYNC";
            break;
        case SSL_ERROR_WANT_ASYNC_JOB:
            _erroName = "SSL_ERROR_WANT_ASYNC_JOB";
            break;
        case SSL_ERROR_WANT_CLIENT_HELLO_CB:
            _erroName = "SSL_ERROR_WANT_CLIENT_HELLO_CB";
            break;
        default:
            _erroName = "SSL_ERROR_UNIDENTIFIED";
    }

    return _erroName;
}

