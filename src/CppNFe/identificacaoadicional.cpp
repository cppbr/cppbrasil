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

#include "identificacaoadicional.h"

void GIdentificacaoAdicional::clear()
{
    m_CPFAdicional.clear();
    m_CNPJAdicional.clear();
}

bool GIdentificacaoAdicional::isEmpty() const
{
    return m_CPFAdicional.isEmpty() &&
           m_CNPJAdicional.isEmpty();
}

QString GIdentificacaoAdicional::get_CPFAdicional() const
{
    return m_CPFAdicional;
}

void GIdentificacaoAdicional::set_CPFAdicional(const QString &CPFAdicional)
{
    m_CPFAdicional = CPFAdicional;
}

QString GIdentificacaoAdicional::get_CNPJAdicional() const
{
    return m_CNPJAdicional;
}

void GIdentificacaoAdicional::set_CNPJAdicional(const QString &CNPJAdicional)
{
    m_CNPJAdicional = CNPJAdicional;
}
