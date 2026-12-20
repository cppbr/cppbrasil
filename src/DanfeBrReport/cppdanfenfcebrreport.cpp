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


#include "cppdanfenfcebrreport.h"

#include <QDebug>
#include <QFile>
#include <brreportcore.h>
#include <brexport.h>
#include <brprinting.h>

namespace {

//valores com vírgula nas casas decimais e ponto no milhar (NT 2026.003, itens 3.1.2 e 3.1.3).
QString dinheiro(const double &v)
{
    return CppUtility::formatMoney(v, 2);
}

//número com no mínimo minDec e no máximo maxDec casas decimais.
QString numero(const double &v, const int &minDec, const int &maxDec)
{
    QString _s = CppUtility::formatMoney(v, maxDec);
    for (int _i = maxDec; _i > minDec && _s.endsWith(QLatin1Char('0')); --_i)
        _s.chop(1);
    if (_s.endsWith(QLatin1Char(',')))
        _s.chop(1);
    return _s;
}

QString cep(const int &v)
{
    if (v <= 0)
        return QString();
    const QString _s = CppUtility::insZeroLeft(QString::number(v), 8);
    return _s.left(5) + QLatin1Char('-') + _s.mid(5);
}

QString numeroEndereco(const QString &nro)
{
    return nro.isEmpty() || nro == QStringLiteral("0") ? QStringLiteral("S/N") : nro;
}

//logradouro, número, complemento, bairro, município e UF, sem o país (NT 2026.003, item 3.1.1).
template<class T>
QString endereco(const T *e)
{
    if (e->get_xLgr().isEmpty())
        return QString();
    QString _s = e->get_xLgr() + QStringLiteral(", ") + numeroEndereco(e->get_nroTexto());
    if (!e->get_xCpl().isEmpty())
        _s += QStringLiteral(" - ") + e->get_xCpl();
    if (!e->get_xBairro().isEmpty())
        _s += QStringLiteral(" - ") + e->get_xBairro();
    if (!e->get_xMun().isEmpty())
        _s += QStringLiteral(" - ") + e->get_xMun() + QLatin1Char('/') + e->get_UF();
    return _s;
}

QString dataHora(const QDateTime &v)
{
    //a data do XML traz o fuso do emitente: impressa no horário local dele, sem converter para o da máquina.
    return v.isValid() ? v.toString(QStringLiteral("dd/MM/yyyy hh:mm:ss")) : QString();
}

QString formatarChave(const QString &chave)
{
    QStringList _blocos;
    for (int _i = 0; _i < chave.size(); _i += 4)
        _blocos << chave.mid(_i, 4);
    return _blocos.join(QLatin1Char(' '));
}

} // namespace

CppDanfeNFCeBrReport::CppDanfeNFCeBrReport(const CppNFe *cppnfe, const int &recNo): CppDanfe(cppnfe, recNo),
    m_dsItens(new BrListDataSource), m_dsPagamentos(new BrListDataSource)
{
}

CppDanfeNFCeBrReport::CppDanfeNFCeBrReport(const CppNFe &cppnfe, const int &recNo): CppDanfeNFCeBrReport(&cppnfe, recNo)
{
}

CppDanfeNFCeBrReport::~CppDanfeNFCeBrReport()
{
}

void CppDanfeNFCeBrReport::caminhoArquivo(const QString &arquivo)
{
    this->m_pathArquivo = arquivo;
}

void CppDanfeNFCeBrReport::caminhoLogo(const QString &logo)
{
    this->m_pathLogo = logo;
}

void CppDanfeNFCeBrReport::imprimirViaEstabelecimento(const bool &imprimir)
{
    this->m_viaEstabelecimento = imprimir;
}

void CppDanfeNFCeBrReport::limparViaEstabelecimento()
{
    this->m_viaEstabelecimento.reset();
}

QString CppDanfeNFCeBrReport::erro() const
{
    return this->m_erro;
}

bool CppDanfeNFCeBrReport::simplificadoTipo2() const
{
    return this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe->ide->usaDanfeSimplificadoTipo2();
}

//contingência off-line: a NF-e (Tipo 2) ou a NFC-e foi emitida sem autorização prévia.
bool CppDanfeNFCeBrReport::contingencia() const
{
    return this->m_tpEmis == TpEmis::Contingencia_Offline;
}

bool CppDanfeNFCeBrReport::duasVias() const
{
    if (this->m_viaEstabelecimento)
        return *this->m_viaEstabelecimento;
    return simplificadoTipo2() && contingencia();
}

void CppDanfeNFCeBrReport::print()
{
    if (preparar())
        BrPrinting::preview(*m_documento);
    else
        qWarning() << "CppDanfeNFCeBrReport:" << this->m_erro;
}

bool CppDanfeNFCeBrReport::imprimir(const bool &exibirDialogo)
{
    if (!preparar())
        return false;
    return BrPrinting::print(*m_documento, nullptr, exibirDialogo);
}

bool CppDanfeNFCeBrReport::exportarPDF(const QString &arquivo)
{
    if (!preparar())
        return false;
    if (!BrExport::toPdf(*m_documento, arquivo))
    {
        this->m_erro = QStringLiteral("Não foi possível gravar o arquivo %1").arg(arquivo);
        return false;
    }
    return true;
}

bool CppDanfeNFCeBrReport::carregarLeiaute(BrReport &report)
{
    const QString &_arquivo = this->m_pathArquivo;
    if (_arquivo.isEmpty())
    {
        this->m_erro = QStringLiteral("Informe o modelo .brt do DANFE em caminhoArquivo().");
        return false;
    }
    if (!QFile::exists(_arquivo))
    {
        this->m_erro = QStringLiteral("Modelo do DANFE não encontrado: %1").arg(_arquivo);
        return false;
    }
    if (!report.load(_arquivo))
    {
        this->m_erro = QStringLiteral("Não foi possível carregar o modelo %1: %2")
                           .arg(_arquivo, report.errorString());
        return false;
    }
    return true;
}

bool CppDanfeNFCeBrReport::preparar()
{
    this->m_erro.clear();
    if (this->m_mod != ModeloDF::NFCe && !simplificadoTipo2())
    {
        this->m_erro = QStringLiteral("Este DANFE atende a NFC-e (modelo 65) e a NF-e com DANFE "
                                      "Simplificado Tipo 2 (modelo 55, tpImp=6).");
        return false;
    }

    carregarDados();

    m_report.reset(new BrReport);
    if (!carregarLeiaute(*m_report))
        return false;
    vincular(*m_report);

    //via do consumidor e, quando houver, a via do estabelecimento no mesmo documento.
    m_documento.reset(new BrDocument);
    const int _vias = duasVias() ? 2 : 1;
    for (int _via = 1; _via <= _vias; ++_via)
    {
        //impresso ao lado da data e hora de emissão (NT 2026.003, item 3.1.9).
        QString _texto;
        if (_vias == 2)
            _texto = _via == 2 ? QStringLiteral(" - Via do Estabelecimento") : QStringLiteral(" - Via do Consumidor");
        m_report->setVariable(QStringLiteral("tem_via"), _vias == 2);
        m_report->setVariable(QStringLiteral("via"), _texto);
        m_report->clearDocument();
        if (!m_report->prepare())
        {
            this->m_erro = m_report->errorString();
            return false;
        }
        const BrDocument &_parcial = m_report->document();
        if (m_documento->title.isEmpty())
            m_documento->title = _parcial.title;
        m_documento->pages.append(_parcial.pages);
    }
    return true;
}

void CppDanfeNFCeBrReport::carregarDados()
{
    const InfNFe *_inf = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe.get();

    //----------itens: o mínimo da NT 2026.003, item 3.1.2
    QList<QVariantMap> _itens;
    for (int _i = 0; _i < _inf->det->count(); ++_i)
    {
        const Prod *_prod = _inf->det->value(_i)->prod.get();
        QVariantMap _r;
        _r.insert(QStringLiteral("prod_nItem"), _prod->get_nItem());
        _r.insert(QStringLiteral("prod_cProd"), _prod->get_cProd());
        _r.insert(QStringLiteral("prod_xProd"), _prod->get_xProd());
        _r.insert(QStringLiteral("prod_qCom"), numero(_prod->get_qCom(), 0, 4));
        _r.insert(QStringLiteral("prod_uCom"), _prod->get_uCom());
        _r.insert(QStringLiteral("prod_vUnCom"), numero(_prod->get_vUnCom(), 2, 10));
        _r.insert(QStringLiteral("prod_vProd"), dinheiro(_prod->get_vProd()));
        _itens.append(_r);
    }
    m_dsItens->setRows(_itens);

    //----------formas de pagamento: uma linha para cada uma, com o valor pago
    QList<QVariantMap> _pagamentos;
    for (int _i = 0; _i < _inf->pag->detPag->count(); ++_i)
    {
        const DetPag *_det = _inf->pag->detPag->value(_i);
        QString _forma = tPagToNome(_det->get_tPag());
        if (_det->get_tPag() == TPag::Outros && !_det->get_xPag().isEmpty())
            _forma = _det->get_xPag();
        QVariantMap _r;
        _r.insert(QStringLiteral("pag_tPag"), _forma);
        _r.insert(QStringLiteral("pag_vPag"), dinheiro(_det->get_vPag()));
        _pagamentos.append(_r);
    }
    m_dsPagamentos->setRows(_pagamentos);
}

QVariantMap CppDanfeNFCeBrReport::variaveis() const
{
    const Nfe *_nfe = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo);
    const InfNFe *_inf = _nfe->infNFe.get();
    const Ide *_ide = _inf->ide.get();
    const Emit *_emit = _inf->emite.get();
    const Dest *_dest = _inf->dest.get();
    const IcmsTot *_tot = _inf->total->ICMSTot.get();
    const IbsCbsTot *_ibscbs = _inf->total->IBSCBSTot.get();
    const bool _tipo2 = simplificadoTipo2();
    const bool _contingencia = contingencia();

    QVariantMap _v;

    //----------divisão I: cabeçalho
    _v.insert(QStringLiteral("titulo"), _tipo2 ? QStringLiteral("DANFE Simplificado Tipo 2")
                                               : QStringLiteral("DANFE NFC-e - Documento Auxiliar da Nota Fiscal "
                                                                "de Consumidor Eletrônica"));
    QString _docEmit;
    if (!_emit->get_CNPJ().isEmpty())
        _docEmit = QStringLiteral("CNPJ: ") + CppUtility::formatCNPJ(_emit->get_CNPJ());
    else if (!_emit->get_CPF().isEmpty())
        _docEmit = QStringLiteral("CPF: ") + CppUtility::formatCPF(_emit->get_CPF());
    _v.insert(QStringLiteral("emit_doc"), _docEmit);
    _v.insert(QStringLiteral("emit_xNome"), _emit->get_xNome());
    QString _endEmit = endereco(_emit->enderEmit.get());
    if (_emit->enderEmit->get_CEP() > 0)
        _endEmit += QStringLiteral(" - CEP ") + cep(_emit->enderEmit->get_CEP());
    _v.insert(QStringLiteral("emit_endereco"), _endEmit);
    _v.insert(QStringLiteral("tem_logo"),
              !this->m_pathLogo.isEmpty() && CppUtility::fileExists(this->m_pathLogo));

    //----------divisão III: totais
    const double _acrescimos = _tot->get_vFrete() + _tot->get_vSeg() + _tot->get_vOutro();
    const double _desconto = _tot->get_vDesc();
    _v.insert(QStringLiteral("tot_qItens"), QString::number(_inf->det->count()));
    _v.insert(QStringLiteral("tot_vProd"), dinheiro(_tot->get_vProd()));
    //as linhas de acréscimos, desconto e valor a pagar só saem quando há acréscimo ou desconto.
    _v.insert(QStringLiteral("tem_acrescimo"), _acrescimos > 0);
    _v.insert(QStringLiteral("tot_acrescimos"), dinheiro(_acrescimos));
    _v.insert(QStringLiteral("tem_desconto"), _desconto > 0);
    _v.insert(QStringLiteral("tot_vDesc"), dinheiro(_desconto));
    _v.insert(QStringLiteral("tem_valor_pagar"), _acrescimos > 0 || _desconto > 0);
    _v.insert(QStringLiteral("tot_vNF"), dinheiro(_tot->get_vNF()));
    //o troco é obrigatório, ainda que zero.
    _v.insert(QStringLiteral("tot_vTroco"), dinheiro(_inf->pag->get_vTroco()));

    //----------divisão III-A: IBS, CBS e IS, quando existirem
    const double _vCBS = _ibscbs->gCBS->get_vCBS();
    const double _vIBS = _ibscbs->gIBS->get_vIBS();
    const double _vIS = _inf->total->ISTot->get_vIS();
    _v.insert(QStringLiteral("tem_ibscbs"), _ibscbs->get_vBCIBSCBS() > 0 || _vCBS > 0 || _vIBS > 0);
    _v.insert(QStringLiteral("tot_vCBS"), dinheiro(_vCBS));
    _v.insert(QStringLiteral("tot_vIBS"), dinheiro(_vIBS));
    _v.insert(QStringLiteral("tem_is"), _vIS > 0);
    _v.insert(QStringLiteral("tot_vIS"), dinheiro(_vIS));

    //----------divisão IV: consulta pela chave de acesso
    _v.insert(QStringLiteral("url_chave"), _nfe->infNFeSupl->get_urlChave());
    _v.insert(QStringLiteral("chave"), formatarChave(_nfe->get_chNFe()));

    //----------divisão VI: consumidor
    QString _consumidor;
    if (!_dest->get_CNPJ().isEmpty())
        _consumidor = QStringLiteral("CONSUMIDOR CNPJ: ") + CppUtility::formatCNPJ(_dest->get_CNPJ());
    else if (!_dest->get_CPF().isEmpty())
        _consumidor = QStringLiteral("CONSUMIDOR CPF: ") + CppUtility::formatCPF(_dest->get_CPF());
    else if (!_dest->get_idEstrangeiro().isEmpty())
        _consumidor = QStringLiteral("CONSUMIDOR ID ESTRANGEIRO: ") + _dest->get_idEstrangeiro();
    else
        _consumidor = QStringLiteral("CONSUMIDOR NÃO IDENTIFICADO");
    _v.insert(QStringLiteral("consumidor"), _consumidor);
    _v.insert(QStringLiteral("dest_xNome"), _dest->get_xNome());
    //o endereço de entrega, quando houver; sem ele, o do destinatário. Na operação não presencial
    //o nome e o endereço de entrega são obrigatórios (NT 2026.003, item 3.1.7).
    QString _endDest = endereco(_inf->entrega.get());
    if (_endDest.isEmpty())
        _endDest = endereco(_dest->enderDest.get());
    _v.insert(QStringLiteral("dest_endereco"), _endDest);

    //----------divisão VII: identificação da NF-e e protocolo
    _v.insert(QStringLiteral("ide_identificacao"),
              QStringLiteral("%1 nº %2 Série %3 %4")
                  .arg(_tipo2 ? QStringLiteral("NF-e") : QStringLiteral("NFC-e"),
                       QString::number(_ide->get_nNF()), QString::number(_ide->get_serie()),
                       dataHora(_ide->get_dhEmi())));
    //o protocolo só existe depois da autorização; na contingência, sai na reimpressão da nota já autorizada.
    QString _protocolo;
    if (!_nfe->protNFe->get_nProt().isEmpty())
        _protocolo = QStringLiteral("Protocolo de autorização: ") + _nfe->protNFe->get_nProt();
    _v.insert(QStringLiteral("protocolo"), _protocolo);
    _v.insert(QStringLiteral("protocolo_data"),
              _protocolo.isEmpty() ? QString()
                                   : QStringLiteral("Data de autorização: ")
                                         + dataHora(_nfe->protNFe->get_dhRecbto()));

    //----------divisão VIII: mensagem fiscal
    _v.insert(QStringLiteral("tem_contingencia"), _contingencia);
    _v.insert(QStringLiteral("contingencia"), _protocolo.isEmpty()
                  ? QStringLiteral("EMITIDA EM CONTINGÊNCIA\nPendente de autorização")
                  : QStringLiteral("EMITIDA EM CONTINGÊNCIA"));
    _v.insert(QStringLiteral("tem_homologacao"), _ide->get_tpAmb() == TpAmb::Homologacao);
    _v.insert(QStringLiteral("homologacao"), QStringLiteral("EMITIDA EM AMBIENTE DE HOMOLOGAÇÃO - SEM VALOR FISCAL"));
    _v.insert(QStringLiteral("infAdFisco"), _inf->infAdic->get_infAdFisco());

    //----------divisão IX: mensagem de interesse do contribuinte
    _v.insert(QStringLiteral("infCpl"), _inf->infAdic->get_infCpl());
    //Lei 12.741/2012: facultativa, impressa quando o vTotTrib foi informado.
    _v.insert(QStringLiteral("tem_vTotTrib"), _tot->get_vTotTrib() > 0);
    _v.insert(QStringLiteral("tot_vTotTrib"), dinheiro(_tot->get_vTotTrib()));

    _v.insert(QStringLiteral("tem_qrcode"), !_nfe->infNFeSupl->get_qrCode().trimmed().isEmpty());
    _v.insert(QStringLiteral("tem_via"), false);
    _v.insert(QStringLiteral("via"), QString());
    return _v;
}

void CppDanfeNFCeBrReport::vincular(BrReport &report)
{
    const Nfe *_nfe = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo);

    report.addDataSource(QStringLiteral("itens"), m_dsItens.get());
    report.addDataSource(QStringLiteral("pagamentos"), m_dsPagamentos.get());

    const QVariantMap _variaveis = variaveis();
    for (auto _it = _variaveis.constBegin(); _it != _variaveis.constEnd(); ++_it)
        report.setVariable(_it.key(), _it.value());

    //QR Code: nível de correção M e caracteres UTF-8 (NT 2026.003, itens 4.4.2 e 4.4.3).
    if (BrBarcode *_qr = report.object<BrBarcode>(QStringLiteral("qrCode")))
    {
        const QString _dados = _nfe->infNFeSupl->get_qrCode().trimmed();
        _qr->setText(_dados);
        _qr->setQrErrorCorrection(Br::QrErrorCorrection::Medium);
        _qr->setVisible(!_dados.isEmpty());
    }
    if (BrImage *_logo = report.object<BrImage>(QStringLiteral("logo")))
    {
        if (_variaveis.value(QStringLiteral("tem_logo")).toBool())
            _logo->load(this->m_pathLogo);
        else
            _logo->setVisible(false);
    }
}
