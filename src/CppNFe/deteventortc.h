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
#include <QXmlStreamReader>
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

// Crédito das aquisições a estornar, somente no evento 112130 (NT 2026.011)
class CPPNFE_EXPORT GEstornoCredPerecimento
{
public:
    void clear();
    QString get_refNFe() const;
    void set_refNFe(const QString &refNFe);
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

private:
    QString m_refNFe;
    double m_vIBS = 0.0;
    double m_vCBS = 0.0;
};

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
    // A NT 2026.011 (teste 08/03/2027, produção 05/04/2027) os substitui por gEstornoCred, um por nota de
    // aquisição. Com gEstornoCred preenchido, estes dois campos não são gerados.
    double get_vIBS() const;
    void set_vIBS(const double &vIBS);
    double get_vCBS() const;
    void set_vCBS(const double &vCBS);

    std::unique_ptr<Container<GEstornoCredPerecimento>> gEstornoCred; // 112130 (NT 2026.011)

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
    double get_vIS() const;
    void set_vIS(const double &vIS); // opcional, somente no evento 112130 (NT 2026.011)

    std::unique_ptr<GControleEstoquePerecimento> gControleEstoque;

private:
    int m_nItem;
    double m_vIBS;
    double m_vCBS;
    double m_vIS;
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
// Evento 211144 - Estorno desse crédito (NT 2026.011)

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
// Eventos 211154 e 211158 - Estorno desse crédito (NT 2026.011)
// Evento 211190 - Estorno de Crédito (Genérico), com cMotivo e xMotivo (NT 2026.011)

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
    // cMotivo e xMotivo: somente no evento 211190.
    CMotivoEstorno get_cMotivo() const;
    void set_cMotivo(const CMotivoEstorno &cMotivo);
    QString get_xMotivo() const;
    void set_xMotivo(const QString &xMotivo);

private:
    int m_nItem;
    double m_vCredIBS;
    double m_vCredCBS;
    CMotivoEstorno m_cMotivo;
    QString m_xMotivo;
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

//-----------------------------------------------------
// Evento 112124 - Declaração de tributo de bem não internalizado em área incentivada (NT 2026.011)

class CPPNFE_EXPORT GTribRegularEvento
{
public:
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    QString get_CSTReg() const;
    void set_CSTReg(const QString &CSTReg);
    QString get_cClassTribReg() const;
    void set_cClassTribReg(const QString &cClassTribReg);
    double get_pAliqEfetRegIBSUF() const;
    void set_pAliqEfetRegIBSUF(const double &pAliqEfetRegIBSUF);
    double get_vTribRegIBSUF() const;
    void set_vTribRegIBSUF(const double &vTribRegIBSUF);
    double get_pAliqEfetRegIBSMun() const;
    void set_pAliqEfetRegIBSMun(const double &pAliqEfetRegIBSMun);
    double get_vTribRegIBSMun() const;
    void set_vTribRegIBSMun(const double &vTribRegIBSMun);
    double get_pAliqEfetRegCBS() const;
    void set_pAliqEfetRegCBS(const double &pAliqEfetRegCBS);
    double get_vTribRegCBS() const;
    void set_vTribRegCBS(const double &vTribRegCBS);

private:
    int m_nItem = 0;
    QString m_CSTReg;
    QString m_cClassTribReg;
    double m_pAliqEfetRegIBSUF = 0.0;
    double m_vTribRegIBSUF = 0.0;
    double m_pAliqEfetRegIBSMun = 0.0;
    double m_vTribRegIBSMun = 0.0;
    double m_pAliqEfetRegCBS = 0.0;
    double m_vTribRegCBS = 0.0;
};

//-----------------------------------------------------
// Evento 112160 - Informação de Pagamento Antecipado (NT 2026.011)

class CPPNFE_EXPORT GRefNFePagAntecipado
{
public:
    void clear();
    QString get_refNFe() const;
    void set_refNFe(const QString &refNFe);

private:
    QString m_refNFe;
};

class CPPNFE_EXPORT GPagAntecipadoEvento
{
public:
    GPagAntecipadoEvento();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);

    std::unique_ptr<Container<GRefNFePagAntecipado>> gRefNFe;

private:
    int m_nItem = 0;
};

//-----------------------------------------------------
// Eventos 211114 e 211118 - Estorno de crédito presumido, grupo gCredPresOper (NT 2026.011)

class CPPNFE_EXPORT GCredPresOperEstorno
{
public:
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vCredPresIBS() const;
    void set_vCredPresIBS(const double &vCredPresIBS);
    double get_vCredPresCBS() const;
    void set_vCredPresCBS(const double &vCredPresCBS);

private:
    int m_nItem = 0;
    double m_vCredPresIBS = 0.0;
    double m_vCredPresCBS = 0.0;
};

//-----------------------------------------------------
// Evento 211122 - Crédito de CBS de bens recebidos em devolução de vendas anteriores a janeiro/2027 (NT 2026.011)

class CPPNFE_EXPORT GCreditoCBS
{
public:
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vCredCBS() const;
    void set_vCredCBS(const double &vCredCBS);

private:
    int m_nItem = 0;
    double m_vCredCBS = 0.0;
};

//-----------------------------------------------------
// Evento 211170 - Declaração de IBS incidente sobre entrada de bem em área incentivada (NT 2026.011)

class CPPNFE_EXPORT GTribIBS
{
public:
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vBC() const;
    void set_vBC(const double &vBC);
    QString get_CST() const;
    void set_CST(const QString &CST);
    QString get_cClassTrib() const;
    void set_cClassTrib(const QString &cClassTrib);
    double get_pAliqEfetIBSUF() const;
    void set_pAliqEfetIBSUF(const double &pAliqEfetIBSUF);
    double get_vTribIBSUF() const;
    void set_vTribIBSUF(const double &vTribIBSUF);
    double get_pAliqEfetIBSMun() const;
    void set_pAliqEfetIBSMun(const double &pAliqEfetIBSMun);
    double get_vTribIBSMun() const;
    void set_vTribIBSMun(const double &vTribIBSMun);

private:
    int m_nItem = 0;
    double m_vBC = 0.0;
    QString m_CST;
    QString m_cClassTrib;
    double m_pAliqEfetIBSUF = 0.0;
    double m_vTribIBSUF = 0.0;
    double m_pAliqEfetIBSMun = 0.0;
    double m_vTribIBSMun = 0.0;
};

//-----------------------------------------------------
// Evento 211180 - Percentuais de participação na aquisição de consórcio (NT 2026.011).
// Informar um único ente por ocorrência: cUFEnteGov, cMunEnteGov ou cUniao (91).

class CPPNFE_EXPORT GPercParticipacao
{
public:
    void clear();
    int get_nOcor() const;
    void set_nOcor(const int &nOcor);
    int get_cUFEnteGov() const;
    void set_cUFEnteGov(const int &cUFEnteGov);
    int get_cMunEnteGov() const;
    void set_cMunEnteGov(const int &cMunEnteGov);
    int get_cUniao() const;
    void set_cUniao(const int &cUniao);
    double get_pParticipacao() const;
    void set_pParticipacao(const double &pParticipacao);

private:
    int m_nOcor = 0;
    int m_cUFEnteGov = 0;
    int m_cMunEnteGov = 0;
    int m_cUniao = 0;
    double m_pParticipacao = 0.0;
};

//-----------------------------------------------------
// Evento 412140 - Tributação do Simples Nacional. Gerado pelo Fisco, somente leitura.

class CPPNFE_EXPORT GTribItemSN
{
public:
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    double get_vRBSNitem() const;
    void set_vRBSNitem(const double &vRBSNitem);
    TpRBSN get_tpRBSN() const;
    void set_tpRBSN(const TpRBSN &tpRBSN);
    double get_pIBSSN() const;
    void set_pIBSSN(const double &pIBSSN);
    double get_vIBSSN() const;
    void set_vIBSSN(const double &vIBSSN);
    double get_pCBSSN() const;
    void set_pCBSSN(const double &pCBSSN);
    double get_vCBSSN() const;
    void set_vCBSSN(const double &vCBSSN);
    double get_vIBSPendSusp() const;
    void set_vIBSPendSusp(const double &vIBSPendSusp);
    double get_vCBSPendSusp() const;
    void set_vCBSPendSusp(const double &vCBSPendSusp);

private:
    int m_nItem = 0;
    double m_vRBSNitem = 0.0;
    TpRBSN m_tpRBSN = TpRBSN::None;
    double m_pIBSSN = 0.0;
    double m_vIBSSN = 0.0;
    double m_pCBSSN = 0.0;
    double m_vCBSSN = 0.0;
    double m_vIBSPendSusp = 0.0;
    double m_vCBSPendSusp = 0.0;
};

class CPPNFE_EXPORT GTotalSN
{
public:
    void clear();
    double get_vRBSNtot() const;
    void set_vRBSNtot(const double &vRBSNtot);
    double get_vIBSSNtot() const;
    void set_vIBSSNtot(const double &vIBSSNtot);
    double get_vIBSSNtotPendSusp() const;
    void set_vIBSSNtotPendSusp(const double &vIBSSNtotPendSusp);
    double get_vCBSSNtot() const;
    void set_vCBSSNtot(const double &vCBSSNtot);
    double get_vCBSSNtotPendSusp() const;
    void set_vCBSSNtotPendSusp(const double &vCBSSNtotPendSusp);

private:
    double m_vRBSNtot = 0.0;
    double m_vIBSSNtot = 0.0;
    double m_vIBSSNtotPendSusp = 0.0;
    double m_vCBSSNtot = 0.0;
    double m_vCBSSNtotPendSusp = 0.0;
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
    // Data do perecimento, perda, roubo ou furto, eventos 112130 e 211124 (NT 2026.011). Só é gerada se
    // informada: passa a ser exigida em 08/03/2027 (teste) e 05/04/2027 (produção).
    QDate get_dPerda() const;
    void set_dPerda(const QDate &dPerda);
    // Id do evento a estornar, eventos 211118, 211144 e 211154: "ID" + tpEvento + chave + nSeqEvento.
    QString get_idEvento() const;
    void set_idEvento(const QString &idEvento);
    // Declaração de pagamento ao fornecedor, evento 211110 (NT 2026.011). Informar somente quando a
    // tabela cCredPres exigir (indDecPag), com o literal de textoDeclaracaoPagamento().
    QString get_xDecPag() const;
    void set_xDecPag(const QString &xDecPag);
    static QString textoDeclaracaoPagamento();
    // Observação dos eventos 412150 e 412154, gerados pelo Fisco, somente leitura (NT 2026.011).
    QString get_xObs() const;
    void set_xObs(const QString &xObs);
    // Lê xObs na posição atual; false se o elemento for outro.
    bool lerDesembaraco(QXmlStreamReader &xml);
    // Lê gTribItemSN ou gTotalSN na posição atual; false se o elemento não for um deles.
    bool lerTributacaoSN(QXmlStreamReader &xml);

    std::unique_ptr<Container<GConsumo>> gConsumo;                   // 112120
    std::unique_ptr<Container<GPerecimento>> gPerecimento;           // 112130 e 211124
    std::unique_ptr<Container<GItemNaoFornecido>> gItemNaoFornecido; // 112140
    std::unique_ptr<Container<GImobilizacao>> gImobilizacao;         // 211130
    std::unique_ptr<Container<GConsumoComb>> gConsumoComb;           // 211140 e 211144
    std::unique_ptr<Container<GCredito>> gCredito;                   // 211150, 211154, 211158 e 211190
    std::unique_ptr<Container<ItemCreditoPresumidoEvento>> gCredPresOper; // 211110
    std::unique_ptr<PagamentoVinculadoEvento> gPgto;
    std::unique_ptr<Container<GTribItemSN>> gTribItemSN;             // 412140
    std::unique_ptr<GTotalSN> gTotalSN;                              // 412140
    std::unique_ptr<Container<GTribRegularEvento>> gTribRegular;     // 112124, opcional
    std::unique_ptr<Container<GPagAntecipadoEvento>> gPagAntecipado; // 112160
    std::unique_ptr<Container<GCredPresOperEstorno>> gCredPresOperEstorno; // 211114 e 211118, tag gCredPresOper
    std::unique_ptr<Container<GCreditoCBS>> gCreditoCBS;             // 211122
    std::unique_ptr<Container<GTribIBS>> gTribIBS;                   // 211170
    std::unique_ptr<Container<GPercParticipacao>> gPercParticipacao; // 211180

private:
    int m_indAceitacao = -1;
    QDate m_dPrevEntrega;
    TpEvento m_tpEventoAut = TpEvento::None;
    QDate m_dPerda;
    QString m_idEvento;
    QString m_xDecPag;
    QString m_xObs;
};

#endif // DETEVENTORTC_H
