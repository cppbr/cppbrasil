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


#ifndef CPPDANFEBRREPORT_H
#define CPPDANFEBRREPORT_H

#include <memory>
#include <optional>
#include <QMap>
#include <QString>
#include <QVariantMap>
#include <CppBase/cppbrasil_global.h>
#include <CppDanfe/cppdanfe.h>

class BrReport;
class BrListDataSource;

/*
DANFE da NF-e (modelo 55) impresso com o BrReport a partir de um modelo .brt,
no leiaute da NT 2026.010 v1.10 (IBS, CBS e IS).

O modelo não acompanha a biblioteca: informe o arquivo .brt em
caminhoArquivo() antes de imprimir. A orientação (retrato ou paisagem)
é a do modelo; a aplicação escolhe o arquivo, por exemplo pelo tpImp da nota.

Os dados chegam ao modelo por variáveis do relatório e pelas fontes de
dados "itens", "duplicatas", "volumes" e "locais". Mantenha os nomes dos
objetos "barcodeChave", "barcodeContingencia", "qrCode", "logo", "infCpl"
e "dadosAdicionais", preenchidos pelo código.

Os nomes dos tributos de cada item mudam conforme o XML (monofásico, IS por
unidade de medida) e chegam nos campos "prod_rot_bases", "prod_rot_aliq_esq",
"prod_rot_aliq_dir", "prod_rot_valor_esq" e "prod_rot_valor_dir". O modelo
deve usar esses campos, e não textos fixos, ao lado das bases, das alíquotas
e dos valores.
*/
class CPPDANFEBRREPORT_EXPORT CppDanfeBrReport: public CppDanfe
{
public:
    CppDanfeBrReport(const CppNFe *cppnfe, const int &recNo = 0);
    CppDanfeBrReport(const CppNFe &cppnfe, const int &recNo = 0);
    virtual ~CppDanfeBrReport();

    //modelo .brt do DANFE (obrigatório).
    virtual void caminhoArquivo(const QString &arquivo);
    virtual void caminhoLogo(const QString &logo);
    //abre a janela de visualização.
    virtual void print();

    //o canhoto é facultativo (NT 2026.010, item 4.6). Padrão: exibir.
    void exibirCanhoto(const bool &exibir);

    /*
    Valores comerciais (NT 2026.010 v1.10, itens 4.8 a 4.11): os valores anunciados
    ou pactuados com o adquirente, com IBS, CBS e IS. O XML ainda não tem campos para
    eles; por isso a aplicação informa, e a biblioteca não calcula nem altera a nota.
    O que não for informado é impresso com o valor do XML.
    */
    //preço unitário com tributos do item nItem. O VLR TOTAL impresso é qCom x vUnCom, e a
    //diferença para o vProd entra no VALOR TOTAL DOS PRODUTOS.
    void valorComercialItem(const int &nItem, const double &vUnCom);
    void valorComercialFrete(const double &vFrete);
    void valorComercialSeguro(const double &vSeg);
    void valorComercialDesconto(const double &vDesc);
    void valorComercialOutros(const double &vOutro);
    //valor final cobrado. Com vNFTot no XML, precisa ser igual a ele; sem este valor,
    //o VALOR TOTAL DA NOTA é o vNFTot ou, na falta dele, o vNF.
    void valorComercialNota(const double &vNota);
    void limparValoresComerciais();

    //envia para a impressora, com ou sem o diálogo de impressão do sistema.
    bool imprimir(const bool &exibirDialogo = true);
    bool exportarPDF(const QString &arquivo);
    //descrição da falha quando print(), imprimir() ou exportarPDF() não concluem.
    QString erro() const;

private:
    Q_DISABLE_COPY(CppDanfeBrReport)

    //as fontes de dados precisam existir enquanto o relatório existir: declaradas antes dele.
    std::unique_ptr<BrListDataSource> m_dsItens;
    std::unique_ptr<BrListDataSource> m_dsDuplicatas;
    std::unique_ptr<BrListDataSource> m_dsVolumes;
    std::unique_ptr<BrListDataSource> m_dsLocais;
    std::unique_ptr<BrReport> m_report;
    bool m_exibirCanhoto = true;
    QString m_erro;
    QMap<int, double> m_comercialItens; //nItem, preço unitário
    std::optional<double> m_comercialFrete;
    std::optional<double> m_comercialSeguro;
    std::optional<double> m_comercialDesconto;
    std::optional<double> m_comercialOutros;
    std::optional<double> m_comercialNota;

    bool preparar();
    bool conferirValoresComerciais();
    double totalComercialProdutos() const;
    bool carregarLeiaute(BrReport &report);
    void carregarDados();
    QVariantMap variaveis() const;
    void vincular(BrReport &report);
    void ajustarDadosAdicionais(BrReport &report) const;
};

#endif // CPPDANFEBRREPORT_H
