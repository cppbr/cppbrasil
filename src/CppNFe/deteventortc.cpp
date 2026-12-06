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

GControleEstoquePerecimento::GControleEstoquePerecimento(): m_qPerecimento(0.0), m_vIBS(0.0), m_vCBS(0.0)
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

GPerecimento::GPerecimento(): gControleEstoque(new GControleEstoquePerecimento()), m_nItem(0), m_vIBS(0.0), m_vCBS(0.0)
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

GCredito::GCredito(): m_nItem(0), m_vCredIBS(0.0), m_vCredCBS(0.0)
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

DetEventoRTC::DetEventoRTC()
    : gConsumo(std::make_unique<Container<GConsumo>>()),
      gPerecimento(std::make_unique<Container<GPerecimento>>()),
      gItemNaoFornecido(std::make_unique<Container<GItemNaoFornecido>>()),
      gImobilizacao(std::make_unique<Container<GImobilizacao>>()),
      gConsumoComb(std::make_unique<Container<GConsumoComb>>()),
      gCredito(std::make_unique<Container<GCredito>>()),
      gCredPresOper(std::make_unique<Container<ItemCreditoPresumidoEvento>>()),
      gPgto(std::make_unique<PagamentoVinculadoEvento>())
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
}

int DetEventoRTC::get_indAceitacao() const { return m_indAceitacao; }
void DetEventoRTC::set_indAceitacao(int valor) { m_indAceitacao = valor; }

QDate DetEventoRTC::get_dPrevEntrega() const { return m_dPrevEntrega; }
void DetEventoRTC::set_dPrevEntrega(const QDate &valor) { m_dPrevEntrega = valor; }

TpEvento DetEventoRTC::get_tpEventoAut() const { return m_tpEventoAut; }
void DetEventoRTC::set_tpEventoAut(TpEvento valor) { m_tpEventoAut = valor; }
