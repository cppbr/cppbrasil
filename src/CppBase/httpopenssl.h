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


#ifndef HTTPOPENSSL_H
#define HTTPOPENSSL_H

#include <QObject>
#include <QUrl>
#include <memory>
#include <QDebug>
#ifdef __linux__
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#elif _WIN32
#ifndef WIN32_LEAN_AND_MEAN
 #define WIN32_LEAN_AND_MEAN
#endif
//sem as macros min/max do windows.h, que quebram std::min/std::max nos headers do Qt.
#ifndef NOMINMAX
 #define NOMINMAX
#endif
#include <iostream>
#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#endif
#include <openssl/bio.h>
#include <openssl/asn1.h>
#include <openssl/conf.h>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include <openssl/x509v3.h>
#include <CppBase/cppbrasil_global.h>
#include <CppBase/httpclient.h>
#include <CppBase/cppcrypto.h>
#include <CppBase/cpputility.h>

class CPPBASE_EXPORT HttpOpenSSL : public HttpClient
{
    Q_OBJECT
public:
    HttpOpenSSL(const CppCrypto* crypto, const int &timeout = 0,
                const bool &verifyMode = true);
    ~HttpOpenSSL();

    virtual QByteArray send(const QByteArray &host, const QByteArray &data);

#ifdef _WIN32
    typedef SOCKET TSocket;
#else
    typedef int TSocket;
#endif

private:
    EVP_PKEY *m_pkey = NULL;
    X509 *m_cert = NULL;
    STACK_OF(X509) *m_ca = NULL;
    TSocket connectHost(const QByteArray &host, const int &port, const int &timeout);
    bool configVerify(SSL_CTX *ctx, SSL *ssl, const QByteArray &host);
    bool sendPacket(SSL *ssl, const QByteArray &buf);
    void receivePacket(SSL *ssl);
    bool responseComplete(const QByteArray &data);
    QByteArray headerValue(const QByteArray &header, const QByteArray &name);
    QByteArray decodeChunked(const QByteArray &body);
    QByteArray getCommand(const QUrl &url, const QByteArray &data);
    QString getErrorName(const int &err);
    QString getSslErrorText();
};

#endif // HTTPOPENSSL_H
