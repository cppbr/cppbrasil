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

#ifndef IDENTPROD_H
#define IDENTPROD_H

#include <QStringList>
#include <CppNFe/convnf.h>
#include <CppBase/cppbrasil_global.h>

//LC01 - Identificação do produto (NT 2025.002 v1.60).
//A NT prevê até 500 cIdentProd; o XSD de 14/12/2026 ainda aceita apenas um.
class CPPNFE_EXPORT IdentProd
{
public:
    void clear();
    bool isEmpty() const;
    TpIdentProd get_tpIdentProd() const;
    void set_tpIdentProd(const TpIdentProd &tpIdentProd);
    QStringList get_cIdentProd() const;
    void set_cIdentProd(const QStringList &cIdentProd);
    void add_cIdentProd(const QString &cIdentProd);
    IndAutomotor get_indAutomotor() const;
    void set_indAutomotor(const IndAutomotor &indAutomotor);

private:
    TpIdentProd m_tpIdentProd = TpIdentProd::None;
    QStringList m_cIdentProd;
    IndAutomotor m_indAutomotor = IndAutomotor::None;
};

#endif // IDENTPROD_H
