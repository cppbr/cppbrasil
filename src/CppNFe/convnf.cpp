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


#include "convnf.h"
#include "tevento.h"
#include "notafiscal.h"

ConvNF::ConvNF()
{

}

QString ConvNF::webServicesNFToMetodo(const WebServicesNF &value)
{
    switch (value) {
        case WebServicesNF::NFeAutorizacao :
            return "NFeAutorizacao";
            break;
        case WebServicesNF::NFeConsultaCadastro :
            return "CadConsultaCadastro";
            break;
        case WebServicesNF::NFeConsultaProtocolo :
            return "NFeConsultaProtocolo";
            break;
        case WebServicesNF::NFeInutilizacao :
            return "NFeInutilizacao";
            break;
        case WebServicesNF::NFeRecepcaoEvento :
            return "NFeRecepcaoEvento";
            break;
        case WebServicesNF::NFeRetAutorizacao :
            return "NFeRetAutorizacao";
            break;
        case WebServicesNF::NFeStatusServico :
            return "NFeStatusServico";
            break;
        case WebServicesNF::NFeDistribuicaoDFe:
            return "NFeDistribuicaoDFe";
        default: return "";
    }
}

QString ConvNF::versaoLayout(const WebServicesNF &value)
{ //retorna a ultima versão do layout de cada serviço

    switch (value) {
        case WebServicesNF::NFeAutorizacao :
            return "4.00";
            break;
        case WebServicesNF::NFeConsultaCadastro :
            return "2.00";
            break;
        case WebServicesNF::NFeConsultaProtocolo :
            return "4.00";
            break;
        case WebServicesNF::NFeInutilizacao :
            return "4.00";
            break;
        case WebServicesNF::NFeRecepcaoEvento :
            return "1.00";
            break;
        case WebServicesNF::NFeRetAutorizacao :
            return "4.00";
            break;
        case WebServicesNF::NFeStatusServico :
            return "4.00";
            break;
        case WebServicesNF::NFeDistribuicaoDFe :
            return "1.01";
            break;
        default: return "";
    }
}

QString ConvNF::versaoNFToStr(const VersaoNF &value)
{
    if (value == VersaoNF::v400)
        return "4.00";

    //padrão
    return "";
}

VersaoNF ConvNF::strToVersaoNF(const QString &value)
{
    if (value == "4.00")
        return VersaoNF::v400;
    //padrão
    return VersaoNF::None;
}

QString ConvNF::versaoQrCodeNFToStr(const VersaoQrCodeNF &value)
{
    if (value == VersaoQrCodeNF::v200)
        return "2.00";
    if (value == VersaoQrCodeNF::v300)
        return "3.00";
    //padrão
    return "";
}

VersaoQrCodeNF ConvNF::strToVersaoQrCodeNF(const QString &value)
{
    if ((value == "2") || (value == "2.00"))
        return VersaoQrCodeNF::v200;
    if ((value == "3") || (value == "3.00"))
        return VersaoQrCodeNF::v300;
    //padrão
    return VersaoQrCodeNF::None;
}

QString ConvNF::indSincToStr(const IndSinc &value)
{
    if (value == IndSinc::Nao)
        return "0";
    else
        return "1";
}

IndSinc ConvNF::strToIndSinc(const QString &value)
{
    if (value == "0")
        return IndSinc::Nao;
    else
        return IndSinc::Sim;
}

QString ConvNF::tpNFToStr(const TpNF &value)
{
    if (value == TpNF::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpNF ConvNF::strToTpNF(const QString &value)
{
    QList<QString> _r = {"-1","0","1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpNF::None;
    else
        return static_cast<TpNF>(_r[_i].toInt());
}

QString ConvNF::idDestToStr(const IdDest &value)
{
    if (value == IdDest::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IdDest ConvNF::strToIdDest(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IdDest::None;
    else
        return static_cast<IdDest>(_r[_i].toInt());
}

QString ConvNF::tpImpToStr(const TpImp &value)
{
    if (value == TpImp::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpImp ConvNF::strToTpImp(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4","5","6"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpImp::None;
    else
        return static_cast<TpImp>(_r[_i].toInt());
}

QString ConvNF::tpEmisToStr(const TpEmis &value)
{
    const int codigo = static_cast<int>(value);
    if (codigo < 1 || codigo == 8 || codigo > 9)
        return QString();
    return QString::number(codigo);
}

TpEmis ConvNF::strToTpEmis(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3","4","5","6","7","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpEmis::None;
    else
        return static_cast<TpEmis>(_r[_i].toInt());
}

QString ConvNF::finNFeToStr(const FinNFe &value)
{
    if (value == FinNFe::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

FinNFe ConvNF::strToFinNFe(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3","4","5","6"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return FinNFe::None;
    else
        return static_cast<FinNFe>(_r[_i].toInt());
}

QString ConvNF::tpNFDebitoToStr(const TpNFDebito &value)
{
    if (value == TpNFDebito::None)
        return QString();
    else
        return QString("%1").arg(static_cast<int>(value), 2, 10, QChar('0'));
}

TpNFDebito ConvNF::strToTpNFDebito(const QString &value)
{
    QList<QString> _r = {"01","02","03","04","05","06","07","08","09"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpNFDebito::None;
    else
        return static_cast<TpNFDebito>(_r[_i].toInt());
}

QString ConvNF::tpNFCreditoToStr(const TpNFCredito &value)
{
    if (value == TpNFCredito::None)
        return QString();
    else
        return QString("%1").arg(static_cast<int>(value), 2, 10, QChar('0'));
}

TpNFCredito ConvNF::strToTpNFCredito(const QString &value)
{
    QList<QString> _r = {"01","02","03","04","05","06"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpNFCredito::None;
    else
        return static_cast<TpNFCredito>(_r[_i].toInt());
}

QString ConvNF::tpEnteGovToStr(const TpEnteGov &value)
{
    if (value == TpEnteGov::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpEnteGov ConvNF::strToTpEnteGov(const QString &value)
{
    QList<QString> _r = {"1","2","3","4","5","6"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpEnteGov::None;
    else
        return static_cast<TpEnteGov>(_r[_i].toInt());
}

QString ConvNF::tpOperGovToStr(const TpOperGov &value)
{
    if (value == TpOperGov::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpOperGov ConvNF::strToTpOperGov(const QString &value)
{
    QList<QString> _r = {"1","2","3","4"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpOperGov::None;
    else
        return static_cast<TpOperGov>(_r[_i].toInt());
}

QString ConvNF::tpCredPresIBSZFMToStr(const TpCredPresIBSZFM &value)
{
    if (value == TpCredPresIBSZFM::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpCredPresIBSZFM ConvNF::strToTpCredPresIBSZFM(const QString &value)
{
    QList<QString> _r = {"0","1","2","3","4"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpCredPresIBSZFM::None;
    else
        return static_cast<TpCredPresIBSZFM>(_r[_i].toInt());
}

QString ConvNF::indBemMovelUsadoToStr(const IndBemMovelUsado &value)
{
    if (value == IndBemMovelUsado::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndBemMovelUsado ConvNF::strToIndBemMovelUsado(const QString &value)
{
    QList<QString> _r = {"1","2","3"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndBemMovelUsado::None;
    else
        return static_cast<IndBemMovelUsado>(_r[_i].toInt());
}

QString ConvNF::cIndOpCNToStr(const CIndOpCN &value)
{
    if (value == CIndOpCN::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

CIndOpCN ConvNF::strToCIndOpCN(const QString &value)
{
    QList<QString> _r = {"1","2","3","4","5"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CIndOpCN::None;
    else
        return static_cast<CIndOpCN>(_r[_i].toInt());
}

QString ConvNF::tpIdentProdToStr(const TpIdentProd &value)
{
    if (value == TpIdentProd::None)
        return QString();
    else
        return QString::number(static_cast<int>(value)).rightJustified(2, '0');
}

TpIdentProd ConvNF::strToTpIdentProd(const QString &value)
{
    QList<QString> _r = {"01","02","03","04","05","90","91","99"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpIdentProd::None;
    else
        return static_cast<TpIdentProd>(_r[_i].toInt());
}

QString ConvNF::indAutomotorToStr(const IndAutomotor &value)
{
    if (value == IndAutomotor::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndAutomotor ConvNF::strToIndAutomotor(const QString &value)
{
    QList<QString> _r = {"0","1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndAutomotor::None;
    else
        return static_cast<IndAutomotor>(_r[_i].toInt());
}

QString ConvNF::indTransicao408ToStr(const IndTransicao408 &value)
{
    if (value == IndTransicao408::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndTransicao408 ConvNF::strToIndTransicao408(const QString &value)
{
    QList<QString> _r = {"1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndTransicao408::None;
    else
        return static_cast<IndTransicao408>(_r[_i].toInt());
}

QString ConvNF::indRefPerdaToStr(const IndRefPerda &value)
{
    if (value == IndRefPerda::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndRefPerda ConvNF::strToIndRefPerda(const QString &value)
{
    QList<QString> _r = {"1","2","3"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndRefPerda::None;
    else
        return static_cast<IndRefPerda>(_r[_i].toInt());
}

QString ConvNF::cAtivSNToStr(const CAtivSN &value)
{
    if (value == CAtivSN::None)
        return QString();
    else
        return QString::number(static_cast<int>(value)).rightJustified(2, '0');
}

CAtivSN ConvNF::strToCAtivSN(const QString &value)
{
    QList<QString> _r = {"01","02","03","04","90"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CAtivSN::None;
    else
        return static_cast<CAtivSN>(_r[_i].toInt());
}

QString ConvNF::tpRegimeIBSCBSToStr(const TpRegimeIBSCBS &value)
{
    if (value == TpRegimeIBSCBS::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpRegimeIBSCBS ConvNF::strToTpRegimeIBSCBS(const QString &value)
{
    QList<QString> _r = {"1","2","3","4"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpRegimeIBSCBS::None;
    else
        return static_cast<TpRegimeIBSCBS>(_r[_i].toInt());
}

QString ConvNF::tpRBSNToStr(const TpRBSN &value)
{
    if (value == TpRBSN::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpRBSN ConvNF::strToTpRBSN(const QString &value)
{
    QList<QString> _r = {"0","1","2","3","4","5","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpRBSN::None;
    else
        return static_cast<TpRBSN>(_r[_i].toInt());
}

QString ConvNF::cMotivoEstornoToStr(const CMotivoEstorno &value)
{
    if (value == CMotivoEstorno::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

CMotivoEstorno ConvNF::strToCMotivoEstorno(const QString &value)
{
    QList<QString> _r = {"1","2","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CMotivoEstorno::None;
    else
        return static_cast<CMotivoEstorno>(_r[_i].toInt());
}

QString ConvNF::indDoacaoToStr(const IndDoacao &value)
{
    if (value == IndDoacao::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndDoacao ConvNF::strToIndDoacao(const QString &value)
{
    if (value == QStringLiteral("1"))
        return IndDoacao::Doacao;
    else
        return IndDoacao::None;
}

QString ConvNF::tpALCZFMCBSToStr(const TpALCZFMCBS &value)
{
    if (value == TpALCZFMCBS::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpALCZFMCBS ConvNF::strToTpALCZFMCBS(const QString &value)
{
    QList<QString> _r = {"1","2"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpALCZFMCBS::None;
    else
        return static_cast<TpALCZFMCBS>(_r[_i].toInt());
}

QString ConvNF::indFinalToStr(const IndFinal &value)
{
    if (value == IndFinal::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndFinal ConvNF::strToIndFinal(const QString &value)
{
    QList<QString> _r = {"-1","0","1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndFinal::None;
    else
        return static_cast<IndFinal>(_r[_i].toInt());

}

QString ConvNF::indPresToStr(const IndPres &value)
{
    if (value == IndPres::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndPres ConvNF::strToIndPres(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4","5","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndPres::None;
    else
        return static_cast<IndPres>(_r[_i].toInt());
}

QString ConvNF::indIntermedToStr(const IndIntermed &value)
{
    if (value == IndIntermed::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndIntermed ConvNF::strToIndIntermed(const QString &value)
{
    QList<QString> _r = {"-1","0","1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndIntermed::None;
    else
        return static_cast<IndIntermed>(_r[_i].toInt());
}

QString ConvNF::procEmiToStr(const ProcEmi &value)
{
    if (value == ProcEmi::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

ProcEmi ConvNF::strToProcEmi(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return ProcEmi::None;
    else
        return static_cast<ProcEmi>(_r[_i].toInt());
}

QString ConvNF::crtToStr(const Crt &value)
{
    if (value == Crt::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

Crt ConvNF::strToCrt(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3","4"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return Crt::None;
    else
        return static_cast<Crt>(_r[_i].toInt());
}

QString ConvNF::indIEDestToStr(const IndIEDest &value)
{
    if (value == IndIEDest::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndIEDest ConvNF::strToIndIEDest(const QString &value)
{
    QList<QString> _r = {"-1","1","2","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndIEDest::None;
    else
        return static_cast<IndIEDest>(_r[_i].toInt());
}

QString ConvNF::indTotToStr(const IndTot &value)
{
    if (value == IndTot::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndTot ConvNF::strToIndTot(const QString &value)
{
    QList<QString> _r = {"-1","0","1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndTot::None;
    else
        return static_cast<IndTot>(_r[_i].toInt());
}

QString ConvNF::indEscalaToStr(const IndEscala &value)
{
    if (value == IndEscala::EscalaRelevante)
        return "S";
    else if (value == IndEscala::EscalaNaoRelevante)
        return "N";
    else
        return QString();
}

IndEscala ConvNF::strToIndEscala(const QString &value)
{
    if (value == "S")
        return IndEscala::EscalaRelevante;
    else if (value == "N")
        return IndEscala::EscalaNaoRelevante;
    else
        return IndEscala::None;
}

QString ConvNF::tpViaTranspToStr(const TpViaTransp &value)
{
    if (value == TpViaTransp::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpViaTransp ConvNF::strToTpViaTransp(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3","4","5","6","7", "8", "9", "10", "11", "12", "13"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpViaTransp::None;
    else
        return static_cast<TpViaTransp>(_r[_i].toInt());
}

QString ConvNF::tpIntermedioToStr(const TpIntermedio &value)
{
    if (value == TpIntermedio::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpIntermedio ConvNF::strToTpIntermedio(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpIntermedio::None;
    else
        return static_cast<TpIntermedio>(_r[_i].toInt());
}

QString ConvNF::tpOpToStr(const TpOp &value)
{
    if (value == TpOp::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpOp ConvNF::strToTpOp(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpOp::None;
    else
        return static_cast<TpOp>(_r[_i].toInt());
}

QString ConvNF::condVeicToStr(const CondVeic &value)
{
    if (value == CondVeic::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

CondVeic ConvNF::strToCondVeic(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CondVeic::None;
    else
        return static_cast<CondVeic>(_r[_i].toInt());
}

QString ConvNF::tpRestToStr(const TpRest &value)
{
    if (value == TpRest::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpRest ConvNF::strToTpRest(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpRest::None;
    else
        return static_cast<TpRest>(_r[_i].toInt());

}

QString ConvNF::tpArmaToStr(const TpArma &value)
{
    if (value == TpArma::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpArma ConvNF::strToTpArma(const QString &value)
{
    QList<QString> _r = {"-1","0","1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpArma::None;
    else
        return static_cast<TpArma>(_r[_i].toInt());
}

QString ConvNF::origToStr(const Orig &value)
{
    if (value == Orig::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

Orig ConvNF::strToOrig(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4","5","6","7","8"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return Orig::None;
    else
        return static_cast<Orig>(_r[_i].toInt());
}

QString ConvNF::cstICMSToStr(const CstICMS &value)
{
    /*
     * Obs: Como alguns CST são alfanumérico, a conversão de CST para STR do ICMS
     * será diferente. Não tem como converter para inteiro assim como nos demais. Nesse caso,
     * pegará o número da posição para fazer o cast. Caso seja None já retorna
     * string vazio, caso não, fará o cast pegando a posição a partir do zero sem a preseça
     * do -1 na QList, se não, ficaria errado.
     *
     * Obs2: Os demais serão no mesmo padrão anterior, já que são apenas números.
    */
    if (value == CstICMS::None)
        return QString();
    else
    {
        QList<QString>_r = {"00","02","10","15","20","30","40","41","50","51","53",
                           "60","61","70","90","Part10", "Part90", "ST41", "ST60", "Part20"};
        return _r[static_cast<int>(value)];
    }
}

CstICMS ConvNF::strToCstICMS(const QString &value)
{
    QList<QString>_r = {"-1","00","02","10","15","20","30","40","41","50","51","53",
                             "60","61","70","90","Part10", "Part90", "ST41", "ST60", "Part20"};

    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CstICMS::None;
    else
        return static_cast<CstICMS>(_i - 1);
}

QString ConvNF::csosnICMSToStr(const CsosnICMS &value)
{
    if (value == CsosnICMS::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

CsosnICMS ConvNF::strToCsosnICMS(const QString &value)
{
    QList<QString>_r = {"-1","101","102","103","201","202","203","300","400","500","900"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CsosnICMS::None;
    else
        return static_cast<CsosnICMS>(_r[_i].toInt());
}

QString ConvNF::modBCToStr(const ModBC &value)
{
    if (value == ModBC::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

ModBC ConvNF::strToModBC(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return ModBC::None;
    else
        return static_cast<ModBC>(_r[_i].toInt());
}

QString ConvNF::modBCSTToStr(const ModBCST &value)
{
    if (value == ModBCST::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

ModBCST ConvNF::strToModBCST(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4","5","6"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return ModBCST::None;
    else
        return static_cast<ModBCST>(_r[_i].toInt());
}

QString ConvNF::motDesICMSToStr(const MotDesICMS &value)
{
    if (value == MotDesICMS::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

MotDesICMS ConvNF::strToMotDesICMS(const QString &value)
{
    QList<QString> _r = {"-1","1","3","4","5","6","7","8","9","10","11", "12","16","90"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return MotDesICMS::None;
    else
        return static_cast<MotDesICMS>(_r[_i].toInt());
}

QString ConvNF::cstIPIToStr(const CstIPI &value)
{
    //Esse deve retornar o string com o zero a esquerda, se menor que 10
    if (value == CstIPI::None)
        return QString();
    else
        return QString(QString("%1%2").arg("0", QString::number(static_cast<int>(value)))).right(2);

}

CstIPI ConvNF::strToCstIPI(const QString &value)
{
    QList<QString>_r = {"-1","00","01","02","03","04","05","49",
                           "50","51","52","53","54","55","99"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CstIPI::None;
    else
        return static_cast<CstIPI>(_r[_i].toInt());
}

QString ConvNF::cstPISToStr(const CstPIS &value)
{
    //Esse deve retornar o string com o zero a esquerda, se menor que 10
    if (value == CstPIS::None)
        return QString();
    else
        return QString(QString("%1%2").arg("0", QString::number(static_cast<int>(value)))).right(2);
}

CstPIS ConvNF::strToCstPIS(const QString &value)
{
    QList<QString>_r = {"-1","01","02","03","04","05","06","07","08","09","49","50",
                            "51","52","53","54","55","56","60","61","62","63","64",
                            "65","66","67","70","71","72","73","74","75","98","99"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CstPIS::None;
    else
        return static_cast<CstPIS>(_r[_i].toInt());
}

QString ConvNF::cstCOFINSToStr(const CstCOFINS &value)
{
    //Esse deve retornar o string com o zero a esquerda, se menor que 10
    if (value == CstCOFINS::None)
        return QString();
    else
        return QString(QString("%1%2").arg("0", QString::number(static_cast<int>(value)))).right(2);
}

CstCOFINS ConvNF::strToCstCOFINS(const QString &value)
{
    QList<QString>_r = {"-1","01","02","03","04","05","06","07","08","09","49","50",
                            "51","52","53","54","55","56","60","61","62","63","64",
                            "65","66","67","70","71","72","73","74","75","98","99"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CstCOFINS::None;
    else
        return static_cast<CstCOFINS>(_r[_i].toInt());
}

QString ConvNF::indISSToStr(const IndISS &value)
{
    if (value == IndISS::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndISS ConvNF::strToIndISS(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3","4","5","6","7"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndISS::None;
    else
        return static_cast<IndISS>(_r[_i].toInt());
}

QString ConvNF::indIncentivoToStr(const IndIncentivo &value)
{
    if (value == IndIncentivo::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndIncentivo ConvNF::strToIndIncentivo(const QString &value)
{
    QList<QString> _r = {"-1","1","2"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndIncentivo::None;
    else
        return static_cast<IndIncentivo>(_r[_i].toInt());
}

QString ConvNF::cRegTribToStr(const CRegTrib &value)
{
    if (value == CRegTrib::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

CRegTrib ConvNF::strToCRegTrib(const QString &value)
{
    QList<QString> _r = {"-1","1","2","3","4","5","6"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return CRegTrib::None;
    else
        return static_cast<CRegTrib>(_r[_i].toInt());
}

QString ConvNF::modFreteToStr(const ModFrete &value)
{
    if (value == ModFrete::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

ModFrete ConvNF::strToModFrete(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return ModFrete::None;
    else
        return static_cast<ModFrete>(_r[_i].toInt());
}

QString ConvNF::indPagToStr(const IndPag &value)
{
    if (value == IndPag::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndPag ConvNF::strToIndPag(const QString &value)
{
    QList<QString> _r = {"-1","0","1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndPag::None;
    else
        return static_cast<IndPag>(_r[_i].toInt());
}

QString ConvNF::tPagToStr(const TPag &value)
{
    //Esse deve retornar o string com o zero a esquerda, se menor que 10
    if (value == TPag::None)
        return QString();
    else
        return QString(QString("%1%2").arg("0", QString::number(static_cast<int>(value)))).right(2);
}

TPag ConvNF::strToTPag(const QString &value)
{
    QList<QString> _r = {"-1","01","02","03","04","05","10","11","12",
                         "13","14","15","16","17","18","19","20","21","22",
                         "23","24","90","91","99"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TPag::None;
    else
        return static_cast<TPag>(_r[_i].toInt());
}

QString ConvNF::tpIntegraToStr(const TpIntegra &value)
{
    if (value == TpIntegra::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpIntegra ConvNF::strToTpIntegra(const QString &value)
{
    QList<QString> _r = {"-1","1","2"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpIntegra::None;
    else
        return static_cast<TpIntegra>(_r[_i].toInt());
}

QString ConvNF::tBandToStr(const TBand &value)
{
    //Esse deve retornar o string com o zero a esquerda, se menor que 10
    if (value == TBand::None)
        return QString();
    else
        return QString(QString("%1%2").arg("0", QString::number(static_cast<int>(value)))).right(2);
}

TBand ConvNF::strToTBand(const QString &value)
{
    QList<QString> _r = {"-1","01","02","03","04","05","06","07","08","09","10",
                         "11","12","13","14","15","16","17","18","19","20","21",
                         "22","23","24","25","26","27","99"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TBand::None;
    else
        return static_cast<TBand>(_r[_i].toInt());
}

QString ConvNF::indDeduzDesonToStr(const IndDeduzDeson &value)
{
    return value == IndDeduzDeson::None ? QString() : QString::number(static_cast<int>(value));
}

IndDeduzDeson ConvNF::strToIndDeduzDeson(const QString &value)
{
    if (value == "0")
        return IndDeduzDeson::Nao;
    if (value == "1")
        return IndDeduzDeson::Sim;
    return IndDeduzDeson::None;
}

QString ConvNF::indProcToStr(const IndProc &value)
{
    if (value == IndProc::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

IndProc ConvNF::strToIndProc(const QString &value)
{
    QList<QString> _r = {"-1","0","1","2","3","4","9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndProc::None;
    else
        return static_cast<IndProc>(_r[_i].toInt());
}

QString ConvNF::tpAtoToStr(const TpAto &value)
{
    if (value == TpAto::None)
        return QString();
    else
        return QString::number(static_cast<int>(value)).rightJustified(2, '0');
}

TpAto ConvNF::strToTpAto(const QString &value)
{
    QList<QString> _r = {"-1","8","08","10","12","14","15"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpAto::None;
    else
        return static_cast<TpAto>(_r[_i].toInt());
}

QString ConvNF::tpEventoToStr(const TpEvento &value)
{
    if(value == TpEvento::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpEvento ConvNF::strToTpEvento(const QString &value)
{
    QList<QString> _r = {"-1", "110110", "110111", "110112", "110130", "110131", "110140", "110192",
                         "110193", "110750", "110751", "111500", "111501", "111502", "111503",
                         "411500", "411501", "411502", "411503", "110150", "210200", "210210", "210220", "210240",
                         "110001", "110300", "112110", "112120", "112130", "112140", "112150",
                         "211110", "211124", "211128", "211130", "211140", "211150", "212110", "212120",
                         "412140",
                         //NT 2026.011
                         "112124", "112160", "211114", "211118", "211122", "211134", "211144", "211154",
                         "211158", "211170", "211180", "211190", "412150", "412154",
                         //Fisco e propagados (CPPNFE-16)
                         "412120", "412130",
                         "400100", "400101", "400104", "400105", "400120", "400121", "400200", "400201",
                         "400300", "400301", "500100", "500101", "500104", "500105",
                         "410300", "610500", "610501", "610510", "610511", "610514", "610515", "610550",
                         "610552", "610554", "610130", "610131", "610600", "610601", "610610", "610611",
                         "610614", "610615", "790700", "990900", "990910"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpEvento::None;
    else
        return static_cast<TpEvento>(_r[_i].toInt());

}

QString ConvNF::descricaoManifestacao(TpEvento tipo)
{
    switch (tipo)
    {
    case TpEvento::ConfirmacaoOperacaoDest: return QStringLiteral("Confirmacao da Operacao");
    case TpEvento::CienciaOperacaoDest: return QStringLiteral("Ciencia da Operacao");
    case TpEvento::DesconhecimentoOperacaoDest: return QStringLiteral("Desconhecimento da Operacao");
    case TpEvento::OperacaoNaoRealizadaDest: return QStringLiteral("Operacao nao Realizada");
    default: return {};
    }
}

QString ConvNF::descricaoEventoRTC(TpEvento tipo)
{
    switch (tipo)
    {
    case TpEvento::CancelamentoEvento: return QStringLiteral("Cancelamento de Evento");
    case TpEvento::VinculacaoPagamento: return QStringLiteral("Vinculação Pagamento");
    case TpEvento::PagamentoIntegral: return QStringLiteral("Informação de efetivo pagamento integral para liberar crédito presumido do adquirente");
    case TpEvento::ImportacaoSemIsencao: return QStringLiteral("Importação em ALC/ZFM não convertida em isenção");
    case TpEvento::PerecimentoFornecedor: return QStringLiteral("Perecimento, perda, roubo ou furto durante o transporte contratado pelo fornecedor");
    case TpEvento::FornecimentoNaoRealizado: return QStringLiteral("Fornecimento não realizado com pagamento antecipado");
    case TpEvento::AtualizacaoPrevisaoEntrega: return QStringLiteral("Atualização da Data de Previsão de Entrega");
    case TpEvento::ApropriacaoCreditoPresumido: return QStringLiteral("Solicitação de Apropriação de crédito presumido");
    case TpEvento::PerecimentoAdquirente: return QStringLiteral("Perecimento, perda, roubo ou furto durante o transporte contratado pelo adquirente");
    case TpEvento::AceiteDebito: return QStringLiteral("Aceite de débito na apuração por emissão de nota de crédito");
    case TpEvento::ImobilizacaoItem: return QStringLiteral("Imobilização de Item");
    case TpEvento::CreditoCombustivel: return QStringLiteral("Solicitação de Apropriação de Crédito de Combustível");
    case TpEvento::CreditoAtividadeAdquirente: return QStringLiteral("Solicitação de Apropriação de Crédito para bens e serviços que dependem de atividade do adquirente");
    case TpEvento::ManifestacaoTransferenciaIBS: return QStringLiteral("Manifestação sobre Pedido de Transferência de Crédito de IBS em Operação de Sucessão");
    case TpEvento::ManifestacaoTransferenciaCBS: return QStringLiteral("Manifestação sobre Pedido de Transferência de Crédito de CBS em Operação de Sucessão");
    //NT 2026.011
    case TpEvento::DeclaracaoBemNaoInternalizado: return QStringLiteral("Declaração de tributo de bem não internalizado em área incentivada");
    case TpEvento::InformacaoPagamentoAntecipado: return QStringLiteral("Informação de Pagamento Antecipado");
    case TpEvento::EstornoCreditoPresumidoNota: return QStringLiteral("Solicitação de Estorno de Crédito presumido apropriado via nota");
    case TpEvento::EstornoCreditoPresumidoEvento: return QStringLiteral("Solicitação de Estorno de Crédito presumido apropriado via evento");
    case TpEvento::CreditoCBSDevolucao: return QStringLiteral("Solicitação de Apropriação de Crédito de CBS relativo a bens recebidos em devolução de vendas anteriores a janeiro/2027");
    case TpEvento::AceiteCredito: return QStringLiteral("Aceite de crédito na apuração por emissão de nota de débito");
    case TpEvento::EstornoCreditoCombustivel: return QStringLiteral("Solicitação de Estorno de Apropriação de Crédito de Combustível");
    case TpEvento::EstornoCreditoAtividadeSolicitacao: return QStringLiteral("Solicitação de Estorno de Crédito para bens e serviços que dependem de atividade do adquirente (apropriado por solicitação)");
    case TpEvento::EstornoCreditoAtividadeAutomatico: return QStringLiteral("Solicitação de Estorno de Crédito para bens e serviços que dependem de atividade do adquirente (apropriado automaticamente)");
    case TpEvento::DeclaracaoIBSAreaIncentivada: return QStringLiteral("Declaração de IBS incidente sobre entrada de bem em área incentivada");
    case TpEvento::ParticipacaoConsorcio: return QStringLiteral("Percentuais de participação na aquisição de consórcio");
    case TpEvento::EstornoCreditoGenerico: return QStringLiteral("Solicitação de Estorno de Crédito (Genérico)");
    default: return {};
    }
}

QString ConvNF::descricaoEventoRTC(const InfEvento &inf)
{
    // A NT 2026.011 muda "em Operação de Sucessão" para "em Operações de Sucessão" nos eventos 212110 e
    // 212120. O XSD aceita só o texto vigente: muda no teste em 08/03/2027 e na produção em 05/04/2027.
    const TpEvento tipo = inf.get_tpEvento();
    const QDate inicio = inf.get_tpAmb() == TpAmb::Producao ? QDate(2027, 4, 5) : QDate(2027, 3, 8);
    if (inf.get_dhEvento().isValid() && inf.get_dhEvento().date() >= inicio)
    {
        if (tipo == TpEvento::ManifestacaoTransferenciaIBS)
            return QStringLiteral("Manifestação sobre Pedido de Transferência de Crédito de IBS em Operações de Sucessão");
        if (tipo == TpEvento::ManifestacaoTransferenciaCBS)
            return QStringLiteral("Manifestação sobre Pedido de Transferência de Crédito de CBS em Operações de Sucessão");
    }
    return descricaoEventoRTC(tipo);
}

bool ConvNF::eventoRTCFisco(TpEvento tipo)
{
    return tipo == TpEvento::TributacaoSimplesNacional || tipo == TpEvento::ApresentacaoDesembaraco ||
           tipo == TpEvento::ConclusaoDesembaraco;
}

bool ConvNF::eventoSomenteLeitura(TpEvento tipo)
{
    const int codigo = static_cast<int>(tipo);
    return tipo == TpEvento::FiscoManifestacaoTransferenciaIBS ||
           tipo == TpEvento::FiscoManifestacaoTransferenciaCBS ||
           tipo == TpEvento::NFeReferenciada ||
           (codigo >= 400100 && codigo <= 400301) || (codigo >= 500100 && codigo <= 500105) ||
           (codigo >= 610130 && codigo <= 610615) || codigo == 790700 ||
           codigo == 990900 || codigo == 990910;
}

bool ConvNF::eventoRTCAceitaNFCe(const InfEvento &inf)
{
    const TpEvento tipo = inf.get_tpEvento();
    return usaAutorizadorDaNota(inf) || tipo == TpEvento::CreditoAtividadeAdquirente ||
           tipo == TpEvento::EstornoCreditoAtividadeSolicitacao ||
           tipo == TpEvento::EstornoCreditoAtividadeAutomatico ||
           (tipo == TpEvento::CancelamentoEvento &&
            inf.detEvento->rtc->get_tpEventoAut() == TpEvento::EstornoCreditoAtividadeAutomatico);
}

bool ConvNF::eventoRTCAmbienteNacional(const InfEvento &inf)
{
    return inf.get_tpEvento() == TpEvento::CreditoCBSDevolucao ||
           (inf.get_tpEvento() == TpEvento::CancelamentoEvento &&
            inf.detEvento->rtc->get_tpEventoAut() == TpEvento::CreditoCBSDevolucao);
}

bool ConvNF::usaAutorizadorDaNota(const InfEvento &inf)
{
    return inf.get_tpEvento() == TpEvento::VinculacaoPagamento ||
           (inf.get_tpEvento() == TpEvento::CancelamentoEvento &&
            inf.detEvento->rtc->get_tpEventoAut() == TpEvento::VinculacaoPagamento);
}

bool ConvNF::chaveAdmiteContribExclusivoIBSCBS(const QString &chNFe)
{
    if (chNFe.size() != 44 || chNFe.mid(20, 2) != QStringLiteral("55"))
        return false;
    const int serie = chNFe.mid(22, 3).toInt();
    return serie < 890 || serie > 919;
}

bool ConvNF::nfeCarregadaSemIEEmitente(const NotaFiscal *notafiscal, const QString &chNFe)
{
    if (!notafiscal || !notafiscal->NFe || chNFe.isEmpty())
        return false;
    for (const Nfe *nota : *notafiscal->NFe)
    {
        if (!nota || !nota->infNFe || !nota->infNFe->emite)
            continue;
        if (nota->infNFe->get_Id().endsWith(chNFe))
            return nota->infNFe->emite->get_IE().trimmed().isEmpty();
    }
    return false;
}

int ConvNF::orgaoEventoEntrega(TpEvento tipo)
{
    switch (tipo)
    {
    case TpEvento::ComprovanteEntregaNFe:
    case TpEvento::CancelComprovanteEntregaNFe: return 91;
    case TpEvento::InsucessoEntregaNFe:
    case TpEvento::CancelInsucessoEntregaNFe: return 92;
    default: return 0;
    }
}

QString ConvNF::descricaoEventoEntrega(TpEvento tipo)
{
    switch (tipo)
    {
    case TpEvento::ComprovanteEntregaNFe: return QStringLiteral("Comprovante de Entrega da NF-e");
    case TpEvento::CancelComprovanteEntregaNFe: return QStringLiteral("Cancelamento Comprovante de Entrega da NF-e");
    case TpEvento::InsucessoEntregaNFe: return QStringLiteral("Insucesso na Entrega da NF-e");
    case TpEvento::CancelInsucessoEntregaNFe: return QStringLiteral("Cancelamento Insucesso na Entrega da NF-e");
    default: return {};
    }
}

QString ConvNF::tpAutorToStr(const TpAutor &value)
{
    if(value == TpAutor::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));

}

TpAutor ConvNF::strToTpAutor(const QString &value)
{
    QList<QString> _r = {"-1", "1", "2", "3", "5", "6", "8", "9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpAutor::None;
    else
        return static_cast<TpAutor>(_r[_i].toInt());

}

QString ConvNF::tpAutorizacaoToStr(const TpAutorizacao &value)
{
    if(value == TpAutorizacao::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));

}

TpAutorizacao ConvNF::strToTpAutorizacao(const QString &value)
{
    QList<QString> _r = {"-1", "0", "1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpAutorizacao::None;
    else
        return static_cast<TpAutorizacao>(_r[_i].toInt());

}

QString ConvNF::indImportToStr(const IndImport &value)
{
    if(value == IndImport::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));

}

IndImport ConvNF::strToIndImport(const QString &value)
{
    QList<QString> _r = {"-1", "0", "1"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return IndImport::None;
    else
        return static_cast<IndImport>(_r[_i].toInt());

}

QString ConvNF::motRedAdRemToStr(const MotRedAdRem &value)
{
    if(value == MotRedAdRem::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

MotRedAdRem ConvNF::strToMotRedAdRem(const QString &value)
{
    QList<QString> _r = {"-1", "1", "9"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return MotRedAdRem::None;
    else
        return static_cast<MotRedAdRem>(_r[_i].toInt());

}

QString ConvNF::tpMotivoToStr(const TpMotivo &value)
{
    if(value == TpMotivo::None)
        return QString();
    else
        return QString::number(static_cast<int>(value));
}

TpMotivo ConvNF::strToTpMotivo(const QString &value)
{
    QList<QString> _r = {"-1", "1", "2", "3", "4"};
    int _i = _r.indexOf(value);
    if (_i == -1 || value.isEmpty())
        return TpMotivo::None;
    else
        return static_cast<TpMotivo>(_r[_i].toInt());

}
