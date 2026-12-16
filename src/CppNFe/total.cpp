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


#include "total.h"

Total::Total(): ICMSTot(new IcmsTot), ISSQNtot(new IssQNtot), retTrib(new RetTrib),
    ISTot(new IsTot), IBSCBSTot(new IbsCbsTot)
{
}

Total::~Total()
{
}

void Total::clear()
{
    this->ICMSTot->clear();
    this->ISSQNtot->clear();
    this->retTrib->clear();
    this->ISTot->clear();
    this->IBSCBSTot->clear();
    this->m_vNFTot = 0.0;
    this->m_vProdLiqTotInformado = false;
    this->m_vProdLiqTot = 0.0;
}

bool Total::has_vProdLiqTot() const
{
    return this->m_vProdLiqTotInformado;
}

double Total::get_vProdLiqTot() const
{
    return this->m_vProdLiqTot;
}

void Total::set_vProdLiqTot(const double &vProdLiqTot)
{
    this->m_vProdLiqTotInformado = true;
    this->m_vProdLiqTot = vProdLiqTot;
}

double Total::get_vNFTot() const
{
    return this->m_vNFTot;
}

void Total::set_vNFTot(const double &vNFTot)
{
    this->m_vNFTot = vNFTot;
}
