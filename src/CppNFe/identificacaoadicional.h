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

#ifndef IDENTIFICACAOADICIONAL_H
#define IDENTIFICACAOADICIONAL_H

#include <QString>
#include <CppBase/cppbrasil_global.h>

//C23 / E21 - Identificação adicional do emitente ou do destinatário (NT 2025.002 v1.60).
//Informar apenas um: o CPF quando a identificação principal for CNPJ, ou o CNPJ quando for CPF.
class CPPNFE_EXPORT GIdentificacaoAdicional
{
public:
    void clear();
    bool isEmpty() const;
    QString get_CPFAdicional() const;
    void set_CPFAdicional(const QString &CPFAdicional);
    QString get_CNPJAdicional() const;
    void set_CNPJAdicional(const QString &CNPJAdicional);

private:
    QString m_CPFAdicional;
    QString m_CNPJAdicional;
};

#endif // IDENTIFICACAOADICIONAL_H
