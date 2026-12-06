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

#ifndef DETEVENTORTC_H
#define DETEVENTORTC_H

#include <memory>
#include <QDate>
#include <CppBase/container.h>
#include <CppNFe/convnf.h>

//-----------------------------------------------------
// Evento 112120 - Importação em ALC/ZFM não convertida em isenção

class CPPNFE_EXPORT GControleEstoqueConsumo
{
public:
    GControleEstoqueConsumo();
    ~GControleEstoqueConsumo();
    void clear();
    double get_qtde() const;
    void set_qtde(const double &qtde);
    QString get_unidade() const;
    void set_unidade(const QString &unidade);

private:
    double m_qtde;
    QString m_unidade;
};

class CPPNFE_EXPORT GConsumo
{
public:
    GConsumo();
    ~GConsumo();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

    std::unique_ptr<GControleEstoqueConsumo> gControleEstoque;

private:
    int m_nItem;
    double m_vIBS;
    double m_vCBS;
};

//-----------------------------------------------------
// Eventos 112130 e 211124 - Perecimento, perda, roubo ou furto durante o transporte

class CPPNFE_EXPORT GControleEstoquePerecimento
{
public:
    GControleEstoquePerecimento();
    ~GControleEstoquePerecimento();
    void clear();
    double get_qPerecimento() const;
    void set_qPerecimento(const double &qPerecimento);
    QString get_uPerecimento() const;
    void set_uPerecimento(const QString &uPerecimento);
    // vIBS e vCBS: crédito a ser estornado, somente no evento 112130 (transporte contratado pelo fornecedor).
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

private:
    double m_qPerecimento;
    QString m_uPerecimento;
    double m_vIBS;
    double m_vCBS;
};

class CPPNFE_EXPORT GPerecimento
{
public:
    GPerecimento();
    ~GPerecimento();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

    std::unique_ptr<GControleEstoquePerecimento> gControleEstoque;

private:
    int m_nItem;
    double m_vIBS;
    double m_vCBS;
};

//-----------------------------------------------------
// Evento 112140 - Fornecimento não realizado com pagamento antecipado

class CPPNFE_EXPORT GControleEstoqueNaoFornecido
{
public:
    GControleEstoqueNaoFornecido();
    ~GControleEstoqueNaoFornecido();
    void clear();
    double get_qNaoFornecida() const;
    void set_qNaoFornecida(const double &qNaoFornecida);
    QString get_uNaoFornecida() const;
    void set_uNaoFornecida(const QString &uNaoFornecida);

private:
    double m_qNaoFornecida;
    QString m_uNaoFornecida;
};

class CPPNFE_EXPORT GItemNaoFornecido
{
public:
    GItemNaoFornecido();
    ~GItemNaoFornecido();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

    std::unique_ptr<GControleEstoqueNaoFornecido> gControleEstoque;

private:
    int m_nItem;
    double m_vIBS;
    double m_vCBS;
};

//-----------------------------------------------------
// Evento 211130 - Imobilização de Item

class CPPNFE_EXPORT GControleEstoqueImobilizacao
{
public:
    GControleEstoqueImobilizacao();
    ~GControleEstoqueImobilizacao();
    void clear();
    double get_qImobilizado() const;
    void set_qImobilizado(const double &qImobilizado);
    QString get_uImobilizado() const;
    void set_uImobilizado(const QString &uImobilizado);

private:
    double m_qImobilizado;
    QString m_uImobilizado;
};

class CPPNFE_EXPORT GImobilizacao
{
public:
    GImobilizacao();
    ~GImobilizacao();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

    std::unique_ptr<GControleEstoqueImobilizacao> gControleEstoque;

private:
    int m_nItem;
    double m_vIBS;
    double m_vCBS;
};

//-----------------------------------------------------
// Evento 211140 - Solicitação de Apropriação de Crédito de Combustível

class CPPNFE_EXPORT GControleEstoqueComb
{
public:
    GControleEstoqueComb();
    ~GControleEstoqueComb();
    void clear();
    double get_qComb() const;
    void set_qComb(const double &qComb);
    QString get_uComb() const;
    void set_uComb(const QString &uComb);

private:
    double m_qComb;
    QString m_uComb;
};

class CPPNFE_EXPORT GConsumoComb
{
public:
    GConsumoComb();
    ~GConsumoComb();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

    std::unique_ptr<GControleEstoqueComb> gControleEstoque;

private:
    int m_nItem;
    double m_vIBS;
    double m_vCBS;
};

//-----------------------------------------------------
// Evento 211150 - Apropriação de Crédito para bens e serviços que dependem de atividade do adquirente

class CPPNFE_EXPORT GCredito
{
public:
    GCredito();
    ~GCredito();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vCredIBS() const;
    void set_vCredIBS(const double &vCredIBS);
    double get_vCredCBS() const;
    void set_vCredCBS(const double &vCredCBS);

private:
    int m_nItem;
    double m_vCredIBS;
    double m_vCredCBS;
};

//-----------------------------------------------------

class CPPNFE_EXPORT CreditoPresumidoEvento
{
public:
    void clear();
    double get_pCredPres() const;
    void set_pCredPres(double valor);
    double get_vCredPres() const;
    void set_vCredPres(double valor);

private:
    double m_pCredPres = 0.0;
    double m_vCredPres = 0.0;
};

class CPPNFE_EXPORT ItemCreditoPresumidoEvento
{
public:
    void clear();
    int get_nItem() const;
    void set_nItem(int valor);
    double get_vBCCredPres() const;
    void set_vBCCredPres(double valor);
    QString get_cCredPres() const;
    void set_cCredPres(const QString &valor);

    std::unique_ptr<CreditoPresumidoEvento> gIBSCredPres;
    std::unique_ptr<CreditoPresumidoEvento> gCBSCredPres;

private:
    int m_nItem = 0;
    double m_vBCCredPres = 0.0;
    QString m_cCredPres;
};

class CPPNFE_EXPORT PagamentoVinculadoEvento
{
public:
    void clear();
    QString get_idTransacao() const;
    void set_idTransacao(const QString &valor);
    QString get_tpMeioPgto() const;
    void set_tpMeioPgto(const QString &valor);
    QString get_CNPJReceb() const;
    void set_CNPJReceb(const QString &valor);
    QString get_CNPJBasePSP() const;
    void set_CNPJBasePSP(const QString &valor);

private:
    QString m_idTransacao;
    QString m_tpMeioPgto;
    QString m_CNPJReceb;
    QString m_CNPJBasePSP;
};

class CPPNFE_EXPORT DetEventoRTC
{
public:
    DetEventoRTC();
    void clear();
    int get_indAceitacao() const;
    void set_indAceitacao(int valor);
    QDate get_dPrevEntrega() const;
    void set_dPrevEntrega(const QDate &valor);
    TpEvento get_tpEventoAut() const;
    void set_tpEventoAut(TpEvento valor);

    std::unique_ptr<Container<GConsumo>> gConsumo;                   // 112120
    std::unique_ptr<Container<GPerecimento>> gPerecimento;           // 112130 e 211124
    std::unique_ptr<Container<GItemNaoFornecido>> gItemNaoFornecido; // 112140
    std::unique_ptr<Container<GImobilizacao>> gImobilizacao;         // 211130
    std::unique_ptr<Container<GConsumoComb>> gConsumoComb;           // 211140
    std::unique_ptr<Container<GCredito>> gCredito;                   // 211150
    std::unique_ptr<Container<ItemCreditoPresumidoEvento>> gCredPresOper;
    std::unique_ptr<PagamentoVinculadoEvento> gPgto;

private:
    int m_indAceitacao = -1;
    QDate m_dPrevEntrega;
    TpEvento m_tpEventoAut = TpEvento::None;
};

#endif // DETEVENTORTC_H
