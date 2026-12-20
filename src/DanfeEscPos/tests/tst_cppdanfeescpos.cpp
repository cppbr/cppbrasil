#include <QtTest>
#include <QDateTime>
#include <QTimeZone>

#include <CppNFe/cppnfe.h>
#include <DanfeEscPos/CppDanfeEscPos>

namespace {

void preencherNFCeBase(CppNFe &nfe)
{
    auto *nota = nfe.notafiscal->NFe->obj;
    nota->set_chNFe(QStringLiteral("41261212345678000195650010000001231000001234"));

    auto *ide = nota->infNFe->ide.get();
    ide->set_cUF(41);
    ide->set_mod(ModeloDF::NFCe);
    ide->set_serie(1);
    ide->set_nNF(123);
    ide->set_dhEmi(QDateTime(QDate(2026, 12, 18), QTime(18, 30, 15), QTimeZone::fromSecondsAheadOfUtc(-3 * 3600)));
    ide->set_tpNF(TpNF::Saida);
    ide->set_tpImp(TpImp::NFCe);
    ide->set_tpEmis(TpEmis::Normal);
    ide->set_tpAmb(TpAmb::Producao);

    auto *emite = nota->infNFe->emite.get();
    emite->set_CNPJ(QStringLiteral("12345678000195"));
    emite->set_xNome(QStringLiteral("SUPERMERCADO EXEMPLO LTDA"));
    emite->set_xFant(QStringLiteral("MERCADO BOM PRECO"));
    emite->set_IE(QStringLiteral("1234567890"));
    emite->enderEmit->set_xLgr(QStringLiteral("Rua das Flores"));
    emite->enderEmit->set_nro(100);
    emite->enderEmit->set_xBairro(QStringLiteral("Centro"));
    emite->enderEmit->set_xMun(QStringLiteral("Curitiba"));
    emite->enderEmit->set_UF(QStringLiteral("PR"));
    emite->enderEmit->set_CEP(80010000);

    // Item 1
    auto *det1 = nota->infNFe->det->obj;
    det1->prod->set_nItem(1);
    det1->prod->set_cProd(QStringLiteral("001"));
    det1->prod->set_cEAN(QStringLiteral("7891234567895"));
    det1->prod->set_xProd(QStringLiteral("CAFE TORRADO E MOIDO 500G"));
    det1->prod->set_qCom(2.0);
    det1->prod->set_uCom(QStringLiteral("UN"));
    det1->prod->set_vUnCom(18.50);
    det1->prod->set_vProd(37.00);
    det1->prod->set_vDesc(2.00);
    det1->set_infAdProd(QStringLiteral("Lote 2026-A"));
    nota->infNFe->det->add();

    // Item 2
    auto *det2 = nota->infNFe->det->obj;
    det2->prod->set_nItem(2);
    det2->prod->set_cProd(QStringLiteral("002"));
    det2->prod->set_xProd(QStringLiteral("ACUCAR CRISTAL 1KG"));
    det2->prod->set_qCom(1.5);
    det2->prod->set_uCom(QStringLiteral("KG"));
    det2->prod->set_vUnCom(5.00);
    det2->prod->set_vProd(7.50);
    nota->infNFe->det->add();

    // Totais
    auto *tot = nota->infNFe->total->ICMSTot.get();
    tot->set_vProd(44.50);
    tot->set_vDesc(2.00);
    tot->set_vOutro(1.00);
    tot->set_vNF(43.50);
    tot->set_vTotTrib(8.12);

    // Pagamentos
    auto *pag1 = nota->infNFe->pag->detPag->obj;
    pag1->set_tPag(TPag::Dinheiro);
    pag1->set_vPag(30.00);
    nota->infNFe->pag->detPag->add();

    auto *pag2 = nota->infNFe->pag->detPag->obj;
    pag2->set_tPag(TPag::Outros);
    pag2->set_xPag(QStringLiteral("Vale Loja"));
    pag2->set_vPag(20.00);
    nota->infNFe->pag->detPag->add();

    nota->infNFe->pag->set_vTroco(6.50);

    // Suplementar
    nota->infNFeSupl->set_urlChave(QStringLiteral("https://www.fazenda.pr.gov.br/nfce/consulta"));
    nota->infNFeSupl->set_qrCode(QStringLiteral("https://www.fazenda.pr.gov.br/nfce/qrcode?p=41261212345678000195650010000001231000001234|2|1|1|AABBCC"));

    // Consumidor
    nota->infNFe->dest->set_CPF(QStringLiteral("11122233344"));
    nota->infNFe->dest->set_xNome(QStringLiteral("JOAO DA SILVA"));

    // Protocolo
    nota->protNFe->set_nProt(QStringLiteral("141260000123456"));
    nota->protNFe->set_dhRecbto(QDateTime(QDate(2026, 12, 18), QTime(18, 30, 20), QTimeZone::fromSecondsAheadOfUtc(-3 * 3600)));
    nota->protNFe->set_cStat(100);

    // Informações adicionais
    nota->infNFe->infAdic->set_infAdFisco(QStringLiteral("Informacao de interesse do fisco"));
    nota->infNFe->infAdic->set_infCpl(QStringLiteral("Obrigado pela preferencia;Volte sempre"));

    nfe.notafiscal->NFe->add();
}

} // namespace

class TestCppDanfeEscPos : public QObject
{
    Q_OBJECT

private slots:
    void testNfce80mmNormal();
    void testNfce58mmNormal();
    void testNfceResumidoECancelado();
    void testNfceContingenciaEHomologacao();
    void testSimplificadoTipo2DuasViasEIBSCBS();
    void testIbsCbsTribSN();
    void testConsumidorVariacoes();
    void testValidacaoErros();
    void testDriversCallbackEFallbackLateral();
};

void TestCppDanfeEscPos::testNfce80mmNormal()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);

    CppEscPos printer;
    printer.set_colunasFonteNormal(48);

    CppDanfeEscPos danfe(&nfe);
    danfe.set_posPrinter(&printer);
    danfe.set_imprimirIE(true);
    danfe.set_imprimirCodigoEAN(true);
    danfe.set_imprimirDescAcrescItem(true);
    danfe.set_textoRodape(QStringLiteral("Sistema CppBrasil"));

    const QString texto = danfe.gerarTexto();
    QVERIFY(!texto.isEmpty());
    QVERIFY(texto.contains(QStringLiteral("MERCADO BOM PRECO")));
    QVERIFY(texto.contains(QStringLiteral("SUPERMERCADO EXEMPLO LTDA")));
    QVERIFY(texto.contains(QStringLiteral("CNPJ: 12.345.678/0001-95 IE: 1234567890")));
    QVERIFY(texto.contains(QStringLiteral("DANFE NFC-e - Documento Auxiliar")));
    QVERIFY(texto.contains(QStringLiteral("7891234567895 CAFE TORRADO E MOIDO 500G")));
    QVERIFY(texto.contains(QStringLiteral("Lote 2026-A")));
    QVERIFY(texto.contains(QStringLiteral("Desconto item")));
    QVERIFY(texto.contains(QStringLiteral("Qtd. total de itens")));
    QVERIFY(texto.contains(QStringLiteral("Valor total R$")));
    QVERIFY(texto.contains(QStringLiteral("Acréscimos R$")));
    QVERIFY(texto.contains(QStringLiteral("Desconto R$")));
    QVERIFY(texto.contains(QStringLiteral("Valor a Pagar R$")));
    QVERIFY(texto.contains(QStringLiteral("Dinheiro")));
    QVERIFY(texto.contains(QStringLiteral("Vale Loja")));
    QVERIFY(texto.contains(QStringLiteral("Troco R$")));
    QVERIFY(texto.contains(QStringLiteral("4126 1212 3456 7800 0195 6500 1000 0001 2310 0000 1234")));
    QVERIFY(texto.contains(QStringLiteral("<qrcode_error>1</qrcode_error><qrcode>")));
    QVERIFY(texto.contains(QStringLiteral("CONSUMIDOR CPF: 111.222.333-44")));
    QVERIFY(texto.contains(QStringLiteral("Protocolo de autorização: 141260000123456")));
    QVERIFY(texto.contains(QStringLiteral("Tributos Totais Incidentes (Lei Federal 12.741/2012): R$ 8,12")));
    QVERIFY(texto.contains(QStringLiteral("Sistema CppBrasil")));
}

void TestCppDanfeEscPos::testNfce58mmNormal()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);

    CppEscPos printer;
    printer.set_colunasFonteNormal(32);

    CppDanfeEscPos danfe(&nfe);
    danfe.set_posPrinter(&printer);
    danfe.set_suportaCondensado(false);
    danfe.set_imprimirQRCodeLateral(true);

    const QString texto = danfe.gerarTexto();
    QVERIFY(!texto.isEmpty());
    QVERIFY(!texto.contains(QStringLiteral("<c>")));
    QVERIFY(!texto.contains(QStringLiteral("<mp>")));
    QVERIFY(texto.contains(QStringLiteral("DANFE NFC-e")));
}

void TestCppDanfeEscPos::testNfceResumidoECancelado()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);

    CppEscPos printer;
    CppDanfeEscPos danfe(&nfe);
    danfe.set_posPrinter(&printer);

    const QString resumido = danfe.gerarTexto(true, false);
    QVERIFY(!resumido.contains(QStringLiteral("CODIGO DESCRICAO QTD UN VL UNIT VL TOTAL")));
    QVERIFY(!resumido.contains(QStringLiteral("CAFE TORRADO")));
    QVERIFY(resumido.contains(QStringLiteral("Valor total R$")));

    const QString cancelado = danfe.gerarTexto(false, true);
    QVERIFY(cancelado.contains(QStringLiteral("DOCUMENTO CANCELADO")));
}

void TestCppDanfeEscPos::testNfceContingenciaEHomologacao()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);
    auto *nota = nfe.notafiscal->NFe->value(0);
    nota->infNFe->ide->set_tpEmis(TpEmis::Contingencia_Offline);
    nota->infNFe->ide->set_tpAmb(TpAmb::Homologacao);
    nota->protNFe->set_nProt(QString()); //ainda não transmitida

    CppEscPos printer;
    CppDanfeEscPos danfe(&nfe);
    danfe.set_posPrinter(&printer);

    const QString texto = danfe.gerarTexto();
    QVERIFY(texto.contains(QStringLiteral("EMITIDA EM CONTINGÊNCIA")));
    QVERIFY(texto.contains(QStringLiteral("Pendente de autorização")));
    QVERIFY(texto.contains(QStringLiteral("EMITIDA EM AMBIENTE DE HOMOLOGAÇÃO - SEM VALOR FISCAL")));
    QVERIFY(!texto.contains(QStringLiteral("Protocolo de autorização:")));

    //reimpressão depois de autorizada: sai o protocolo, sem a pendência
    nota->protNFe->set_nProt(QStringLiteral("311260000046882"));
    const QString autorizada = danfe.gerarTexto();
    QVERIFY(autorizada.contains(QStringLiteral("EMITIDA EM CONTINGÊNCIA")));
    QVERIFY(autorizada.contains(QStringLiteral("311260000046882")));
    QVERIFY(!autorizada.contains(QStringLiteral("Pendente de autorização")));
}

void TestCppDanfeEscPos::testSimplificadoTipo2DuasViasEIBSCBS()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);
    auto *nota = nfe.notafiscal->NFe->value(0);
    nota->infNFe->ide->set_mod(ModeloDF::NFe);
    nota->infNFe->ide->set_tpImp(TpImp::SimplificadoTipo2);
    nota->infNFe->ide->set_tpEmis(TpEmis::Contingencia_Offline);

    auto *ibscbs = nota->infNFe->total->IBSCBSTot.get();
    ibscbs->set_vBCIBSCBS(43.50);
    ibscbs->gCBS->set_vCBS(3.83);
    ibscbs->gIBS->set_vIBS(7.61);
    nota->infNFe->total->ISTot->set_vIS(1.25);

    QByteArray buffer;
    CppEscPos printer;
    printer.set_porta(QStringLiteral("CALLBACK"));
    printer.get_device()->set_callbackEnvio([&buffer](const QByteArray &dados) {
        buffer.append(dados);
        return true;
    });

    CppDanfeEscPos danfe(nfe);
    danfe.set_posPrinter(&printer);

    QVERIFY(danfe.imprimir());
    QVERIFY(!buffer.isEmpty());

    // Verifica que as 2 vias foram geradas (Via do Consumidor e Via do Estabelecimento)
    const QString via1 = danfe.gerarTexto(false, false, 1, 2);
    const QString via2 = danfe.gerarTexto(false, false, 2, 2);
    QVERIFY(via1.contains(QStringLiteral("DANFE Simplificado Tipo 2")));
    QVERIFY(via1.contains(QStringLiteral("NF-e nº 123")));
    QVERIFY(via1.contains(QStringLiteral("CBS R$")));
    QVERIFY(via1.contains(QStringLiteral("3,83")));
    QVERIFY(via1.contains(QStringLiteral("IBS R$")));
    QVERIFY(via1.contains(QStringLiteral("7,61")));
    QVERIFY(via1.contains(QStringLiteral("IS R$")));
    QVERIFY(via1.contains(QStringLiteral("1,25")));
    QVERIFY(via1.contains(QStringLiteral("Via do Consumidor")));
    QVERIFY(via2.contains(QStringLiteral("Via do Estabelecimento")));

    // Forçando 1 via via override
    const int tamanhoDuasVias = buffer.size();
    buffer.clear();
    danfe.imprimirViaEstabelecimento(false);
    QVERIFY(danfe.imprimir());
    QVERIFY(buffer.size() < tamanhoDuasVias);
}

void TestCppDanfeEscPos::testIbsCbsTribSN()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);
    auto *ibscbs = nfe.notafiscal->NFe->value(0)->infNFe->total->IBSCBSTot.get();
    ibscbs->set_vBCIBSCBS(0.00);
    ibscbs->gTribSN->set_vIBSSN(0.00);
    ibscbs->gTribSN->set_vCBSSN(0.02);

    CppEscPos printer;
    CppDanfeEscPos danfe(&nfe);
    danfe.set_posPrinter(&printer);

    const QString texto = danfe.gerarTexto();
    QVERIFY(texto.contains(QStringLiteral("CBS R$")));
    QVERIFY(texto.contains(QStringLiteral("0,02")));
    QVERIFY(texto.contains(QStringLiteral("IBS R$")));
    QVERIFY(texto.contains(QStringLiteral("0,00")));
}

void TestCppDanfeEscPos::testConsumidorVariacoes()
{
    // CNPJ + endereço de entrega sobrepondo enderDest
    {
        CppNFe nfe;
        preencherNFCeBase(nfe);
        auto *inf = nfe.notafiscal->NFe->value(0)->infNFe.get();
        inf->dest->set_CPF(QString());
        inf->dest->set_CNPJ(QStringLiteral("98765432000110"));
        inf->dest->enderDest->set_xLgr(QStringLiteral("Rua Destino"));
        inf->dest->enderDest->set_nro(10);
        inf->entrega->set_xLgr(QStringLiteral("Av Entrega"));
        inf->entrega->set_nro(999);
        inf->entrega->set_xMun(QStringLiteral("Curitiba"));
        inf->entrega->set_UF(QStringLiteral("PR"));

        CppDanfeEscPos danfe(&nfe);
        const QString texto = danfe.gerarTexto();
        QVERIFY(texto.contains(QStringLiteral("CONSUMIDOR CNPJ: 98.765.432/0001-10")));
        QVERIFY(texto.contains(QStringLiteral("Av Entrega, 999")));
        QVERIFY(!texto.contains(QStringLiteral("Rua Destino")));
    }

    // ID Estrangeiro
    {
        CppNFe nfe;
        preencherNFCeBase(nfe);
        auto *dest = nfe.notafiscal->NFe->value(0)->infNFe->dest.get();
        dest->set_CPF(QString());
        dest->set_idEstrangeiro(QStringLiteral("PASS12345"));

        CppDanfeEscPos danfe(&nfe);
        QVERIFY(danfe.gerarTexto().contains(QStringLiteral("CONSUMIDOR ID ESTRANGEIRO: PASS12345")));
    }

    // Não identificado
    {
        CppNFe nfe;
        preencherNFCeBase(nfe);
        auto *dest = nfe.notafiscal->NFe->value(0)->infNFe->dest.get();
        dest->set_CPF(QString());
        dest->set_xNome(QString());

        CppDanfeEscPos danfe(&nfe);
        QVERIFY(danfe.gerarTexto().contains(QStringLiteral("CONSUMIDOR NÃO IDENTIFICADO")));
    }
}

void TestCppDanfeEscPos::testValidacaoErros()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);
    nfe.notafiscal->NFe->value(0)->infNFe->ide->set_mod(ModeloDF::NFe);
    nfe.notafiscal->NFe->value(0)->infNFe->ide->set_tpImp(TpImp::Retrato);

    CppEscPos printer;
    CppDanfeEscPos danfe(&nfe);

    // Sem posPrinter
    QVERIFY(!danfe.imprimir());
    QVERIFY(!danfe.erro().isEmpty());

    // Modelo 55 Retrato (não suportado por DanfeEscPos)
    danfe.set_posPrinter(&printer);
    QVERIFY(!danfe.imprimir());
    QVERIFY(danfe.erro().contains(QStringLiteral("Simplificado Tipo 2")));
    QVERIFY(danfe.gerarTexto().isEmpty());
}

void TestCppDanfeEscPos::testDriversCallbackEFallbackLateral()
{
    CppNFe nfe;
    preencherNFCeBase(nfe);

    auto testarDriver = [&nfe](CppEscPos &drv, bool esperaModoPagina) {
        QByteArray buf;
        drv.set_porta(QStringLiteral("CALLBACK"));
        drv.get_device()->set_callbackEnvio([&buf](const QByteArray &dados) {
            buf.append(dados);
            return true;
        });

        CppDanfeEscPos danfe(&nfe);
        danfe.set_posPrinter(&drv);
        danfe.set_imprimirQRCodeLateral(true);

        const QString texto = danfe.gerarTexto();
        QCOMPARE(texto.contains(QStringLiteral("<mp>")), esperaModoPagina);
        QVERIFY(danfe.imprimir());
        QVERIFY(!buf.isEmpty());
    };

    CppEscPos epson;
    testarDriver(epson, true);

    CppEscPosBematech bematech;
    testarDriver(bematech, false);

    CppEscPosElgin elgin;
    testarDriver(elgin, false);

    CppEscPosDaruma daruma;
    testarDriver(daruma, false);

    CppEscPosStar star;
    testarDriver(star, true);
}

QTEST_MAIN(TestCppDanfeEscPos)
#include "tst_cppdanfeescpos.moc"
