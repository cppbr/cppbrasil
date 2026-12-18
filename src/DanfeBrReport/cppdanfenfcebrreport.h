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


#ifndef CPPDANFENFCEBRREPORT_H
#define CPPDANFENFCEBRREPORT_H

#include <memory>
#include <optional>
#include <QString>
#include <QVariantMap>
#include <CppBase/cppbrasil_global.h>
#include <CppDanfe/cppdanfe.h>

class BrReport;
class BrListDataSource;
class BrDocument;

/*
DANFE em bobina impresso com o BrReport a partir de um modelo .brt:
- DANFE NFC-e (modelo 65), leiaute do Manual de Especificações Técnicas do DANFE NFC-e e QR Code;
- DANFE Simplificado Tipo 2 (NF-e modelo 55 com tpImp=6), NT 2026.003 v1.00.

Os dois têm as mesmas divisões (cabeçalho, itens, totais, IBS/CBS/IS, consulta pela chave,
QR Code, consumidor, identificação e protocolo, mensagem fiscal e mensagem do contribuinte);
os textos que mudam chegam ao modelo por variáveis. O modelo não acompanha a biblioteca:
informe o arquivo .brt em caminhoArquivo() antes de imprimir.

Os dados chegam ao modelo por variáveis do relatório e pelas fontes de dados "itens" e
"pagamentos". Mantenha os nomes dos objetos "qrCode" e "logo", preenchidos pelo código.

Contingência off-line (tpEmis=9) do Simplificado Tipo 2: o documento sai com duas vias, a do
consumidor e a "Via do Estabelecimento", que fica no estabelecimento até a autorização da NF-e
(NT 2026.003, itens 1 e 3.1.9). Use imprimirViaEstabelecimento() para mudar o padrão.
*/
class CPPDANFEBRREPORT_EXPORT CppDanfeNFCeBrReport: public CppDanfe
{
public:
    CppDanfeNFCeBrReport(const CppNFe *cppnfe, const int &recNo = 0);
    CppDanfeNFCeBrReport(const CppNFe &cppnfe, const int &recNo = 0);
    virtual ~CppDanfeNFCeBrReport();

    //modelo .brt do DANFE (obrigatório).
    virtual void caminhoArquivo(const QString &arquivo);
    virtual void caminhoLogo(const QString &logo);
    //abre a janela de visualização.
    virtual void print();

    /*
    Segunda via ("Via do Estabelecimento"). Padrão: impressa somente no Simplificado Tipo 2
    emitido em contingência off-line, como exige a NT 2026.003. Informe true para imprimir
    também em outros casos (por exemplo, NFC-e em contingência, se a UF exigir) ou false
    para imprimir só a via do consumidor (por exemplo, para reimprimir essa via).
    */
    void imprimirViaEstabelecimento(const bool &imprimir);
    void limparViaEstabelecimento();

    //envia para a impressora, com ou sem o diálogo de impressão do sistema.
    bool imprimir(const bool &exibirDialogo = true);
    bool exportarPDF(const QString &arquivo);
    //descrição da falha quando print(), imprimir() ou exportarPDF() não concluem.
    QString erro() const;

private:
    Q_DISABLE_COPY(CppDanfeNFCeBrReport)

    //as fontes de dados precisam existir enquanto o relatório existir: declaradas antes dele.
    std::unique_ptr<BrListDataSource> m_dsItens;
    std::unique_ptr<BrListDataSource> m_dsPagamentos;
    std::unique_ptr<BrReport> m_report;
    std::unique_ptr<BrDocument> m_documento;
    std::optional<bool> m_viaEstabelecimento;
    QString m_erro;

    bool simplificadoTipo2() const;
    bool contingencia() const;
    bool duasVias() const;
    bool preparar();
    bool carregarLeiaute(BrReport &report);
    void carregarDados();
    QVariantMap variaveis() const;
    void vincular(BrReport &report);
};

#endif // CPPDANFENFCEBRREPORT_H
