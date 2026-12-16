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

#include "identprod.h"

void IdentProd::clear()
{
    m_tpIdentProd = TpIdentProd::None;
    m_cIdentProd.clear();
    m_indAutomotor = IndAutomotor::None;
}

bool IdentProd::isEmpty() const
{
    return m_tpIdentProd == TpIdentProd::None &&
           m_cIdentProd.isEmpty() &&
           m_indAutomotor == IndAutomotor::None;
}

TpIdentProd IdentProd::get_tpIdentProd() const
{
    return m_tpIdentProd;
}

void IdentProd::set_tpIdentProd(const TpIdentProd &tpIdentProd)
{
    m_tpIdentProd = tpIdentProd;
}

QStringList IdentProd::get_cIdentProd() const
{
    return m_cIdentProd;
}

void IdentProd::set_cIdentProd(const QStringList &cIdentProd)
{
    m_cIdentProd = cIdentProd;
}

void IdentProd::add_cIdentProd(const QString &cIdentProd)
{
    m_cIdentProd.append(cIdentProd);
}

IndAutomotor IdentProd::get_indAutomotor() const
{
    return m_indAutomotor;
}

void IdentProd::set_indAutomotor(const IndAutomotor &indAutomotor)
{
    m_indAutomotor = indAutomotor;
}
