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

#include "classtrib.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStringList>
#include <CppNFe/infnfe.h>

namespace {

//O portal exporta os indicadores como "Sim"/"Não" e os percentuais como texto com vírgula.
bool lerIndicador(const QJsonObject &linha, const QString &coluna, bool &valor)
{
    const QString texto = linha.value(coluna).toString().trimmed();
    valor = (texto == QStringLiteral("Sim"));
    return valor || texto == QStringLiteral("Não");
}

bool lerPercentual(const QJsonObject &linha, const QString &coluna, double &valor)
{
    const QJsonValue campo = linha.value(coluna);
    bool ok = campo.isDouble();
    valor = ok ? campo.toDouble()
               : campo.toString().trimmed().replace(QLatin1Char(','), QLatin1Char('.')).toDouble(&ok);
    return ok && valor >= 0 && valor <= 100;
}

bool mesmoPercentual(double a, double b)
{
    return qAbs(a - b) < 0.00005; //4 casas decimais no XML
}

class Erros
{
public:
    explicit Erros(int nItem): m_nItem(nItem) {}
    void exigir(bool exigido, bool informado, const QString &grupo, const QString &regra)
    {
        if (exigido && !informado)
            add(QStringLiteral("grupo %1 não informado").arg(grupo), regra);
    }
    void vedar(bool vedado, bool informado, const QString &grupo, const QString &regra)
    {
        if (vedado && informado)
            add(QStringLiteral("grupo %1 informado indevidamente").arg(grupo), regra);
    }
    void add(const QString &texto, const QString &regra)
    {
        m_lista << QStringLiteral("Item %1: %2 (%3).").arg(m_nItem).arg(texto, regra);
    }
    QStringList lista() const { return m_lista; }

private:
    int m_nItem;
    QStringList m_lista;
};

struct RegrasAliquota
{
    QString grupo, difVedado, difExigido, redVedada, redExigida, percentual;
};

//Códigos das regras de gMonoPadrao, gMonoReten e gMonoRet: final 10 exige e final 20 veda.
template <class Grupo>
void validarMono(Erros &erros, const Grupo &grupo, const QString &nome, int regra,
                 bool padrao, bool reten, bool ret)
{
    if (grupo.isEmpty())
        return;
    const auto verificar = [&](bool indicador, bool informado, const QString &subgrupo, int numero) {
        const QString caminho = nome + QLatin1Char('/') + subgrupo;
        erros.exigir(indicador, informado, caminho, QStringLiteral("UB%1-10").arg(numero));
        erros.vedar(!indicador, informado, caminho, QStringLiteral("UB%1-20").arg(numero));
    };
    verificar(padrao, !grupo.gMonoPadrao->isEmpty(), QStringLiteral("gMonoPadrao"), regra);
    verificar(reten, !grupo.gMonoReten->isEmpty(), QStringLiteral("gMonoReten"), regra + 1);
    verificar(ret, !grupo.gMonoRet->isEmpty(), QStringLiteral("gMonoRet"), regra + 2);
}

} // namespace

bool TabelaClassTrib::carregar(const QString &caminhoArquivo)
{
    this->m_error.clear();
    QFile arquivo(caminhoArquivo);
    if (!arquivo.open(QIODevice::ReadOnly))
    {
        this->m_error = QStringLiteral("Erro ao abrir a tabela cClassTrib: %1").arg(arquivo.errorString());
        return false;
    }
    QJsonParseError erro;
    const QJsonDocument json = QJsonDocument::fromJson(arquivo.readAll(), &erro);
    if (erro.error != QJsonParseError::NoError || !json.isArray() || json.array().isEmpty())
    {
        this->m_error = QStringLiteral("A tabela cClassTrib não é o JSON exportado pelo portal da SVRS.");
        return false;
    }

    QHash<QString, Cst> csts;
    QHash<QString, ClassTrib> classes;
    const QJsonArray linhas = json.array();
    for (int i = 0; i < linhas.size(); ++i)
    {
        const QJsonObject linha = linhas.at(i).toObject();
        const QString cst = linha.value(QStringLiteral("Código da Situação Tributária")).toString();
        const QString cClassTrib = linha.value(QStringLiteral("Código da Classificação Tributária")).toString();
        Cst c;
        ClassTrib t;
        t.CST = cst;
        const bool ok = cst.size() == 3 && cClassTrib.size() == 6 && !classes.contains(cClassTrib) &&
            lerIndicador(linha, QStringLiteral("Exige Tributação"), c.gIBSCBS) &&
            lerIndicador(linha, QStringLiteral("Monofásica"), c.gIBSCBSMono) &&
            lerIndicador(linha, QStringLiteral("Redução de Alíquota"), c.gRed) &&
            lerIndicador(linha, QStringLiteral("Diferimento"), c.gDif) &&
            lerIndicador(linha, QStringLiteral("Transferência de Crédito"), c.gTransfCred) &&
            lerIndicador(linha, QStringLiteral("Crédito Presumido IBS Zona Franca de Manaus"), c.gCredPresIBSZFM) &&
            lerIndicador(linha, QStringLiteral("Ajuste de Competência"), c.gAjusteCompet) &&
            lerPercentual(linha, QStringLiteral("Percentual Redução IBS"), t.pRedIBS) &&
            lerPercentual(linha, QStringLiteral("Percentual Redução CBS"), t.pRedCBS) &&
            lerIndicador(linha, QStringLiteral("Tributação Regular"), t.gTribRegular) &&
            lerIndicador(linha, QStringLiteral("Crédito Presumido"), t.gCredPresOper) &&
            lerIndicador(linha, QStringLiteral("Estorno de Crédito"), t.gEstornoCred) &&
            lerIndicador(linha, QStringLiteral("Tributação Monofásica Normal"), t.gMonoPadrao) &&
            lerIndicador(linha, QStringLiteral("Tributação Monofásica sujeita a retenção"), t.gMonoReten) &&
            lerIndicador(linha, QStringLiteral("Tributação Monofásica retida anteriormente"), t.gMonoRet) &&
            lerIndicador(linha, QStringLiteral("NFe"), t.indNFe) &&
            lerIndicador(linha, QStringLiteral("NFCe"), t.indNFCe);
        if (!ok)
        {
            this->m_error = QStringLiteral("Tabela cClassTrib inválida no registro %1 (cClassTrib \"%2\"): "
                                           "coluna ausente, valor inesperado ou código repetido.")
                                .arg(i + 1).arg(cClassTrib);
            return false;
        }
        csts.insert(cst, c);
        classes.insert(cClassTrib, t);
    }
    this->m_cst = csts;
    this->m_classTrib = classes;
    return true;
}

void TabelaClassTrib::clear()
{
    this->m_cst.clear();
    this->m_classTrib.clear();
    this->m_error.clear();
}

bool TabelaClassTrib::isEmpty() const
{
    return this->m_classTrib.isEmpty();
}

QString TabelaClassTrib::get_error() const
{
    return this->m_error;
}

bool TabelaClassTrib::exigeReducao(const QString &CST) const
{
    return this->m_cst.value(CST).gRed;
}

//Ficam de fora, por falta de coluna no arquivo do portal, a vigência do cClassTrib e o
//ind_gpBioDiferenca (UB89, UB94, UB99 e UB104). A UB13-40 (gIBSCBSMono não informado) consta na
//NT 2025.002 v1.61 como implementação futura.
QString TabelaClassTrib::validar(const InfNFe &infNFe) const
{
    if (isEmpty())
        return {};

    const auto &ide = *infNFe.ide;
    const bool nfce = ide.get_mod() == ModeloDF::NFCe;
    const bool compraGov = !ide.gCompraGov->isEmpty();
    const bool perdaEstoque = ide.get_tpNFDebito() == TpNFDebito::PerdaEstoque;
    const bool dispensaGIBSCBS = ide.get_finNFe() == FinNFe::Devolucao ||
        ide.get_tpNFCredito() == TpNFCredito::RetornoRecusaTotalEntrega ||
        ide.get_tpNFCredito() == TpNFCredito::RetornoRecusaParcialEntrega ||
        perdaEstoque || ide.get_tpNFDebito() == TpNFDebito::RetornoRecusaParcialEntrega ||
        (infNFe.emite->get_CRT() == Crt::SimplesNacional &&
         infNFe.emite->get_tpRegimeIBSCBS() == TpRegimeIBSCBS::None);

    QStringList lista;
    for (int i = 0; i < infNFe.det->count(); ++i)
    {
        const auto *det = infNFe.det->value(i);
        const IbsCbs &ibscbs = *det->imposto->IBSCBS;
        const QString cst = ibscbs.get_CST();
        if (cst.isEmpty())
            continue;

        Erros erros(det->prod->get_nItem());
        const auto itCst = this->m_cst.constFind(cst);
        const auto itClass = this->m_classTrib.constFind(ibscbs.get_cClassTrib());
        if (itCst == this->m_cst.constEnd())
            erros.add(QStringLiteral("CST %1 do IBS/CBS inexistente").arg(cst), QStringLiteral("UB13-10"));
        if (itClass == this->m_classTrib.constEnd())
            erros.add(QStringLiteral("cClassTrib %1 inexistente").arg(ibscbs.get_cClassTrib()),
                      QStringLiteral("UB14-10"));
        else if (itClass->CST != cst)
            erros.add(QStringLiteral("cClassTrib %1 incompatível com o CST %2").arg(ibscbs.get_cClassTrib(), cst),
                      QStringLiteral("UB14-20"));
        if (!erros.lista().isEmpty())
        {
            lista << erros.lista();
            continue;
        }
        const Cst &c = *itCst;
        const ClassTrib &t = *itClass;
        if (!(nfce ? t.indNFCe : t.indNFe))
            erros.add(QStringLiteral("cClassTrib %1 não permitido no modelo %2")
                          .arg(ibscbs.get_cClassTrib(), ConvNF::modeloDFToStr(ide.get_mod())),
                      QStringLiteral("UB14-25"));

        const GIBSCBS &g = *ibscbs.gIBSCBS;
        erros.vedar(!c.gIBSCBS, !g.isEmpty(), QStringLiteral("gIBSCBS"), QStringLiteral("UB13-20"));
        erros.exigir(c.gIBSCBS && !dispensaGIBSCBS, !g.isEmpty(), QStringLiteral("gIBSCBS"), QStringLiteral("UB13-30"));
        erros.vedar(!c.gIBSCBSMono, !ibscbs.gIBSCBSMono->isEmpty(), QStringLiteral("gIBSCBSMono"), QStringLiteral("UB13-39"));
        erros.vedar(!c.gTransfCred, !ibscbs.gTransfCred->isEmpty(), QStringLiteral("gTransfCred"), QStringLiteral("UB13-44"));
        erros.exigir(c.gTransfCred, !ibscbs.gTransfCred->isEmpty(), QStringLiteral("gTransfCred"), QStringLiteral("UB13-45"));

        if (c.gIBSCBS && !g.isEmpty())
        {
            const auto validarAliquota = [&](const GDif &dif, const GRed &red, double aliquota,
                                             double pRedTabela, const RegrasAliquota &r) {
                const QString gDif = r.grupo + QStringLiteral("/gDif"), gRed = r.grupo + QStringLiteral("/gRed");
                erros.vedar(!c.gDif, !dif.isEmpty(), gDif, r.difVedado);
                erros.exigir(c.gDif, !dif.isEmpty(), gDif, r.difExigido);
                erros.vedar(!c.gRed && !compraGov, !red.isEmpty(), gRed, r.redVedada);
                if (!c.gRed && !compraGov)
                    return;
                //com alíquota zero, o XmlWrite gera o gRed exigido mesmo sem valores
                const bool informado = !red.isEmpty() || qFuzzyIsNull(aliquota);
                erros.exigir(true, informado, gRed, r.redExigida);
                const double esperado = c.gRed ? pRedTabela : 0.0;
                if (informado && !mesmoPercentual(red.get_pRedAliq(), esperado))
                    erros.add(QStringLiteral("%1/pRedAliq %2 difere do previsto para o cClassTrib %3 (%4)")
                                  .arg(gRed).arg(red.get_pRedAliq()).arg(ibscbs.get_cClassTrib()).arg(esperado),
                              r.percentual);
            };
            validarAliquota(*g.gIBSUF->gDif, *g.gIBSUF->gRed, g.gIBSUF->get_pIBSUF(), t.pRedIBS,
                            {QStringLiteral("gIBSUF"), QStringLiteral("UB22-10"), QStringLiteral("UB22-20"),
                             QStringLiteral("UB26-10"), QStringLiteral("UB26-20"), QStringLiteral("UB27-10")});
            validarAliquota(*g.gIBSMun->gDif, *g.gIBSMun->gRed, g.gIBSMun->get_pIBSMun(), t.pRedIBS,
                            {QStringLiteral("gIBSMun"), QStringLiteral("UB40-20"), QStringLiteral("UB40-10"),
                             QStringLiteral("UB45-10"), QStringLiteral("UB45-20"), QStringLiteral("UB46-10")});
            validarAliquota(*g.gCBS->gDif, *g.gCBS->gRed, g.gCBS->get_pCBS(), t.pRedCBS,
                            {QStringLiteral("gCBS"), QStringLiteral("UB59-20"), QStringLiteral("UB59-10"),
                             QStringLiteral("UB64-10"), QStringLiteral("UB64-20"), QStringLiteral("UB65-10")});

            const GTribRegular &reg = *g.gTribRegular;
            erros.exigir(t.gTribRegular, !reg.isEmpty(), QStringLiteral("gTribRegular"), QStringLiteral("UB68-10"));
            erros.vedar(!t.gTribRegular, !reg.isEmpty(), QStringLiteral("gTribRegular"), QStringLiteral("UB68-11"));
            if (!reg.isEmpty() && !this->m_cst.contains(reg.get_CSTReg()))
                erros.add(QStringLiteral("CSTReg %1 inexistente").arg(reg.get_CSTReg()), QStringLiteral("UB69-10"));
            if (!reg.isEmpty() && !this->m_classTrib.contains(reg.get_cClassTribReg()))
                erros.add(QStringLiteral("cClassTribReg %1 inexistente").arg(reg.get_cClassTribReg()),
                          QStringLiteral("UB70-10"));
        }

        if (c.gIBSCBSMono)
        {
            const GIBSCBSMono &mono = *ibscbs.gIBSCBSMono;
            validarMono(erros, *mono.gIBSMonoAdRem, QStringLiteral("gIBSMonoAdRem"), 86,
                        t.gMonoPadrao, t.gMonoReten, t.gMonoRet);
            validarMono(erros, *mono.gIBSMonoAdValorem, QStringLiteral("gIBSMonoAdValorem"), 91,
                        t.gMonoPadrao, t.gMonoReten, t.gMonoRet);
            validarMono(erros, *mono.gCBSMonoAdRem, QStringLiteral("gCBSMonoAdRem"), 96,
                        t.gMonoPadrao, t.gMonoReten, t.gMonoRet);
            validarMono(erros, *mono.gCBSMonoAdValorem, QStringLiteral("gCBSMonoAdValorem"), 101,
                        t.gMonoPadrao, t.gMonoReten, t.gMonoRet);
        }

        const bool ajuste = !ibscbs.gAjusteCompet->isEmpty();
        erros.vedar(!c.gAjusteCompet, ajuste, QStringLiteral("gAjusteCompet"), QStringLiteral("UB112-10"));
        erros.exigir(c.gAjusteCompet && !nfce, ajuste, QStringLiteral("gAjusteCompet"), QStringLiteral("UB112-20"));

        //Na perda em estoque a UB116-20 exige o estorno, mas a UB116-40 aceita a falta dele com o
        //grupo ICMS informado. Por isso a nota de perda não é recusada aqui.
        const bool estorno = !ibscbs.gEstornoCred->isEmpty();
        erros.vedar(!t.gEstornoCred && !perdaEstoque, estorno, QStringLiteral("gEstornoCred"), QStringLiteral("UB116-10"));
        erros.exigir(t.gEstornoCred && !perdaEstoque && !nfce, estorno, QStringLiteral("gEstornoCred"), QStringLiteral("UB116-20"));

        if (!nfce)
        {
            const int cCredPres = ibscbs.gCredPresOper->get_cCredPres().toInt();
            const bool credPresLivre = det->prod->get_indBemMovelUsado() == IndBemMovelUsado::BemMovelUsado ||
                (!infNFe.emite->get_ISUFEmit().isEmpty() &&
                 (cCredPres == 7 || cCredPres == 10 || cCredPres == 11 || cCredPres == 13));
            erros.vedar(!t.gCredPresOper && !credPresLivre, !ibscbs.gCredPresOper->isEmpty(),
                        QStringLiteral("gCredPresOper"), QStringLiteral("UB120-20"));
            const bool zfm = !ibscbs.gCredPresIBSZFM->isEmpty();
            erros.vedar(!c.gCredPresIBSZFM, zfm, QStringLiteral("gCredPresIBSZFM"), QStringLiteral("UB131-20"));
            erros.exigir(c.gCredPresIBSZFM, zfm, QStringLiteral("gCredPresIBSZFM"), QStringLiteral("UB131-30"));
        }
        lista << erros.lista();
    }
    return lista.join(QLatin1Char('\n'));
}
