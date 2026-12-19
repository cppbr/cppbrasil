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


#include "httpqt.h"
#include <memory>

HttpQt::HttpQt(const CppCrypto* crypto, const QNetworkProxy &proxy,
               const QSsl::SslProtocol &protocol, const int &timeout,
               const bool &verifyMode) :
  HttpClient(crypto, proxy, protocol, timeout, verifyMode)
{
}

HttpQt::~HttpQt()
{
}

QByteArray HttpQt::send(const QByteArray &host, const QByteArray &data)
{
    this->m_data.clear();
    this->m_sslError = false;
    //default 15 segundos
    int _timeout = (this->m_timeout > 0) ? this->m_timeout : 15000;
    std::unique_ptr<QNetworkRequest> _request(new QNetworkRequest(QUrl(host)));
    configSSL(_request.get());
    //o Qt negocia HTTP/2 por padrão; há servidores da SEFAZ (ex.: SVC-AN) que recusam o POST
    //nesse protocolo e exigem HTTP/1.1
    _request->setAttribute(QNetworkRequest::Http2AllowedAttribute, false);
    _request->setTransferTimeout(_timeout);
    _request->setHeader(QNetworkRequest::ContentTypeHeader, m_contentType);

    std::unique_ptr<QNetworkAccessManager> _manager(new QNetworkAccessManager(this));
    configProxy(_manager.get());
    _manager->setTransferTimeout(_timeout);
    connect(_manager.get(), &QNetworkAccessManager::sslErrors, this, &HttpQt::sslErrors);
    connect(_manager.get(), &QNetworkAccessManager::finished, this, &HttpQt::finished);

    QEventLoop _loop;
    QNetworkReply* _reply = _manager->post(*_request,data);
    connect(_reply, &QNetworkReply::finished, this, &HttpQt::replyfinished);
    connect(_reply, &QNetworkReply::finished, &_loop, &QEventLoop::quit);
    _loop.exec();

    _manager->clearAccessCache();
    _manager->clearConnectionCache();

    return this->m_data;
}

void HttpQt::configSSL(QNetworkRequest *request)
{
    QSslKey _qKey = QSslKey(this->m_crypto->get_pkeyDER(), QSsl::Rsa, QSsl::Der);

    QSslCertificate _qCert;
    _qCert = QSslCertificate(this->m_crypto->get_certDER(), QSsl::Der);

    QList<QSslCertificate> _qCaCerts;
    //QList<QByteArray> caList(m_crypto->get_caDER()); cria uma cópia, optei por pegar o endereço
    foreach (const QByteArray &item, this->m_crypto->get_caDER()) {
        _qCaCerts << QSslCertificate(item, QSsl::Der);
    }
    QSslConfiguration _sslConfig = QSslConfiguration::defaultConfiguration();
    _sslConfig.setLocalCertificate(_qCert);
    _sslConfig.setPrivateKey(_qKey);
    //mantém as raízes do sistema e acrescenta a cadeia do certificado A1 (ICP-Brasil)
    _sslConfig.addCaCertificates(_qCaCerts);
    //pegar configuração do protocolo
    _sslConfig.setProtocol(this->m_protocol);
    //ConfWebServices::set_verificarSslSocket: ligado, confere a cadeia e o nome do servidor
    //e recusa a conexão em caso de erro (ver sslErrors); desligado, não verifica nada
    _sslConfig.setPeerVerifyMode(this->m_verifyMode ? QSslSocket::VerifyPeer : QSslSocket::VerifyNone);
    //configura request
    request->setSslConfiguration(_sslConfig);
}

void HttpQt::configProxy(QNetworkAccessManager *manager)
{
    //config proxy
    if ((!this->m_proxy.hostName().isEmpty()) ||
        (this->m_proxy.port() != 0) ||
        (!this->m_proxy.user().isEmpty()) ||
        (!this->m_proxy.password().isEmpty()) )
    {
        manager->setProxy(this->m_proxy);
    }
}

void HttpQt::replyfinished()
{
    this->m_data.clear();
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply)
        return;
    this->m_data.append(reply->readAll());
    //erro de transporte (sem resposta HTTP): host, conexão, timeout, SSL. Resposta HTTP com
    //erro (ex.: SOAP Fault com status 500) segue com o corpo para o tratamento do retorno.
    if ((reply->error() != QNetworkReply::NoError) && !m_sslError &&
        !reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).isValid())
        emit errorOccurred("Erro de comunicação com " + reply->url().host() + ": " + reply->errorString());
}


void HttpQt::sslErrors(QNetworkReply *reply, const QList<QSslError> &errors)
{
    //mesmo com VerifyNone o Qt reporta o nome divergente: sem verificação, ignora
    if (!this->m_verifyMode)
    {
        reply->ignoreSslErrors();
        return;
    }
    //verificação ligada: recusa a conexão
    QStringList _err;
    for (const QSslError &e : errors)
        _err << e.errorString();
    m_sslError = true;
    emit errorOccurred("Certificado do servidor " + reply->url().host() + " não confiável: " +
                       _err.join("; ") + ".");
}

void HttpQt::finished(QNetworkReply *reply)
{
    // after all of your processing
    reply->deleteLater();
}
