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


#ifndef CPPDANFEESCPOS_H
#define CPPDANFEESCPOS_H

#include <optional>
#include <QString>
#include <CppBase/cppbrasil_global.h>
#include <CppDanfe/cppdanfe.h>
#include <CppEscPos/CppEscPos>

/*
DANFE em bobina térmica impresso diretamente via comandos ESC/POS (usando a biblioteca CppEscPos):
- DANFE NFC-e (modelo 65), leiaute do Manual de Especificações Técnicas do DANFE NFC-e e QR Code;
- DANFE Simplificado Tipo 2 (NF-e modelo 55 com tpImp=6), NT 2026.003 v1.00.

Contingência off-line (tpEmis=9) do Simplificado Tipo 2: o documento sai com duas vias, a do
consumidor e a "Via do Estabelecimento", que fica no estabelecimento até a autorização da NF-e
(NT 2026.003, itens 1 e 3.1.9). Use imprimirViaEstabelecimento() para mudar o padrão.
*/
class CPPDANFEESCPOS_EXPORT CppDanfeEscPos : public CppDanfe
{
public:
    CppDanfeEscPos(const CppNFe *cppnfe, const int &recNo = 0);
    CppDanfeEscPos(const CppNFe &cppnfe, const int &recNo = 0);
    virtual ~CppDanfeEscPos();

    // Sobrescritas de CppDanfe
    virtual void caminhoLogo(const QString &logo) override;
    virtual void print() override;

    // Impressora ESC/POS associada
    CppEscPos *get_posPrinter() const;
    void set_posPrinter(CppEscPos *printer);

    // Ações de impressão e geração
    bool imprimir();
    bool imprimirResumido();
    bool imprimirCancelado();
    QString gerarTexto(bool resumido = false, bool cancelado = false, int via = 1, int totalVias = 1) const;

    // Controle de vias (mesma semântica de CppDanfeNFCeBrReport)
    void imprimirViaEstabelecimento(const bool &imprimir);
    void limparViaEstabelecimento();

    // Opções de layout e comportamento (padrão get_*/set_*)
    bool get_suportaCondensado() const;
    void set_suportaCondensado(bool suporta);

    bool get_usarLogoNV() const;
    void set_usarLogoNV(bool usar);

    bool get_imprimirLogoLateral() const;
    void set_imprimirLogoLateral(bool lateral);

    bool get_imprimirQRCodeLateral() const;
    void set_imprimirQRCodeLateral(bool lateral);

    bool get_imprimirEmUmaLinha() const;
    void set_imprimirEmUmaLinha(bool umaLinha);

    bool get_imprimirNomeFantasia() const;
    void set_imprimirNomeFantasia(bool imprimir);

    bool get_imprimirIE() const;
    void set_imprimirIE(bool imprimir);

    bool get_imprimirCodigoEAN() const;
    void set_imprimirCodigoEAN(bool ean);

    bool get_imprimirDescAcrescItem() const;
    void set_imprimirDescAcrescItem(bool imprimir);

    bool get_imprimirInfAdProd() const;
    void set_imprimirInfAdProd(bool imprimir);

    bool get_abrirGaveta() const;
    void set_abrirGaveta(bool abrir);

    int get_copias() const;
    void set_copias(int copias);

    QString get_textoRodape() const;
    void set_textoRodape(const QString &rodape);

    QString erro() const;

private:
    Q_DISABLE_COPY(CppDanfeEscPos)

    CppEscPos *m_posPrinter = nullptr;
    std::optional<bool> m_viaEstabelecimento;
    QString m_erro;

    bool m_suportaCondensado = true;
    bool m_usarLogoNV = false;
    bool m_imprimirLogoLateral = false;
    bool m_imprimirQRCodeLateral = false;
    bool m_imprimirEmUmaLinha = false;
    bool m_imprimirNomeFantasia = true;
    bool m_imprimirIE = false;
    bool m_imprimirCodigoEAN = false;
    bool m_imprimirDescAcrescItem = false;
    bool m_imprimirInfAdProd = true;
    bool m_abrirGaveta = false;
    int m_copias = 1;
    QString m_textoRodape;

    bool simplificadoTipo2() const;
    bool contingencia() const;
    bool pendenteAutorizacao() const;
    bool duasVias() const;
    int colunasAtivas() const;
    int colunasNormais() const;
    bool podeImpressaoLateral() const;

    bool imprimirInterno(bool resumido, bool cancelado);
    QString gerarCabecalho(bool cancelado, int col) const;
    QString gerarItens(int col) const;
    QString gerarTotaisEPagamentos(int col) const;
    QString gerarIbsCbsIs(int col) const;
    QString gerarConsultaChave(int col) const;
    QString gerarQrCodeEConsumidor(int col, int via, int totalVias) const;
    QString gerarConsumidorEProtocolo(int col, int via, int totalVias) const;
    QString gerarMensagemFiscal(int col) const;
    QString gerarInteresseContribuinte(int col) const;
};

#endif // CPPDANFEESCPOS_H
