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


#include "cppdanfeescpos.h"

#include <QDebug>
#include <QStringList>

namespace {

// Valores com vírgula nas casas decimais e ponto no milhar (NT 2026.003, itens 3.1.2 e 3.1.3).
QString dinheiro(const double &v)
{
    return CppUtility::formatMoney(v, 2);
}

// Número com no mínimo minDec e no máximo maxDec casas decimais.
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

// Logradouro, número, complemento, bairro, município e UF, sem o país (NT 2026.003, item 3.1.1).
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
    // A data do XML traz o fuso do emitente: impressa no horário local dele, sem converter para o da máquina.
    return v.isValid() ? v.toString(QStringLiteral("dd/MM/yyyy hh:mm:ss")) : QString();
}

QString formatarChave(const QString &chave)
{
    QStringList _blocos;
    for (int _i = 0; _i < chave.size(); _i += 4)
        _blocos << chave.mid(_i, 4);
    return _blocos.join(QLatin1Char(' '));
}

QStringList quebrarLinhas(const QString &texto, int colunas)
{
    QStringList _resultado;
    if (colunas <= 0)
        colunas = 48;

    const QStringList _paragrafos = texto.split(QLatin1Char('\n'));
    for (const QString &_par : _paragrafos)
    {
        QString _linha = _par.trimmed();
        if (_linha.isEmpty())
        {
            _resultado << QString();
            continue;
        }
        while (_linha.size() > colunas)
        {
            int _corte = _linha.lastIndexOf(QLatin1Char(' '), colunas);
            if (_corte <= 0)
                _corte = colunas;
            _resultado << _linha.left(_corte).trimmed();
            _linha = _linha.mid(_corte).trimmed();
        }
        if (!_linha.isEmpty())
            _resultado << _linha;
    }
    return _resultado;
}

QString padEsquerdaDireita(const QString &esq, const QString &dir, int colunas)
{
    if (colunas <= 0)
        colunas = 48;

    if (dir.isEmpty())
        return quebrarLinhas(esq, colunas).join(QLatin1Char('\n'));

    const int _minEspacos = 1;
    const int _maxEsq = colunas - dir.size() - _minEspacos;
    if (_maxEsq <= 0)
        return esq + QLatin1Char(' ') + dir;

    if (esq.size() <= _maxEsq)
    {
        const int _espacos = colunas - esq.size() - dir.size();
        return esq + QString(_espacos, QLatin1Char(' ')) + dir;
    }

    QStringList _linhas = quebrarLinhas(esq, _maxEsq);
    if (_linhas.isEmpty())
        return dir;

    const int _ultima = _linhas.size() - 1;
    const int _espacos = qMax(1, colunas - _linhas[_ultima].size() - dir.size());
    _linhas[_ultima] += QString(_espacos, QLatin1Char(' ')) + dir;
    return _linhas.join(QLatin1Char('\n'));
}

QString envolverCondensado(const QString &texto, bool usarCondensado)
{
    if (!usarCondensado || texto.isEmpty())
        return texto;
    return QStringLiteral("<c>") + texto + QStringLiteral("</c>");
}

} // namespace

CppDanfeEscPos::CppDanfeEscPos(const CppNFe *cppnfe, const int &recNo)
    : CppDanfe(cppnfe, recNo)
{
}

CppDanfeEscPos::CppDanfeEscPos(const CppNFe &cppnfe, const int &recNo)
    : CppDanfeEscPos(&cppnfe, recNo)
{
}

CppDanfeEscPos::~CppDanfeEscPos()
{
}

void CppDanfeEscPos::caminhoLogo(const QString &logo)
{
    this->m_pathLogo = logo;
}

void CppDanfeEscPos::print()
{
    if (!imprimir())
        qWarning() << "CppDanfeEscPos:" << this->m_erro;
}

CppEscPos *CppDanfeEscPos::get_posPrinter() const
{
    return this->m_posPrinter;
}

void CppDanfeEscPos::set_posPrinter(CppEscPos *printer)
{
    this->m_posPrinter = printer;
}

void CppDanfeEscPos::imprimirViaEstabelecimento(const bool &imprimir)
{
    this->m_viaEstabelecimento = imprimir;
}

void CppDanfeEscPos::limparViaEstabelecimento()
{
    this->m_viaEstabelecimento.reset();
}

bool CppDanfeEscPos::get_suportaCondensado() const { return this->m_suportaCondensado; }
void CppDanfeEscPos::set_suportaCondensado(bool suporta) { this->m_suportaCondensado = suporta; }

bool CppDanfeEscPos::get_usarLogoNV() const { return this->m_usarLogoNV; }
void CppDanfeEscPos::set_usarLogoNV(bool usar) { this->m_usarLogoNV = usar; }

bool CppDanfeEscPos::get_imprimirLogoLateral() const { return this->m_imprimirLogoLateral; }
void CppDanfeEscPos::set_imprimirLogoLateral(bool lateral) { this->m_imprimirLogoLateral = lateral; }

bool CppDanfeEscPos::get_imprimirQRCodeLateral() const { return this->m_imprimirQRCodeLateral; }
void CppDanfeEscPos::set_imprimirQRCodeLateral(bool lateral) { this->m_imprimirQRCodeLateral = lateral; }

bool CppDanfeEscPos::get_imprimirEmUmaLinha() const { return this->m_imprimirEmUmaLinha; }
void CppDanfeEscPos::set_imprimirEmUmaLinha(bool umaLinha) { this->m_imprimirEmUmaLinha = umaLinha; }

bool CppDanfeEscPos::get_imprimirNomeFantasia() const { return this->m_imprimirNomeFantasia; }
void CppDanfeEscPos::set_imprimirNomeFantasia(bool imprimir) { this->m_imprimirNomeFantasia = imprimir; }

bool CppDanfeEscPos::get_imprimirIE() const { return this->m_imprimirIE; }
void CppDanfeEscPos::set_imprimirIE(bool imprimir) { this->m_imprimirIE = imprimir; }

bool CppDanfeEscPos::get_imprimirCodigoEAN() const { return this->m_imprimirCodigoEAN; }
void CppDanfeEscPos::set_imprimirCodigoEAN(bool ean) { this->m_imprimirCodigoEAN = ean; }

bool CppDanfeEscPos::get_imprimirDescAcrescItem() const { return this->m_imprimirDescAcrescItem; }
void CppDanfeEscPos::set_imprimirDescAcrescItem(bool imprimir) { this->m_imprimirDescAcrescItem = imprimir; }

bool CppDanfeEscPos::get_imprimirInfAdProd() const { return this->m_imprimirInfAdProd; }
void CppDanfeEscPos::set_imprimirInfAdProd(bool imprimir) { this->m_imprimirInfAdProd = imprimir; }

bool CppDanfeEscPos::get_abrirGaveta() const { return this->m_abrirGaveta; }
void CppDanfeEscPos::set_abrirGaveta(bool abrir) { this->m_abrirGaveta = abrir; }

int CppDanfeEscPos::get_copias() const { return this->m_copias; }
void CppDanfeEscPos::set_copias(int copias) { this->m_copias = qMax(1, copias); }

QString CppDanfeEscPos::get_textoRodape() const { return this->m_textoRodape; }
void CppDanfeEscPos::set_textoRodape(const QString &rodape) { this->m_textoRodape = rodape; }

QString CppDanfeEscPos::erro() const
{
    return this->m_erro;
}

bool CppDanfeEscPos::simplificadoTipo2() const
{
    return this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe->ide->usaDanfeSimplificadoTipo2();
}

bool CppDanfeEscPos::contingencia() const
{
    return this->m_tpEmis == TpEmis::Contingencia_Offline;
}

//emitida em contingência e ainda sem o protocolo de autorização
bool CppDanfeEscPos::pendenteAutorizacao() const
{
    return contingencia()
           && this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->protNFe->get_nProt().isEmpty();
}

bool CppDanfeEscPos::duasVias() const
{
    if (this->m_viaEstabelecimento)
        return *this->m_viaEstabelecimento;
    return simplificadoTipo2() && contingencia();
}

int CppDanfeEscPos::colunasNormais() const
{
    if (this->m_posPrinter)
        return qMax(24, this->m_posPrinter->get_colunasFonteNormal());
    return 48;
}

int CppDanfeEscPos::colunasAtivas() const
{
    if (this->m_posPrinter)
    {
        return this->m_suportaCondensado
                   ? qMax(24, this->m_posPrinter->get_colunasFonteCondensada())
                   : qMax(24, this->m_posPrinter->get_colunasFonteNormal());
    }
    return this->m_suportaCondensado ? 64 : 48;
}

bool CppDanfeEscPos::podeImpressaoLateral() const
{
    if (!this->m_suportaCondensado || colunasNormais() < 48 || !this->m_posPrinter)
        return false;
    const QString _modelo = this->m_posPrinter->get_modeloStr();
    // Drivers Bematech, Elgin e Daruma marcam <mp> como não suportada na CppEscPos.
    return _modelo != QLatin1String("EscBematech")
           && _modelo != QLatin1String("EscElgin")
           && _modelo != QLatin1String("EscDaruma");
}

bool CppDanfeEscPos::imprimir()
{
    return imprimirInterno(false, false);
}

bool CppDanfeEscPos::imprimirResumido()
{
    return imprimirInterno(true, false);
}

bool CppDanfeEscPos::imprimirCancelado()
{
    return imprimirInterno(false, true);
}

bool CppDanfeEscPos::imprimirInterno(bool resumido, bool cancelado)
{
    this->m_erro.clear();

    if (!this->m_posPrinter)
    {
        this->m_erro = QStringLiteral("Impressora ESC/POS (posPrinter) não configurada.");
        return false;
    }

    if (this->m_mod != ModeloDF::NFCe && !simplificadoTipo2())
    {
        this->m_erro = QStringLiteral("Este DANFE atende a NFC-e (modelo 65) e a NF-e com DANFE "
                                      "Simplificado Tipo 2 (modelo 55, tpImp=6).");
        return false;
    }

    const bool _ativouAqui = !this->m_posPrinter->is_ativo();
    if (_ativouAqui && !this->m_posPrinter->ativar())
    {
        this->m_erro = this->m_posPrinter->get_error();
        if (this->m_erro.isEmpty())
            this->m_erro = QStringLiteral("Não foi possível ativar a impressora ESC/POS.");
        return false;
    }

    bool _ok = true;
    const int _totalCopias = qMax(1, this->m_copias);
    const int _totalVias = duasVias() ? 2 : 1;

    for (int _copia = 0; _copia < _totalCopias && _ok; ++_copia)
    {
        for (int _via = 1; _via <= _totalVias && _ok; ++_via)
        {
            const QString _texto = gerarTexto(resumido, cancelado, _via, _totalVias);
            if (!this->m_posPrinter->imprimir(_texto, false, true, true, 1))
            {
                this->m_erro = this->m_posPrinter->get_error();
                _ok = false;
                break;
            }

            this->m_posPrinter->pularLinhas();
            if (this->m_posPrinter->get_cortaPapel())
            {
                const bool _parcial = (this->m_posPrinter->get_tipoCorte() == EscPosTipoCorte::Parcial);
                this->m_posPrinter->cortarPapel(_parcial);
            }
        }
    }

    if (_ok && this->m_abrirGaveta)
    {
        if (!this->m_posPrinter->abrirGaveta())
        {
            this->m_erro = this->m_posPrinter->get_error();
            _ok = false;
        }
    }

    if (_ativouAqui)
        this->m_posPrinter->desativar();

    return _ok;
}

QString CppDanfeEscPos::gerarTexto(bool resumido, bool cancelado, int via, int totalVias) const
{
    if (this->m_mod != ModeloDF::NFCe && !simplificadoTipo2())
        return QString();

    const int _col = colunasAtivas();
    QStringList _blocos;

    _blocos << gerarCabecalho(cancelado, _col);
    if (!resumido)
        _blocos << gerarItens(_col);
    _blocos << gerarTotaisEPagamentos(_col);

    const QString _ibscbs = gerarIbsCbsIs(_col);
    if (!_ibscbs.isEmpty())
        _blocos << _ibscbs;

    _blocos << gerarConsultaChave(_col);
    _blocos << gerarQrCodeEConsumidor(_col, via, totalVias);

    const QString _msgFiscal = gerarMensagemFiscal(_col);
    if (!_msgFiscal.isEmpty())
        _blocos << _msgFiscal;

    const QString _contrib = gerarInteresseContribuinte(_col);
    if (!_contrib.isEmpty())
        _blocos << _contrib;

    return _blocos.join(QLatin1Char('\n'));
}

QString CppDanfeEscPos::gerarCabecalho(bool cancelado, int col) const
{
    const InfNFe *_inf = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe.get();
    const Emit *_emit = _inf->emite.get();
    const bool _tipo2 = simplificadoTipo2();

    const bool _temLogoArquivo = !this->m_pathLogo.isEmpty() && CppUtility::fileExists(this->m_pathLogo);
    const bool _temLogo = this->m_usarLogoNV || _temLogoArquivo;
    const QString _tagLogo = this->m_usarLogoNV
                                 ? QStringLiteral("<logo>")
                                 : (_temLogoArquivo ? QStringLiteral("<bmp>%1</bmp>").arg(this->m_pathLogo) : QString());

    QStringList _linhasEmit;
    if (this->m_imprimirNomeFantasia && !_emit->get_xFant().isEmpty())
        _linhasEmit << QStringLiteral("<n>") + _emit->get_xFant() + QStringLiteral("</n>");
    _linhasEmit << QStringLiteral("<n>") + _emit->get_xNome() + QStringLiteral("</n>");

    QString _docEmit;
    if (!_emit->get_CNPJ().isEmpty())
        _docEmit = QStringLiteral("CNPJ: ") + CppUtility::formatCNPJ(_emit->get_CNPJ());
    else if (!_emit->get_CPF().isEmpty())
        _docEmit = QStringLiteral("CPF: ") + CppUtility::formatCPF(_emit->get_CPF());
    if (this->m_imprimirIE && !_emit->get_IE().isEmpty())
        _docEmit += (_docEmit.isEmpty() ? QString() : QStringLiteral(" ")) + QStringLiteral("IE: ") + _emit->get_IE();
    if (!_docEmit.isEmpty())
        _linhasEmit << _docEmit;

    QString _endEmit = endereco(_emit->enderEmit.get());
    if (_emit->enderEmit->get_CEP() > 0)
        _endEmit += QStringLiteral(" - CEP ") + cep(_emit->enderEmit->get_CEP());
    if (!_endEmit.isEmpty())
        _linhasEmit << _endEmit;

    QString _out;
    if (_temLogo && this->m_imprimirLogoLateral && podeImpressaoLateral())
    {
        const int _colLateral = qMax(20, col / 2);
        QStringList _emitQuebrado;
        for (const QString &_l : _linhasEmit)
            _emitQuebrado.append(quebrarLinhas(_l, _colLateral));
        const int _altura = qMax(140, _emitQuebrado.size() * 26 + 20);

        _out += QStringLiteral("<mp>");
        _out += QStringLiteral("<mp_direcao>0</mp_direcao><mp_esquerda>0</mp_esquerda><mp_topo>0</mp_topo>")
                + QStringLiteral("<mp_largura>200</mp_largura><mp_altura>%1</mp_altura><mp_configurar>").arg(_altura);
        _out += _tagLogo;
        _out += QStringLiteral("<mp_direcao>0</mp_direcao><mp_esquerda>210</mp_esquerda><mp_topo>0</mp_topo>")
                + QStringLiteral("<mp_largura>366</mp_largura><mp_altura>%1</mp_altura><mp_configurar>").arg(_altura);
        _out += envolverCondensado(_emitQuebrado.join(QLatin1Char('\n')), this->m_suportaCondensado);
        _out += QStringLiteral("</mp>\n");
    }
    else
    {
        if (_temLogo)
            _out += QStringLiteral("<ce>") + _tagLogo + QStringLiteral("</ce>\n");
        QStringList _emitFormatado;
        for (const QString &_l : _linhasEmit)
            _emitFormatado.append(quebrarLinhas(_l, col));
        _out += QStringLiteral("<ce>") + envolverCondensado(_emitFormatado.join(QLatin1Char('\n')), this->m_suportaCondensado)
                + QStringLiteral("</ce>\n");
    }

    _out += QStringLiteral("</linha_simples>\n");

    const QString _titulo = _tipo2
                                ? QStringLiteral("DANFE Simplificado Tipo 2")
                                : QStringLiteral("DANFE NFC-e - Documento Auxiliar da Nota Fiscal de Consumidor Eletrônica");
    _out += QStringLiteral("<ce>") + envolverCondensado(quebrarLinhas(_titulo, col).join(QLatin1Char('\n')), this->m_suportaCondensado)
            + QStringLiteral("</ce>\n");

    if (cancelado)
    {
        _out += QStringLiteral("</linha_dupla>\n");
        _out += QStringLiteral("<ce><n>DOCUMENTO CANCELADO</n></ce>\n");
        _out += QStringLiteral("</linha_dupla>\n");
    }
    else if (contingencia())
    {
        _out += QStringLiteral("</linha_simples>\n");
        _out += pendenteAutorizacao()
                    ? QStringLiteral("<ce><n>EMITIDA EM CONTINGÊNCIA\nPendente de autorização</n></ce>\n")
                    : QStringLiteral("<ce><n>EMITIDA EM CONTINGÊNCIA</n></ce>\n");
    }

    _out += QStringLiteral("</linha_simples>");
    return _out;
}

QString CppDanfeEscPos::gerarItens(int col) const
{
    const InfNFe *_inf = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe.get();
    QStringList _linhas;

    const QString _cab = QStringLiteral("CODIGO DESCRICAO QTD UN VL UNIT VL TOTAL");
    _linhas << quebrarLinhas(_cab, col).join(QLatin1Char('\n'));
    _linhas << QStringLiteral("</linha_simples>");

    for (int _i = 0; _i < _inf->det->count(); ++_i)
    {
        const Det *_det = _inf->det->value(_i);
        const Prod *_prod = _det->prod.get();

        QString _codigo = _prod->get_cProd();
        if (this->m_imprimirCodigoEAN && !_prod->get_cEAN().isEmpty()
            && _prod->get_cEAN() != QLatin1String("SEM GTIN"))
        {
            _codigo = _prod->get_cEAN();
        }

        const QString _qtd = numero(_prod->get_qCom(), 0, 4);
        const QString _un = _prod->get_uCom();
        const QString _vUn = numero(_prod->get_vUnCom(), 2, 10);
        const QString _vProd = dinheiro(_prod->get_vProd());

        if (this->m_imprimirEmUmaLinha && col >= 48)
        {
            const QString _dir = QStringLiteral("%1 %2 x %3 %4").arg(_qtd, _un, _vUn, _vProd);
            const QString _esq = QStringLiteral("%1 %2").arg(_codigo, _prod->get_xProd());
            _linhas << padEsquerdaDireita(_esq, _dir, col);
        }
        else
        {
            const QString _linha1 = QStringLiteral("%1 %2").arg(_codigo, _prod->get_xProd());
            _linhas << quebrarLinhas(_linha1, col).join(QLatin1Char('\n'));

            const QString _esq = QStringLiteral("%1 %2 x %3").arg(_qtd, _un, _vUn);
            _linhas << padEsquerdaDireita(_esq, _vProd, col);
        }

        if (this->m_imprimirDescAcrescItem)
        {
            if (_prod->get_vDesc() > 0)
                _linhas << padEsquerdaDireita(QStringLiteral("  Desconto item"), dinheiro(_prod->get_vDesc()), col);
            const double _acrescItem = _prod->get_vFrete() + _prod->get_vSeg() + _prod->get_vOutro();
            if (_acrescItem > 0)
                _linhas << padEsquerdaDireita(QStringLiteral("  Acréscimo item"), dinheiro(_acrescItem), col);
        }

        if (this->m_imprimirInfAdProd && !_det->get_infAdProd().trimmed().isEmpty())
            _linhas << quebrarLinhas(_det->get_infAdProd().trimmed(), col).join(QLatin1Char('\n'));
    }

    _linhas << QStringLiteral("</linha_simples>");
    return envolverCondensado(_linhas.join(QLatin1Char('\n')), this->m_suportaCondensado);
}

QString CppDanfeEscPos::gerarTotaisEPagamentos(int col) const
{
    const InfNFe *_inf = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe.get();
    const IcmsTot *_tot = _inf->total->ICMSTot.get();
    QStringList _linhas;

    const double _acrescimos = _tot->get_vFrete() + _tot->get_vSeg() + _tot->get_vOutro();
    const double _desconto = _tot->get_vDesc();

    _linhas << padEsquerdaDireita(QStringLiteral("Qtd. total de itens"), QString::number(_inf->det->count()), col);
    _linhas << padEsquerdaDireita(QStringLiteral("Valor total R$"), dinheiro(_tot->get_vProd()), col);

    if (_acrescimos > 0)
        _linhas << padEsquerdaDireita(QStringLiteral("Acréscimos R$"), dinheiro(_acrescimos), col);
    if (_desconto > 0)
        _linhas << padEsquerdaDireita(QStringLiteral("Desconto R$"), dinheiro(_desconto), col);
    if (_acrescimos > 0 || _desconto > 0)
        _linhas << QStringLiteral("<n>") + padEsquerdaDireita(QStringLiteral("Valor a Pagar R$"), dinheiro(_tot->get_vNF()), col) + QStringLiteral("</n>");

    _linhas << padEsquerdaDireita(QStringLiteral("FORMA PAGAMENTO"), QStringLiteral("VALOR PAGO R$"), col);

    for (int _i = 0; _i < _inf->pag->detPag->count(); ++_i)
    {
        const DetPag *_det = _inf->pag->detPag->value(_i);
        QString _forma = const_cast<CppDanfeEscPos *>(this)->tPagToNome(_det->get_tPag());
        if (_det->get_tPag() == TPag::Outros && !_det->get_xPag().isEmpty())
            _forma = _det->get_xPag();
        _linhas << padEsquerdaDireita(_forma, dinheiro(_det->get_vPag()), col);
    }

    // O troco é obrigatório, ainda que zero.
    _linhas << padEsquerdaDireita(QStringLiteral("Troco R$"), dinheiro(_inf->pag->get_vTroco()), col);
    _linhas << QStringLiteral("</linha_simples>");

    return envolverCondensado(_linhas.join(QLatin1Char('\n')), this->m_suportaCondensado);
}

QString CppDanfeEscPos::gerarIbsCbsIs(int col) const
{
    const InfNFe *_inf = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe.get();
    const IbsCbsTot *_ibscbs = _inf->total->IBSCBSTot.get();
    const double _vCBS = _ibscbs->gCBS->get_vCBS() + _ibscbs->gTribSN->get_vCBSSN();
    const double _vIBS = _ibscbs->gIBS->get_vIBS() + _ibscbs->gTribSN->get_vIBSSN();
    const double _vIS = _inf->total->ISTot->get_vIS();

    const bool _temIbsCbs = (_ibscbs->get_vBCIBSCBS() > 0 || _vCBS > 0 || _vIBS > 0
                             || !_ibscbs->gTribSN->isEmpty());
    const bool _temIs = (_vIS > 0);
    if (!_temIbsCbs && !_temIs)
        return QString();

    QStringList _linhas;
    if (_temIbsCbs)
    {
        _linhas << padEsquerdaDireita(QStringLiteral("CBS R$"), dinheiro(_vCBS), col);
        _linhas << padEsquerdaDireita(QStringLiteral("IBS R$"), dinheiro(_vIBS), col);
    }
    if (_temIs)
        _linhas << padEsquerdaDireita(QStringLiteral("IS R$"), dinheiro(_vIS), col);
    _linhas << QStringLiteral("</linha_simples>");

    return envolverCondensado(_linhas.join(QLatin1Char('\n')), this->m_suportaCondensado);
}

QString CppDanfeEscPos::gerarConsultaChave(int col) const
{
    const Nfe *_nfe = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo);
    QStringList _linhas;

    _linhas << QStringLiteral("Consulte pela Chave de Acesso em:");
    const QString _url = _nfe->infNFeSupl->get_urlChave().trimmed();
    if (!_url.isEmpty())
        _linhas.append(quebrarLinhas(_url, col));

    const QString _chave = formatarChave(_nfe->get_chNFe());
    if (!_chave.isEmpty())
        _linhas.append(quebrarLinhas(_chave, col));

    _linhas << QStringLiteral("</linha_simples>");
    return QStringLiteral("<ce>")
           + envolverCondensado(_linhas.join(QLatin1Char('\n')), this->m_suportaCondensado)
           + QStringLiteral("</ce>");
}

QString CppDanfeEscPos::gerarConsumidorEProtocolo(int col, int via, int totalVias) const
{
    const Nfe *_nfe = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo);
    const InfNFe *_inf = _nfe->infNFe.get();
    const Ide *_ide = _inf->ide.get();
    const Dest *_dest = _inf->dest.get();
    const bool _tipo2 = simplificadoTipo2();

    QStringList _linhas;

    QString _consumidor;
    if (!_dest->get_CNPJ().isEmpty())
        _consumidor = QStringLiteral("CONSUMIDOR CNPJ: ") + CppUtility::formatCNPJ(_dest->get_CNPJ());
    else if (!_dest->get_CPF().isEmpty())
        _consumidor = QStringLiteral("CONSUMIDOR CPF: ") + CppUtility::formatCPF(_dest->get_CPF());
    else if (!_dest->get_idEstrangeiro().isEmpty())
        _consumidor = QStringLiteral("CONSUMIDOR ID ESTRANGEIRO: ") + _dest->get_idEstrangeiro();
    else
        _consumidor = QStringLiteral("CONSUMIDOR NÃO IDENTIFICADO");
    _linhas.append(quebrarLinhas(_consumidor, col));

    if (!_dest->get_xNome().isEmpty())
        _linhas.append(quebrarLinhas(_dest->get_xNome(), col));

    QString _endDest = endereco(_inf->entrega.get());
    if (_endDest.isEmpty())
        _endDest = endereco(_dest->enderDest.get());
    if (!_endDest.isEmpty())
        _linhas.append(quebrarLinhas(_endDest, col));

    _linhas << QStringLiteral("</linha_simples>");

    QString _ident = QStringLiteral("%1 nº %2 Série %3 %4")
                         .arg(_tipo2 ? QStringLiteral("NF-e") : QStringLiteral("NFC-e"),
                              QString::number(_ide->get_nNF()),
                              QString::number(_ide->get_serie()),
                              dataHora(_ide->get_dhEmi()));
    if (totalVias == 2)
        _ident += (via == 2) ? QStringLiteral(" - Via do Estabelecimento") : QStringLiteral(" - Via do Consumidor");
    _linhas.append(quebrarLinhas(_ident, col));

    //na contingência, o protocolo sai na reimpressão da nota já autorizada
    if (!_nfe->protNFe->get_nProt().isEmpty())
    {
        _linhas.append(quebrarLinhas(
            QStringLiteral("Protocolo de autorização: ") + _nfe->protNFe->get_nProt(), col));
        _linhas.append(quebrarLinhas(
            QStringLiteral("Data de autorização: ") + dataHora(_nfe->protNFe->get_dhRecbto()), col));
    }

    return _linhas.join(QLatin1Char('\n'));
}

QString CppDanfeEscPos::gerarQrCodeEConsumidor(int col, int via, int totalVias) const
{
    const Nfe *_nfe = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo);
    const QString _dadosQr = _nfe->infNFeSupl->get_qrCode().trimmed();
    const bool _temQr = !_dadosQr.isEmpty();

    // QR Code: nível de correção M (1) conforme NT 2026.003, itens 4.4.2 e 4.4.3.
    const QString _blocoQr = _temQr
                                 ? QStringLiteral("<qrcode_error>1</qrcode_error><qrcode>%1</qrcode>").arg(_dadosQr)
                                 : QString();

    if (_temQr && this->m_imprimirQRCodeLateral && podeImpressaoLateral())
    {
        const int _colLateral = qMax(20, col / 2);
        const QString _textoDir = gerarConsumidorEProtocolo(_colLateral, via, totalVias);
        const int _numLinhas = _textoDir.count(QLatin1Char('\n')) + 1;
        const int _altura = qMax(240, _numLinhas * 26 + 30);

        QString _out;
        _out += QStringLiteral("<mp>");
        _out += QStringLiteral("<mp_direcao>0</mp_direcao><mp_esquerda>0</mp_esquerda><mp_topo>0</mp_topo>")
                + QStringLiteral("<mp_largura>230</mp_largura><mp_altura>%1</mp_altura><mp_configurar>").arg(_altura);
        _out += _blocoQr;
        _out += QStringLiteral("<mp_direcao>0</mp_direcao><mp_esquerda>240</mp_esquerda><mp_topo>0</mp_topo>")
                + QStringLiteral("<mp_largura>336</mp_largura><mp_altura>%1</mp_altura><mp_configurar>").arg(_altura);
        _out += envolverCondensado(_textoDir, this->m_suportaCondensado);
        _out += QStringLiteral("</mp>\n");
        _out += QStringLiteral("</linha_simples>");
        return _out;
    }

    QString _out;
    if (_temQr)
        _out += QStringLiteral("<ce>") + _blocoQr + QStringLiteral("</ce>\n</linha_simples>\n");
    _out += QStringLiteral("<ce>")
            + envolverCondensado(gerarConsumidorEProtocolo(col, via, totalVias), this->m_suportaCondensado)
            + QStringLiteral("</ce>\n</linha_simples>");
    return _out;
}

QString CppDanfeEscPos::gerarMensagemFiscal(int col) const
{
    const InfNFe *_inf = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe.get();
    const Ide *_ide = _inf->ide.get();
    QStringList _linhas;

    if (contingencia())
    {
        _linhas << QStringLiteral("<n>EMITIDA EM CONTINGÊNCIA</n>");
        if (pendenteAutorizacao())
            _linhas << QStringLiteral("<n>Pendente de autorização</n>");
    }

    if (_ide->get_tpAmb() == TpAmb::Homologacao)
    {
        _linhas.append(quebrarLinhas(
            QStringLiteral("EMITIDA EM AMBIENTE DE HOMOLOGAÇÃO - SEM VALOR FISCAL"), col));
    }

    const QString _fisco = _inf->infAdic->get_infAdFisco().trimmed();
    if (!_fisco.isEmpty())
        _linhas.append(quebrarLinhas(_fisco, col));

    if (_linhas.isEmpty())
        return QString();

    _linhas << QStringLiteral("</linha_simples>");
    return QStringLiteral("<ce>")
           + envolverCondensado(_linhas.join(QLatin1Char('\n')), this->m_suportaCondensado)
           + QStringLiteral("</ce>");
}

QString CppDanfeEscPos::gerarInteresseContribuinte(int col) const
{
    const InfNFe *_inf = this->m_cppnfe->notafiscal->NFe->value(this->m_recNo)->infNFe.get();
    const IcmsTot *_tot = _inf->total->ICMSTot.get();
    QStringList _linhas;

    QString _infCpl = _inf->infAdic->get_infCpl().trimmed();
    if (!_infCpl.isEmpty())
    {
        _infCpl.replace(QLatin1Char(';'), QLatin1Char('\n'));
        _linhas.append(quebrarLinhas(_infCpl, col));
    }

    if (_tot->get_vTotTrib() > 0)
    {
        const QString _tribLinha = QStringLiteral("Tributos Totais Incidentes (Lei Federal 12.741/2012): R$ %1")
                                       .arg(dinheiro(_tot->get_vTotTrib()));
        if (_tribLinha.size() <= col)
        {
            _linhas << _tribLinha;
        }
        else
        {
            _linhas << padEsquerdaDireita(
                QStringLiteral("Tributos Totais Incidentes (Lei Federal 12.741/2012):"),
                QStringLiteral("R$ ") + dinheiro(_tot->get_vTotTrib()),
                col);
        }
    }

    if (!this->m_textoRodape.trimmed().isEmpty())
        _linhas.append(quebrarLinhas(this->m_textoRodape.trimmed(), col));

    if (_linhas.isEmpty())
        return QString();

    return envolverCondensado(_linhas.join(QLatin1Char('\n')), this->m_suportaCondensado);
}
