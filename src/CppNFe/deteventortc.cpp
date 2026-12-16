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

#include "deteventortc.h"

//------------------------------------------------------------------------
// GControleEstoqueConsumo class
//------------------------------------------------------------------------

GControleEstoqueConsumo::GControleEstoqueConsumo(): m_qtde(0.0)
{

}

GControleEstoqueConsumo::~GControleEstoqueConsumo()
{

}

void GControleEstoqueConsumo::clear()
{
    this->m_qtde = 0.0;
    this->m_unidade = QString();
}

double GControleEstoqueConsumo::get_qtde() const
{
    return this->m_qtde;
}

void GControleEstoqueConsumo::set_qtde(const double &qtde)
{
    this->m_qtde = qtde;
}

QString GControleEstoqueConsumo::get_unidade() const
{
    return this->m_unidade;
}

void GControleEstoqueConsumo::set_unidade(const QString &unidade)
{
    this->m_unidade = unidade;
}


//------------------------------------------------------------------------
// GConsumo class
//------------------------------------------------------------------------

GConsumo::GConsumo(): gControleEstoque(new GControleEstoqueConsumo()), m_nItem(0), m_vIBS(0.0), m_vCBS(0.0)
{

}

GConsumo::~GConsumo()
{

}

void GConsumo::clear()
{
    this->m_nItem = 0;
    this->m_vIBS = 0.0;
    this->m_vCBS = 0.0;
    this->gControleEstoque->clear();
}

int GConsumo::get_nItem() const
{
    return this->m_nItem;
}

void GConsumo::set_nItem(const int &nItem)
{
    this->m_nItem = nItem;
}

double GConsumo::get_vIBS() const
{
    return this->m_vIBS;
}

void GConsumo::set_vIBS(const double &vIBS)
{
    this->m_vIBS = vIBS;
}

double GConsumo::get_vCBS() const
{
    return this->m_vCBS;
}

void GConsumo::set_vCBS(const double &vCBS)
{
    this->m_vCBS = vCBS;
}


//------------------------------------------------------------------------
// GControleEstoquePerecimento class
//------------------------------------------------------------------------

GControleEstoquePerecimento::GControleEstoquePerecimento(): gEstornoCred(new Container<GEstornoCredPerecimento>()),
    m_qPerecimento(0.0), m_vIBS(0.0), m_vCBS(0.0)
{

}

GControleEstoquePerecimento::~GControleEstoquePerecimento()
{

}

void GControleEstoquePerecimento::clear()
{
    this->m_qPerecimento = 0.0;
    this->m_uPerecimento = QString();
    this->m_vIBS = 0.0;
    this->m_vCBS = 0.0;
    this->gEstornoCred->clear();
}

double GControleEstoquePerecimento::get_qPerecimento() const
{
    return this->m_qPerecimento;
}

void GControleEstoquePerecimento::set_qPerecimento(const double &qPerecimento)
{
    this->m_qPerecimento = qPerecimento;
}

QString GControleEstoquePerecimento::get_uPerecimento() const
{
    return this->m_uPerecimento;
}

void GControleEstoquePerecimento::set_uPerecimento(const QString &uPerecimento)
{
    this->m_uPerecimento = uPerecimento;
}

double GControleEstoquePerecimento::get_vIBS() const
{
    return this->m_vIBS;
}

void GControleEstoquePerecimento::set_vIBS(const double &vIBS)
{
    this->m_vIBS = vIBS;
}

double GControleEstoquePerecimento::get_vCBS() const
{
    return this->m_vCBS;
}

void GControleEstoquePerecimento::set_vCBS(const double &vCBS)
{
    this->m_vCBS = vCBS;
}


//------------------------------------------------------------------------
// GPerecimento class
//------------------------------------------------------------------------

GPerecimento::GPerecimento(): gControleEstoque(new GControleEstoquePerecimento()), m_nItem(0), m_vIBS(0.0), m_vCBS(0.0), m_vIS(0.0)
{

}

GPerecimento::~GPerecimento()
{

}

void GPerecimento::clear()
{
    this->m_nItem = 0;
    this->m_vIBS = 0.0;
    this->m_vCBS = 0.0;
    this->m_vIS = 0.0;
    this->gControleEstoque->clear();
}

int GPerecimento::get_nItem() const
{
    return this->m_nItem;
}

void GPerecimento::set_nItem(const int &nItem)
{
    this->m_nItem = nItem;
}

double GPerecimento::get_vIBS() const
{
    return this->m_vIBS;
}

void GPerecimento::set_vIBS(const double &vIBS)
{
    this->m_vIBS = vIBS;
}

double GPerecimento::get_vCBS() const
{
    return this->m_vCBS;
}

void GPerecimento::set_vCBS(const double &vCBS)
{
    this->m_vCBS = vCBS;
}

double GPerecimento::get_vIS() const
{
    return this->m_vIS;
}

void GPerecimento::set_vIS(const double &vIS)
{
    this->m_vIS = vIS;
}


//------------------------------------------------------------------------
// GControleEstoqueNaoFornecido class
//------------------------------------------------------------------------

GControleEstoqueNaoFornecido::GControleEstoqueNaoFornecido(): m_qNaoFornecida(0.0)
{

}

GControleEstoqueNaoFornecido::~GControleEstoqueNaoFornecido()
{

}

void GControleEstoqueNaoFornecido::clear()
{
    this->m_qNaoFornecida = 0.0;
    this->m_uNaoFornecida = QString();
}

double GControleEstoqueNaoFornecido::get_qNaoFornecida() const
{
    return this->m_qNaoFornecida;
}

void GControleEstoqueNaoFornecido::set_qNaoFornecida(const double &qNaoFornecida)
{
    this->m_qNaoFornecida = qNaoFornecida;
}

QString GControleEstoqueNaoFornecido::get_uNaoFornecida() const
{
    return this->m_uNaoFornecida;
}

void GControleEstoqueNaoFornecido::set_uNaoFornecida(const QString &uNaoFornecida)
{
    this->m_uNaoFornecida = uNaoFornecida;
}


//------------------------------------------------------------------------
// GItemNaoFornecido class
//------------------------------------------------------------------------

GItemNaoFornecido::GItemNaoFornecido(): gControleEstoque(new GControleEstoqueNaoFornecido()), m_nItem(0), m_vIBS(0.0), m_vCBS(0.0)
{

}

GItemNaoFornecido::~GItemNaoFornecido()
{

}

void GItemNaoFornecido::clear()
{
    this->m_nItem = 0;
    this->m_vIBS = 0.0;
    this->m_vCBS = 0.0;
    this->gControleEstoque->clear();
}

int GItemNaoFornecido::get_nItem() const
{
    return this->m_nItem;
}

void GItemNaoFornecido::set_nItem(const int &nItem)
{
    this->m_nItem = nItem;
}

double GItemNaoFornecido::get_vIBS() const
{
    return this->m_vIBS;
}

void GItemNaoFornecido::set_vIBS(const double &vIBS)
{
    this->m_vIBS = vIBS;
}

double GItemNaoFornecido::get_vCBS() const
{
    return this->m_vCBS;
}

void GItemNaoFornecido::set_vCBS(const double &vCBS)
{
    this->m_vCBS = vCBS;
}


//------------------------------------------------------------------------
// GControleEstoqueImobilizacao class
//------------------------------------------------------------------------

GControleEstoqueImobilizacao::GControleEstoqueImobilizacao(): m_qImobilizado(0.0)
{

}

GControleEstoqueImobilizacao::~GControleEstoqueImobilizacao()
{

}

void GControleEstoqueImobilizacao::clear()
{
    this->m_qImobilizado = 0.0;
    this->m_uImobilizado = QString();
}

double GControleEstoqueImobilizacao::get_qImobilizado() const
{
    return this->m_qImobilizado;
}

void GControleEstoqueImobilizacao::set_qImobilizado(const double &qImobilizado)
{
    this->m_qImobilizado = qImobilizado;
}

QString GControleEstoqueImobilizacao::get_uImobilizado() const
{
    return this->m_uImobilizado;
}

void GControleEstoqueImobilizacao::set_uImobilizado(const QString &uImobilizado)
{
    this->m_uImobilizado = uImobilizado;
}


//------------------------------------------------------------------------
// GImobilizacao class
//------------------------------------------------------------------------

GImobilizacao::GImobilizacao(): gControleEstoque(new GControleEstoqueImobilizacao()), m_nItem(0), m_vIBS(0.0), m_vCBS(0.0)
{

}

GImobilizacao::~GImobilizacao()
{

}

void GImobilizacao::clear()
{
    this->m_nItem = 0;
    this->m_vIBS = 0.0;
    this->m_vCBS = 0.0;
    this->gControleEstoque->clear();
}

int GImobilizacao::get_nItem() const
{
    return this->m_nItem;
}

void GImobilizacao::set_nItem(const int &nItem)
{
    this->m_nItem = nItem;
}

double GImobilizacao::get_vIBS() const
{
    return this->m_vIBS;
}

void GImobilizacao::set_vIBS(const double &vIBS)
{
    this->m_vIBS = vIBS;
}

double GImobilizacao::get_vCBS() const
{
    return this->m_vCBS;
}

void GImobilizacao::set_vCBS(const double &vCBS)
{
    this->m_vCBS = vCBS;
}


//------------------------------------------------------------------------
// GControleEstoqueComb class
//------------------------------------------------------------------------

GControleEstoqueComb::GControleEstoqueComb(): m_qComb(0.0)
{

}

GControleEstoqueComb::~GControleEstoqueComb()
{

}

void GControleEstoqueComb::clear()
{
    this->m_qComb = 0.0;
    this->m_uComb = QString();
}

double GControleEstoqueComb::get_qComb() const
{
    return this->m_qComb;
}

void GControleEstoqueComb::set_qComb(const double &qComb)
{
    this->m_qComb = qComb;
}

QString GControleEstoqueComb::get_uComb() const
{
    return this->m_uComb;
}

void GControleEstoqueComb::set_uComb(const QString &uComb)
{
    this->m_uComb = uComb;
}


//------------------------------------------------------------------------
// GConsumoComb class
//------------------------------------------------------------------------

GConsumoComb::GConsumoComb(): gControleEstoque(new GControleEstoqueComb()), m_nItem(0), m_vIBS(0.0), m_vCBS(0.0)
{

}

GConsumoComb::~GConsumoComb()
{

}

void GConsumoComb::clear()
{
    this->m_nItem = 0;
    this->m_vIBS = 0.0;
    this->m_vCBS = 0.0;
    this->gControleEstoque->clear();
}

int GConsumoComb::get_nItem() const
{
    return this->m_nItem;
}

void GConsumoComb::set_nItem(const int &nItem)
{
    this->m_nItem = nItem;
}

double GConsumoComb::get_vIBS() const
{
    return this->m_vIBS;
}

void GConsumoComb::set_vIBS(const double &vIBS)
{
    this->m_vIBS = vIBS;
}

double GConsumoComb::get_vCBS() const
{
    return this->m_vCBS;
}

void GConsumoComb::set_vCBS(const double &vCBS)
{
    this->m_vCBS = vCBS;
}


//------------------------------------------------------------------------
// GCredito class
//------------------------------------------------------------------------

GCredito::GCredito(): m_nItem(0), m_vCredIBS(0.0), m_vCredCBS(0.0),
    m_cMotivo(CMotivoEstorno::None)
{

}

GCredito::~GCredito()
{

}

void GCredito::clear()
{
    this->m_nItem = 0;
    this->m_vCredIBS = 0.0;
    this->m_vCredCBS = 0.0;
    this->m_cMotivo = CMotivoEstorno::None;
    this->m_xMotivo.clear();
}

int GCredito::get_nItem() const
{
    return this->m_nItem;
}

void GCredito::set_nItem(const int &nItem)
{
    this->m_nItem = nItem;
}

double GCredito::get_vCredIBS() const
{
    return this->m_vCredIBS;
}

void GCredito::set_vCredIBS(const double &vCredIBS)
{
    this->m_vCredIBS = vCredIBS;
}

double GCredito::get_vCredCBS() const
{
    return this->m_vCredCBS;
}

void GCredito::set_vCredCBS(const double &vCredCBS)
{
    this->m_vCredCBS = vCredCBS;
}

CMotivoEstorno GCredito::get_cMotivo() const
{
    return this->m_cMotivo;
}

void GCredito::set_cMotivo(const CMotivoEstorno &cMotivo)
{
    this->m_cMotivo = cMotivo;
}

QString GCredito::get_xMotivo() const
{
    return this->m_xMotivo;
}

void GCredito::set_xMotivo(const QString &xMotivo)
{
    this->m_xMotivo = xMotivo;
}

//------------------------------------------------------------------------

void CreditoPresumidoEvento::clear()
{
    m_pCredPres = 0.0;
    m_vCredPres = 0.0;
}

double CreditoPresumidoEvento::get_pCredPres() const { return m_pCredPres; }
void CreditoPresumidoEvento::set_pCredPres(double valor) { m_pCredPres = valor; }

double CreditoPresumidoEvento::get_vCredPres() const { return m_vCredPres; }
void CreditoPresumidoEvento::set_vCredPres(double valor) { m_vCredPres = valor; }

void ItemCreditoPresumidoEvento::clear()
{
    m_nItem = 0;
    m_vBCCredPres = 0.0;
    m_cCredPres = {};
    gIBSCredPres.reset();
    gCBSCredPres.reset();
}

int ItemCreditoPresumidoEvento::get_nItem() const { return m_nItem; }
void ItemCreditoPresumidoEvento::set_nItem(int valor) { m_nItem = valor; }

double ItemCreditoPresumidoEvento::get_vBCCredPres() const { return m_vBCCredPres; }
void ItemCreditoPresumidoEvento::set_vBCCredPres(double valor) { m_vBCCredPres = valor; }

QString ItemCreditoPresumidoEvento::get_cCredPres() const { return m_cCredPres; }
void ItemCreditoPresumidoEvento::set_cCredPres(const QString &valor) { m_cCredPres = valor; }

void PagamentoVinculadoEvento::clear()
{
    m_idTransacao = {};
    m_tpMeioPgto = {};
    m_CNPJReceb = {};
    m_CNPJBasePSP = {};
}

QString PagamentoVinculadoEvento::get_idTransacao() const { return m_idTransacao; }
void PagamentoVinculadoEvento::set_idTransacao(const QString &valor) { m_idTransacao = valor; }

QString PagamentoVinculadoEvento::get_tpMeioPgto() const { return m_tpMeioPgto; }
void PagamentoVinculadoEvento::set_tpMeioPgto(const QString &valor) { m_tpMeioPgto = valor; }

QString PagamentoVinculadoEvento::get_CNPJReceb() const { return m_CNPJReceb; }
void PagamentoVinculadoEvento::set_CNPJReceb(const QString &valor) { m_CNPJReceb = valor; }

QString PagamentoVinculadoEvento::get_CNPJBasePSP() const { return m_CNPJBasePSP; }
void PagamentoVinculadoEvento::set_CNPJBasePSP(const QString &valor) { m_CNPJBasePSP = valor; }

//------------------------------------------------------------------------
// GTribItemSN e GTotalSN (412140)
//------------------------------------------------------------------------

void GTribItemSN::clear()
{
    m_nItem = 0;
    m_vRBSNitem = 0.0;
    m_tpRBSN = TpRBSN::None;
    m_pIBSSN = 0.0;
    m_vIBSSN = 0.0;
    m_pCBSSN = 0.0;
    m_vCBSSN = 0.0;
    m_vIBSPendSusp = 0.0;
    m_vCBSPendSusp = 0.0;
}

int GTribItemSN::get_nItem() const { return m_nItem; }
void GTribItemSN::set_nItem(const int &nItem) { m_nItem = nItem; }

double GTribItemSN::get_vRBSNitem() const { return m_vRBSNitem; }
void GTribItemSN::set_vRBSNitem(const double &vRBSNitem) { m_vRBSNitem = vRBSNitem; }

TpRBSN GTribItemSN::get_tpRBSN() const { return m_tpRBSN; }
void GTribItemSN::set_tpRBSN(const TpRBSN &tpRBSN) { m_tpRBSN = tpRBSN; }

double GTribItemSN::get_pIBSSN() const { return m_pIBSSN; }
void GTribItemSN::set_pIBSSN(const double &pIBSSN) { m_pIBSSN = pIBSSN; }

double GTribItemSN::get_vIBSSN() const { return m_vIBSSN; }
void GTribItemSN::set_vIBSSN(const double &vIBSSN) { m_vIBSSN = vIBSSN; }

double GTribItemSN::get_pCBSSN() const { return m_pCBSSN; }
void GTribItemSN::set_pCBSSN(const double &pCBSSN) { m_pCBSSN = pCBSSN; }

double GTribItemSN::get_vCBSSN() const { return m_vCBSSN; }
void GTribItemSN::set_vCBSSN(const double &vCBSSN) { m_vCBSSN = vCBSSN; }

double GTribItemSN::get_vIBSPendSusp() const { return m_vIBSPendSusp; }
void GTribItemSN::set_vIBSPendSusp(const double &vIBSPendSusp) { m_vIBSPendSusp = vIBSPendSusp; }

double GTribItemSN::get_vCBSPendSusp() const { return m_vCBSPendSusp; }
void GTribItemSN::set_vCBSPendSusp(const double &vCBSPendSusp) { m_vCBSPendSusp = vCBSPendSusp; }

void GTotalSN::clear()
{
    m_vRBSNtot = 0.0;
    m_vIBSSNtot = 0.0;
    m_vIBSSNtotPendSusp = 0.0;
    m_vCBSSNtot = 0.0;
    m_vCBSSNtotPendSusp = 0.0;
}

double GTotalSN::get_vRBSNtot() const { return m_vRBSNtot; }
void GTotalSN::set_vRBSNtot(const double &vRBSNtot) { m_vRBSNtot = vRBSNtot; }

double GTotalSN::get_vIBSSNtot() const { return m_vIBSSNtot; }
void GTotalSN::set_vIBSSNtot(const double &vIBSSNtot) { m_vIBSSNtot = vIBSSNtot; }

double GTotalSN::get_vIBSSNtotPendSusp() const { return m_vIBSSNtotPendSusp; }
void GTotalSN::set_vIBSSNtotPendSusp(const double &vIBSSNtotPendSusp) { m_vIBSSNtotPendSusp = vIBSSNtotPendSusp; }

double GTotalSN::get_vCBSSNtot() const { return m_vCBSSNtot; }
void GTotalSN::set_vCBSSNtot(const double &vCBSSNtot) { m_vCBSSNtot = vCBSSNtot; }

double GTotalSN::get_vCBSSNtotPendSusp() const { return m_vCBSSNtotPendSusp; }
void GTotalSN::set_vCBSSNtotPendSusp(const double &vCBSSNtotPendSusp) { m_vCBSSNtotPendSusp = vCBSSNtotPendSusp; }

//------------------------------------------------------------------------
// Grupos dos eventos da NT 2026.011
//------------------------------------------------------------------------

void GEstornoCredPerecimento::clear()
{
    m_refNFe.clear();
    m_vIBS = 0.0;
    m_vCBS = 0.0;
}

QString GEstornoCredPerecimento::get_refNFe() const { return m_refNFe; }
void GEstornoCredPerecimento::set_refNFe(const QString &refNFe) { m_refNFe = refNFe; }

double GEstornoCredPerecimento::get_vIBS() const { return m_vIBS; }
void GEstornoCredPerecimento::set_vIBS(const double &vIBS) { m_vIBS = vIBS; }

double GEstornoCredPerecimento::get_vCBS() const { return m_vCBS; }
void GEstornoCredPerecimento::set_vCBS(const double &vCBS) { m_vCBS = vCBS; }

void GTribRegularEvento::clear()
{
    m_nItem = 0;
    m_CSTReg.clear();
    m_cClassTribReg.clear();
    m_pAliqEfetRegIBSUF = 0.0;
    m_vTribRegIBSUF = 0.0;
    m_pAliqEfetRegIBSMun = 0.0;
    m_vTribRegIBSMun = 0.0;
    m_pAliqEfetRegCBS = 0.0;
    m_vTribRegCBS = 0.0;
}

int GTribRegularEvento::get_nItem() const { return m_nItem; }
void GTribRegularEvento::set_nItem(const int &nItem) { m_nItem = nItem; }

QString GTribRegularEvento::get_CSTReg() const { return m_CSTReg; }
void GTribRegularEvento::set_CSTReg(const QString &CSTReg) { m_CSTReg = CSTReg; }

QString GTribRegularEvento::get_cClassTribReg() const { return m_cClassTribReg; }
void GTribRegularEvento::set_cClassTribReg(const QString &cClassTribReg) { m_cClassTribReg = cClassTribReg; }

double GTribRegularEvento::get_pAliqEfetRegIBSUF() const { return m_pAliqEfetRegIBSUF; }
void GTribRegularEvento::set_pAliqEfetRegIBSUF(const double &pAliqEfetRegIBSUF) { m_pAliqEfetRegIBSUF = pAliqEfetRegIBSUF; }

double GTribRegularEvento::get_vTribRegIBSUF() const { return m_vTribRegIBSUF; }
void GTribRegularEvento::set_vTribRegIBSUF(const double &vTribRegIBSUF) { m_vTribRegIBSUF = vTribRegIBSUF; }

double GTribRegularEvento::get_pAliqEfetRegIBSMun() const { return m_pAliqEfetRegIBSMun; }
void GTribRegularEvento::set_pAliqEfetRegIBSMun(const double &pAliqEfetRegIBSMun) { m_pAliqEfetRegIBSMun = pAliqEfetRegIBSMun; }

double GTribRegularEvento::get_vTribRegIBSMun() const { return m_vTribRegIBSMun; }
void GTribRegularEvento::set_vTribRegIBSMun(const double &vTribRegIBSMun) { m_vTribRegIBSMun = vTribRegIBSMun; }

double GTribRegularEvento::get_pAliqEfetRegCBS() const { return m_pAliqEfetRegCBS; }
void GTribRegularEvento::set_pAliqEfetRegCBS(const double &pAliqEfetRegCBS) { m_pAliqEfetRegCBS = pAliqEfetRegCBS; }

double GTribRegularEvento::get_vTribRegCBS() const { return m_vTribRegCBS; }
void GTribRegularEvento::set_vTribRegCBS(const double &vTribRegCBS) { m_vTribRegCBS = vTribRegCBS; }

void GRefNFePagAntecipado::clear()
{
    m_refNFe.clear();
}

QString GRefNFePagAntecipado::get_refNFe() const { return m_refNFe; }
void GRefNFePagAntecipado::set_refNFe(const QString &refNFe) { m_refNFe = refNFe; }

GPagAntecipadoEvento::GPagAntecipadoEvento(): gRefNFe(std::make_unique<Container<GRefNFePagAntecipado>>()) {}

void GPagAntecipadoEvento::clear()
{
    m_nItem = 0;
    gRefNFe->clear();
}

int GPagAntecipadoEvento::get_nItem() const { return m_nItem; }
void GPagAntecipadoEvento::set_nItem(const int &nItem) { m_nItem = nItem; }

void GCredPresOperEstorno::clear()
{
    m_nItem = 0;
    m_vCredPresIBS = 0.0;
    m_vCredPresCBS = 0.0;
}

int GCredPresOperEstorno::get_nItem() const { return m_nItem; }
void GCredPresOperEstorno::set_nItem(const int &nItem) { m_nItem = nItem; }

double GCredPresOperEstorno::get_vCredPresIBS() const { return m_vCredPresIBS; }
void GCredPresOperEstorno::set_vCredPresIBS(const double &vCredPresIBS) { m_vCredPresIBS = vCredPresIBS; }

double GCredPresOperEstorno::get_vCredPresCBS() const { return m_vCredPresCBS; }
void GCredPresOperEstorno::set_vCredPresCBS(const double &vCredPresCBS) { m_vCredPresCBS = vCredPresCBS; }

void GCreditoCBS::clear()
{
    m_nItem = 0;
    m_vCredCBS = 0.0;
}

int GCreditoCBS::get_nItem() const { return m_nItem; }
void GCreditoCBS::set_nItem(const int &nItem) { m_nItem = nItem; }

double GCreditoCBS::get_vCredCBS() const { return m_vCredCBS; }
void GCreditoCBS::set_vCredCBS(const double &vCredCBS) { m_vCredCBS = vCredCBS; }

void GTribIBS::clear()
{
    m_nItem = 0;
    m_vBC = 0.0;
    m_CST.clear();
    m_cClassTrib.clear();
    m_pAliqEfetIBSUF = 0.0;
    m_vTribIBSUF = 0.0;
    m_pAliqEfetIBSMun = 0.0;
    m_vTribIBSMun = 0.0;
}

int GTribIBS::get_nItem() const { return m_nItem; }
void GTribIBS::set_nItem(const int &nItem) { m_nItem = nItem; }

double GTribIBS::get_vBC() const { return m_vBC; }
void GTribIBS::set_vBC(const double &vBC) { m_vBC = vBC; }

QString GTribIBS::get_CST() const { return m_CST; }
void GTribIBS::set_CST(const QString &CST) { m_CST = CST; }

QString GTribIBS::get_cClassTrib() const { return m_cClassTrib; }
void GTribIBS::set_cClassTrib(const QString &cClassTrib) { m_cClassTrib = cClassTrib; }

double GTribIBS::get_pAliqEfetIBSUF() const { return m_pAliqEfetIBSUF; }
void GTribIBS::set_pAliqEfetIBSUF(const double &pAliqEfetIBSUF) { m_pAliqEfetIBSUF = pAliqEfetIBSUF; }

double GTribIBS::get_vTribIBSUF() const { return m_vTribIBSUF; }
void GTribIBS::set_vTribIBSUF(const double &vTribIBSUF) { m_vTribIBSUF = vTribIBSUF; }

double GTribIBS::get_pAliqEfetIBSMun() const { return m_pAliqEfetIBSMun; }
void GTribIBS::set_pAliqEfetIBSMun(const double &pAliqEfetIBSMun) { m_pAliqEfetIBSMun = pAliqEfetIBSMun; }

double GTribIBS::get_vTribIBSMun() const { return m_vTribIBSMun; }
void GTribIBS::set_vTribIBSMun(const double &vTribIBSMun) { m_vTribIBSMun = vTribIBSMun; }

void GPercParticipacao::clear()
{
    m_nOcor = 0;
    m_cUFEnteGov = 0;
    m_cMunEnteGov = 0;
    m_cUniao = 0;
    m_pParticipacao = 0.0;
}

int GPercParticipacao::get_nOcor() const { return m_nOcor; }
void GPercParticipacao::set_nOcor(const int &nOcor) { m_nOcor = nOcor; }

int GPercParticipacao::get_cUFEnteGov() const { return m_cUFEnteGov; }
void GPercParticipacao::set_cUFEnteGov(const int &cUFEnteGov) { m_cUFEnteGov = cUFEnteGov; }

int GPercParticipacao::get_cMunEnteGov() const { return m_cMunEnteGov; }
void GPercParticipacao::set_cMunEnteGov(const int &cMunEnteGov) { m_cMunEnteGov = cMunEnteGov; }

int GPercParticipacao::get_cUniao() const { return m_cUniao; }
void GPercParticipacao::set_cUniao(const int &cUniao) { m_cUniao = cUniao; }

double GPercParticipacao::get_pParticipacao() const { return m_pParticipacao; }
void GPercParticipacao::set_pParticipacao(const double &pParticipacao) { m_pParticipacao = pParticipacao; }

DetEventoRTC::DetEventoRTC()
    : gConsumo(std::make_unique<Container<GConsumo>>()),
      gPerecimento(std::make_unique<Container<GPerecimento>>()),
      gItemNaoFornecido(std::make_unique<Container<GItemNaoFornecido>>()),
      gImobilizacao(std::make_unique<Container<GImobilizacao>>()),
      gConsumoComb(std::make_unique<Container<GConsumoComb>>()),
      gCredito(std::make_unique<Container<GCredito>>()),
      gCredPresOper(std::make_unique<Container<ItemCreditoPresumidoEvento>>()),
      gPgto(std::make_unique<PagamentoVinculadoEvento>()),
      gTribItemSN(std::make_unique<Container<GTribItemSN>>()),
      gTotalSN(std::make_unique<GTotalSN>()),
      gTribRegular(std::make_unique<Container<GTribRegularEvento>>()),
      gPagAntecipado(std::make_unique<Container<GPagAntecipadoEvento>>()),
      gCredPresOperEstorno(std::make_unique<Container<GCredPresOperEstorno>>()),
      gCreditoCBS(std::make_unique<Container<GCreditoCBS>>()),
      gTribIBS(std::make_unique<Container<GTribIBS>>()),
      gPercParticipacao(std::make_unique<Container<GPercParticipacao>>())
{
}

void DetEventoRTC::clear()
{
    m_indAceitacao = -1;
    m_dPrevEntrega = {};
    m_tpEventoAut = TpEvento::None;
    gConsumo->clear();
    gPerecimento->clear();
    gItemNaoFornecido->clear();
    gImobilizacao->clear();
    gConsumoComb->clear();
    gCredito->clear();
    gCredPresOper->clear();
    gPgto->clear();
    gTribItemSN->clear();
    gTotalSN->clear();
    gTribRegular->clear();
    gPagAntecipado->clear();
    gCredPresOperEstorno->clear();
    gCreditoCBS->clear();
    gTribIBS->clear();
    gPercParticipacao->clear();
    m_dPerda = {};
    m_idEvento.clear();
    m_xDecPag.clear();
    m_xObs.clear();
}

int DetEventoRTC::get_indAceitacao() const { return m_indAceitacao; }
void DetEventoRTC::set_indAceitacao(int valor) { m_indAceitacao = valor; }

QDate DetEventoRTC::get_dPrevEntrega() const { return m_dPrevEntrega; }
void DetEventoRTC::set_dPrevEntrega(const QDate &valor) { m_dPrevEntrega = valor; }

TpEvento DetEventoRTC::get_tpEventoAut() const { return m_tpEventoAut; }
void DetEventoRTC::set_tpEventoAut(TpEvento valor) { m_tpEventoAut = valor; }

QDate DetEventoRTC::get_dPerda() const { return m_dPerda; }
void DetEventoRTC::set_dPerda(const QDate &dPerda) { m_dPerda = dPerda; }

QString DetEventoRTC::get_idEvento() const { return m_idEvento; }
void DetEventoRTC::set_idEvento(const QString &idEvento) { m_idEvento = idEvento; }

QString DetEventoRTC::get_xDecPag() const { return m_xDecPag; }
void DetEventoRTC::set_xDecPag(const QString &xDecPag) { m_xDecPag = xDecPag; }

QString DetEventoRTC::get_xObs() const { return m_xObs; }
void DetEventoRTC::set_xObs(const QString &xObs) { m_xObs = xObs; }

QString DetEventoRTC::textoDeclaracaoPagamento()
{
    return QStringLiteral("Declaro, para fins de apropriação do crédito presumido solicitado, relativo à operação "
                          "registrada no documento fiscal eletrônico a que se refere este evento: I - já ter "
                          "efetuado o pagamento integral do valor da operação ao fornecedor, nos termos do "
                          "art. 126, § 5º, II, da Lei Complementar nº 214, de 16 de janeiro de 2025; II - estar "
                          "ciente de que a prestação de declaração falsa sujeita-me às penalidades administrativas "
                          "e sanções penais previstas na legislação, sem prejuízo do estorno do crédito "
                          "indevidamente apropriado com os acréscimos legais.");
}

bool DetEventoRTC::lerDesembaraco(QXmlStreamReader &xml)
{
    if (!xml.isStartElement() || xml.name() != QStringLiteral("xObs"))
        return false;
    set_xObs(xml.readElementText(QXmlStreamReader::SkipChildElements));
    return true;
}

bool DetEventoRTC::lerTributacaoSN(QXmlStreamReader &xml)
{
    if (!xml.isStartElement())
        return false;
    if (xml.name() == QStringLiteral("gTribItemSN"))
    {
        GTribItemSN &item = *gTribItemSN->obj;
        item.set_nItem(xml.attributes().value("nItem").toInt());
        while (xml.readNextStartElement())
        {
            const QString nome = xml.name().toString();
            const QString valor = xml.readElementText(QXmlStreamReader::SkipChildElements);
            if (nome == QStringLiteral("vRBSNitem")) item.set_vRBSNitem(valor.toDouble());
            else if (nome == QStringLiteral("tpRBSN")) item.set_tpRBSN(ConvNF::strToTpRBSN(valor));
            else if (nome == QStringLiteral("pIBSSN")) item.set_pIBSSN(valor.toDouble());
            else if (nome == QStringLiteral("vIBSSN")) item.set_vIBSSN(valor.toDouble());
            else if (nome == QStringLiteral("pCBSSN")) item.set_pCBSSN(valor.toDouble());
            else if (nome == QStringLiteral("vCBSSN")) item.set_vCBSSN(valor.toDouble());
            else if (nome == QStringLiteral("vIBSPendSusp")) item.set_vIBSPendSusp(valor.toDouble());
            else if (nome == QStringLiteral("vCBSPendSusp")) item.set_vCBSPendSusp(valor.toDouble());
        }
        gTribItemSN->add();
        return true;
    }
    if (xml.name() == QStringLiteral("gTotalSN"))
    {
        while (xml.readNextStartElement())
        {
            const QString nome = xml.name().toString();
            const QString valor = xml.readElementText(QXmlStreamReader::SkipChildElements);
            if (nome == QStringLiteral("vRBSNtot")) gTotalSN->set_vRBSNtot(valor.toDouble());
            else if (nome == QStringLiteral("vIBSSNtot")) gTotalSN->set_vIBSSNtot(valor.toDouble());
            else if (nome == QStringLiteral("vIBSSNtotPendSusp")) gTotalSN->set_vIBSSNtotPendSusp(valor.toDouble());
            else if (nome == QStringLiteral("vCBSSNtot")) gTotalSN->set_vCBSSNtot(valor.toDouble());
            else if (nome == QStringLiteral("vCBSSNtotPendSusp")) gTotalSN->set_vCBSSNtotPendSusp(valor.toDouble());
        }
        return true;
    }
    return false;
}
