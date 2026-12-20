"""Enums da CppNFe com os códigos internos do C++. Gerado por tools/generate.py. Não editar."""
from enum import IntEnum

class CAtivSN(IntEnum):
    None_ = -1
    RevendaIndustrializacaoAnexoI = 1
    BensMateriaisSemICMSAnexoI = 2
    IndustrializacaoZFMAnexoII = 3
    BensMateriaisZFMSemICMSAnexoII = 4
    OperacaoNaoTributavel = 90

class CIndOpCN(IntEnum):
    None_ = -1
    ContranotaFixacao = 1
    ContranotaSimples = 2
    EntradaComplementar = 3
    EntradaSemNotaProdutor = 4
    EntradaNotaProdutorPosterior = 5

class CMotivoEstorno(IntEnum):
    None_ = -1
    ValorMaiorSemNotaReducao = 1
    DestinatarioErrado = 2
    Outros = 9

class CRegTrib(IntEnum):
    None_ = -1
    MicroempresaMunicipal = 1
    Estimativa = 2
    SociedadeProfissionais = 3
    Cooperativa = 4
    MEI = 5
    MEPP = 6

class CondVeic(IntEnum):
    None_ = -1
    Acabado = 1
    Inacabado = 2
    Semiacabado = 3

class Crt(IntEnum):
    None_ = -1
    SimplesNacional = 1
    SimplesExcesso = 2
    RegimeNormal = 3
    SimplesMEI = 4

class CsosnICMS(IntEnum):
    None_ = -1
    ICMSSN101 = 101
    ICMSSN102 = 102
    ICMSSN103 = 103
    ICMSSN201 = 201
    ICMSSN202 = 202
    ICMSSN203 = 203
    ICMSSN300 = 300
    ICMSSN400 = 400
    ICMSSN500 = 500
    ICMSSN900 = 900

class CstCOFINS(IntEnum):
    None_ = -1
    COFINS01 = 1
    COFINS02 = 2
    COFINS03 = 3
    COFINS04 = 4
    COFINS05 = 5
    COFINS06 = 6
    COFINS07 = 7
    COFINS08 = 8
    COFINS09 = 9
    COFINS49 = 49
    COFINS50 = 50
    COFINS51 = 51
    COFINS52 = 52
    COFINS53 = 53
    COFINS54 = 54
    COFINS55 = 55
    COFINS56 = 56
    COFINS60 = 60
    COFINS61 = 61
    COFINS62 = 62
    COFINS63 = 63
    COFINS64 = 64
    COFINS65 = 65
    COFINS66 = 66
    COFINS67 = 67
    COFINS70 = 70
    COFINS71 = 71
    COFINS72 = 72
    COFINS73 = 73
    COFINS74 = 74
    COFINS75 = 75
    COFINS98 = 98
    COFINS99 = 99

class CstICMS(IntEnum):
    None_ = -1
    ICMS00 = 0
    ICMS02 = 1
    ICMS10 = 2
    ICMS15 = 3
    ICMS20 = 4
    ICMS30 = 5
    ICMS40 = 6
    ICMS41 = 7
    ICMS50 = 8
    ICMS51 = 9
    ICMS53 = 10
    ICMS60 = 11
    ICMS61 = 12
    ICMS70 = 13
    ICMS90 = 14
    ICMSPart10 = 15
    ICMSPart90 = 16
    ICMSST41 = 17
    ICMSST60 = 18
    ICMSPart20 = 19

class CstIPI(IntEnum):
    None_ = -1
    IPI00 = 0
    IPI01 = 1
    IPI02 = 2
    IPI03 = 3
    IPI04 = 4
    IPI05 = 5
    IPI49 = 49
    IPI50 = 50
    IPI51 = 51
    IPI52 = 52
    IPI53 = 53
    IPI54 = 54
    IPI55 = 55
    IPI99 = 99

class CstPIS(IntEnum):
    None_ = -1
    PIS01 = 1
    PIS02 = 2
    PIS03 = 3
    PIS04 = 4
    PIS05 = 5
    PIS06 = 6
    PIS07 = 7
    PIS08 = 8
    PIS09 = 9
    PIS49 = 49
    PIS50 = 50
    PIS51 = 51
    PIS52 = 52
    PIS53 = 53
    PIS54 = 54
    PIS55 = 55
    PIS56 = 56
    PIS60 = 60
    PIS61 = 61
    PIS62 = 62
    PIS63 = 63
    PIS64 = 64
    PIS65 = 65
    PIS66 = 66
    PIS67 = 67
    PIS70 = 70
    PIS71 = 71
    PIS72 = 72
    PIS73 = 73
    PIS74 = 74
    PIS75 = 75
    PIS98 = 98
    PIS99 = 99

class FinNFe(IntEnum):
    None_ = -1
    Normal = 1
    Complementar = 2
    Ajuste = 3
    Devolucao = 4
    NotaCredito = 5
    NotaDebito = 6

class HttpType(IntEnum):
    None_ = -1
    HttpQt = 0
    HttpOpenSSL = 1

class IdDest(IntEnum):
    None_ = -1
    Interna = 1
    Interestadual = 2
    Exterior = 3

class IndAutomotor(IntEnum):
    None_ = -1
    Nao = 0
    Sim = 1

class IndBemMovelUsado(IntEnum):
    None_ = -1
    BemMovelUsado = 1
    VendaBemCapital = 2
    RevendaBemCapital = 3

class IndDeduzDeson(IntEnum):
    None_ = -1
    Nao = 0
    Sim = 1

class IndDoacao(IntEnum):
    None_ = -1
    Doacao = 1

class IndEscala(IntEnum):
    None_ = -1
    EscalaRelevante = 0
    EscalaNaoRelevante = 1

class IndFinal(IntEnum):
    None_ = -1
    Normal = 0
    ConsumidorFinal = 1

class IndIEDest(IntEnum):
    None_ = -1
    ContribuinteICMS = 1
    ContribuinteIsento = 2
    NaoContribuinte = 9

class IndISS(IntEnum):
    None_ = -1
    Exigivel = 1
    NaoIncidencia = 2
    Isencao = 3
    Exportacao = 4
    Imunidade = 5
    ExigibilidadeSuspensaDecisaoJudicial = 6
    ExigibilidadeSuspensaProcessoAdministrativo = 7

class IndImport(IntEnum):
    None_ = -1
    Nacional = 0
    Importado = 1

class IndIncentivo(IntEnum):
    None_ = -1
    Sim = 1
    Nao = 2

class IndIntermed(IntEnum):
    None_ = -1
    SemIntermediador = 0
    SitePlataformaTerceiros = 1

class IndPag(IntEnum):
    None_ = -1
    PagamentoAVista = 0
    PagamentoAPrazo = 1

class IndPres(IntEnum):
    None_ = -1
    NaoSeAplica = 0
    Presencial = 1
    PelaInternet = 2
    Teleatendimento = 3
    EntregaDomicilio = 4
    PresencialForaEstabelecimento = 5
    Outros = 9

class IndProc(IntEnum):
    None_ = -1
    SEFAZ = 0
    JusticaFederal = 1
    JusticaEstadual = 2
    SecexRFB = 3
    CONFAZ = 4
    Outros = 9

class IndRefPerda(IntEnum):
    None_ = -1
    IBSCBS = 1
    ICMS = 2
    IBSCBSeICMS = 3

class IndSinc(IntEnum):
    Nao = 0
    Sim = 1

class IndTot(IntEnum):
    None_ = -1
    NaoCompoeTotalNF = 0
    CompoeTotalNF = 1

class IndTransicao408(IntEnum):
    None_ = -1
    Sim = 1

class ModBC(IntEnum):
    None_ = -1
    MargemValorAgregado = 0
    Pauta = 1
    PrecoTabeladoMax = 2
    ValorOperacao = 3

class ModBCST(IntEnum):
    None_ = -1
    PrecoTabelado = 0
    ListaNegativa = 1
    ListaPositiva = 2
    ListaNeutra = 3
    MargemValorAgregado = 4
    Pauta = 5
    ValorOperacao = 6

class ModFrete(IntEnum):
    None_ = -1
    PorContaRemetente = 0
    PorContaDestinatario = 1
    PorContaTerceiros = 2
    ProprioContaRemetente = 3
    ProprioContaDestinatario = 4
    SemFrete = 9

class ModeloDF(IntEnum):
    NFe = 55
    NFCe = 65

class MotDesICMS(IntEnum):
    None_ = -1
    Taxi = 1
    ProdutorAgropecuario = 3
    FrotistaLocadora = 4
    DiplomaticoConsular = 5
    UtilMotocicletasAmazoniaLivreComercio = 6
    Suframa = 7
    VendaOrgaoPublico = 8
    Outros = 9
    DeficienteCondutor = 10
    DeficienteNaoCondutor = 11
    OrgaoFomento = 12
    OlimpiadasRio2016 = 16
    SolicitadoPeloFisco = 90

class MotRedAdRem(IntEnum):
    None_ = -1
    TransporteColetivoPassageiros = 1
    Outros = 9

class Orig(IntEnum):
    None_ = -1
    Nacional = 0
    EstrangeiraImportacaoDireta = 1
    EstrangeiraAdquiridaMercadoInterno = 2
    NacionalImportacaoSuperior40InferiorIgual70 = 3
    NacionalProcessosProdutivosBasicos = 4
    NacionalImportacaoInferiorIgual40 = 5
    EstrangeiraImportacaoDiretaSemSimilarNacional = 6
    EstrangeiraAdquiridaMercadoInternoSemSimilarNacional = 7
    NacionalImportacaoSuperior70 = 8

class ProcEmi(IntEnum):
    None_ = -1
    AplicativoContribuinte = 0
    AvulsaFisco = 1
    AvulsaContribuinte = 2
    ContribuinteAplicativoFisco = 3
    ProvedorAssinaturaAutorizacao = 4

class TBand(IntEnum):
    None_ = -1
    Visa = 1
    Mastercard = 2
    AmericanExpress = 3
    Sorocred = 4
    DinersClub = 5
    Elo = 6
    Hipercard = 7
    Aura = 8
    Cabal = 9
    Alelo = 10
    BanesCard = 11
    CalCard = 12
    Credz = 13
    Discover = 14
    GoodCard = 15
    GreenCard = 16
    Hiper = 17
    JcB = 18
    Mais = 19
    MaxVan = 20
    Policard = 21
    RedeCompras = 22
    Sodexo = 23
    ValeCard = 24
    Verocheque = 25
    VR = 26
    Ticket = 27
    Outros = 99

class TPag(IntEnum):
    None_ = -1
    Dinheiro = 1
    Cheque = 2
    CartaoCredito = 3
    CartaoDebito = 4
    Crediario = 5
    ValeAlimentacao = 10
    ValeRefeicao = 11
    ValePresente = 12
    ValeCombustivel = 13
    DuplicataMercanti = 14
    BoletoBancario = 15
    DepositoBancario = 16
    PixDinamico = 17
    TranferenciaBancaria = 18
    ProgramaFidelidade = 19
    PixEstatico = 20
    CreditoEmLoja = 21
    PagamentoEletronicoNaoInformado = 22
    PixAutomatico = 23
    TefBookTransfer = 24
    SemPagamento = 90
    PagamentoPosterior = 91
    Outros = 99
    CreditoLoja = 5
    Pix = 17

class TpALCZFMCBS(IntEnum):
    None_ = -1
    SemProcessoSuframa = 1
    ComProcessoSuframa = 2

class TpAmb(IntEnum):
    None_ = -1
    Producao = 1
    Homologacao = 2

class TpArma(IntEnum):
    None_ = -1
    UsoPermitido = 0
    UsoRestrito = 1

class TpAto(IntEnum):
    None_ = -1
    TermoAcordo = 8
    RegimeEspecial = 10
    AutorizacaoEspecifica = 12
    AjusteSINIEF = 14
    ConvenioICMS = 15

class TpAutor(IntEnum):
    None_ = -1
    EmpresaEmitente = 1
    EmpresaDestinataria = 2
    EmpresaTerceiros = 3
    Fisco = 5
    RFB = 6
    EmpresaSucessora = 8
    OutrosOrgaos = 9

class TpAutorizacao(IntEnum):
    None_ = -1
    NaoPermite = 0
    PermiteTranspAutTransp = 1

class TpCredPresIBSZFM(IntEnum):
    None_ = -1
    SemCreditoPresumido = 0
    BensConsumoFinal = 1
    BensCapital = 2
    BensIntermediarios = 3
    BensInformatica = 4

class TpEmis(IntEnum):
    None_ = -1
    Normal = 1
    Contingencia_FSIA = 2
    RegimeEspecialNFF_NaoUsarEste = 3
    Contingencia_EPEC = 4
    Contingencia_FSDA = 5
    Contingencia_SVCAN = 6
    Contingencia_SVCRS = 7
    Contingencia_Offline = 9
    Contingencia_NFCe = 9
    Contingencia_SVCSP = 8

class TpEnteGov(IntEnum):
    None_ = -1
    Uniao = 1
    Estado = 2
    DistritoFederal = 3
    Municipio = 4
    ConsorcioPublico = 5
    ComiteGestorIBS = 6

class TpEvento(IntEnum):
    None_ = -1
    CartaCorrecao = 110110
    Cancelamento = 110111
    CancelamentoSubstituicao = 110112
    ComprovanteEntregaNFe = 110130
    CancelComprovanteEntregaNFe = 110131
    EPEC = 110140
    InsucessoEntregaNFe = 110192
    CancelInsucessoEntregaNFe = 110193
    ECONF = 110750
    CancelECONF = 110751
    PedidoProrrogacao1 = 111500
    PedidoProrrogacao2 = 111501
    CancelPedidoProrrogacao1 = 111502
    CancelPedidoProrrogacao2 = 111503
    FiscoPedidoProrrogacao1 = 411500
    FiscoPedidoProrrogacao2 = 411501
    FiscoCancelPedidoProrrogacao1 = 411502
    FiscoCancelPedidoProrrogacao2 = 411503
    AtorInteressadoNFeTransp = 110150
    ConfirmacaoOperacaoDest = 210200
    CienciaOperacaoDest = 210210
    DesconhecimentoOperacaoDest = 210220
    OperacaoNaoRealizadaDest = 210240
    CancelamentoEvento = 110001
    VinculacaoPagamento = 110300
    PagamentoIntegral = 112110
    ImportacaoSemIsencao = 112120
    PerecimentoFornecedor = 112130
    FornecimentoNaoRealizado = 112140
    AtualizacaoPrevisaoEntrega = 112150
    ApropriacaoCreditoPresumido = 211110
    PerecimentoAdquirente = 211124
    AceiteDebito = 211128
    ImobilizacaoItem = 211130
    CreditoCombustivel = 211140
    CreditoAtividadeAdquirente = 211150
    ManifestacaoTransferenciaIBS = 212110
    ManifestacaoTransferenciaCBS = 212120
    DeclaracaoBemNaoInternalizado = 112124
    InformacaoPagamentoAntecipado = 112160
    EstornoCreditoPresumidoNota = 211114
    EstornoCreditoPresumidoEvento = 211118
    CreditoCBSDevolucao = 211122
    AceiteCredito = 211134
    EstornoCreditoCombustivel = 211144
    EstornoCreditoAtividadeSolicitacao = 211154
    EstornoCreditoAtividadeAutomatico = 211158
    DeclaracaoIBSAreaIncentivada = 211170
    ParticipacaoConsorcio = 211180
    EstornoCreditoGenerico = 211190
    TributacaoSimplesNacional = 412140
    ApresentacaoDesembaraco = 412150
    ConclusaoDesembaraco = 412154
    FiscoManifestacaoTransferenciaIBS = 412120
    FiscoManifestacaoTransferenciaCBS = 412130
    AlertaSimulacaoOperacaoEmitente = 400100
    CancelAlertaSimulacaoOperacaoEmitente = 400101
    AlertaSimulacaoOperacaoEmitenteInex = 400104
    CancelAlertaSimulacaoOperacaoEmitenteInex = 400105
    AlertaMercadoriaSemOrigem = 400120
    CancelAlertaMercadoriaSemOrigem = 400121
    DocumentoFiscalInidoneo = 400200
    CancelDocumentoFiscalInidoneo = 400201
    VistoEletronicoFisco = 400300
    CancelVistoEletronicoFisco = 400301
    AlertaSimulacaoOperacaoDest = 500100
    CancelAlertaSimulacaoOperacaoDest = 500101
    AlertaSimulacaoOperacaoDestInex = 500104
    CancelAlertaSimulacaoOperacaoDestInex = 500105
    NFeReferenciada = 410300
    RegistroPassagemNFe = 610500
    CancelRegistroPassagemNFe = 610501
    RegistroPassagemMDFe = 610510
    CancelRegistroPassagemMDFe = 610511
    RegistroPassagemMDFeCTe = 610514
    CancelRegistroPassagemMDFeCTe = 610515
    RegistroPassagemNFeBRId = 610550
    RegistroPassagemAutomaticoMDFe = 610552
    RegistroPassagemAutomaticoMDFeCTe = 610554
    ComprovanteEntregaCTe = 610130
    CancelComprovanteEntregaCTe = 610131
    CTeAutorizado = 610600
    CTeCancelado = 610601
    MDFeAutorizado = 610610
    MDFeCancelado = 610611
    MDFeAutorizadoCTe = 610614
    CancelMDFeAutorizadoCTe = 610615
    AverbacaoExportacao = 790700
    VistoriaSUFRAMA = 990900
    InternalizacaoSUFRAMA = 990910

class TpIdentProd(IntEnum):
    None_ = -1
    RENAVAM = 1
    TIE_PRPM = 2
    RAB = 3
    IMEI = 4
    NumeroSerie = 5
    NumeracaoFabricante = 90
    OutraFormaComprovacao = 91
    SemControle = 99

class TpImp(IntEnum):
    None_ = -1
    SemGeracao = 0
    Retrato = 1
    Paisagem = 2
    Simplificado = 3
    NFCe = 4
    MsgEletronica = 5
    SimplificadoTipo2 = 6

class TpIntegra(IntEnum):
    None_ = -1
    PagamentoIntegrado = 1
    PagamentoNaoIntegrado = 2

class TpIntermedio(IntEnum):
    None_ = -1
    ContaPropria = 1
    ContaOrdem = 2
    Encomenda = 3

class TpMotivo(IntEnum):
    None_ = -1
    RecebedorNaoEncontrado = 1
    RecusaRecebedor = 2
    EnderecoInexistente = 3
    Outros = 4

class TpNF(IntEnum):
    None_ = -1
    Entrada = 0
    Saida = 1

class TpNFCredito(IntEnum):
    None_ = -1
    MultaJuros = 1
    ApropriacaoCredPresIBSZFM = 2
    RetornoRecusaTotalEntrega = 3
    ReducaoValores = 4
    TransfCreditoSucessao = 5
    RetornoRecusaParcialEntrega = 6

class TpNFDebito(IntEnum):
    None_ = -1
    TransfCreditoCooperativa = 1
    AnulacaoCreditoSaidasImunesIsentas = 2
    DebitoNotasNaoProcessadas = 3
    MultaJuros = 4
    TransfCreditoSucessao = 5
    PagamentoAntecipado = 6
    PerdaEstoque = 7
    DesenquadramentoSN = 8
    RetornoRecusaParcialEntrega = 9

class TpOp(IntEnum):
    None_ = -1
    Outros = 0
    VendaConcessionaria = 1
    FaturamentoConsumidorFinal = 2
    VendaGrandesConsumidores = 3

class TpOperGov(IntEnum):
    None_ = -1
    FornecimentoPagamentoPosterior = 1
    RecebimentoPagamentoFornecimentoRealizado = 2
    FornecimentoPagamentoRealizado = 3
    RecebimentoPagamentoFornecimentoPosterior = 4

class TpRBSN(IntEnum):
    None_ = -1
    NaoReceitaBruta = 0
    Interna = 1
    InternaSemCalculo = 2
    ExportacaoDireta = 3
    ExportacaoIndireta = 4
    InternaExportacao = 5
    FornecimentoIncompativel = 9

class TpRegimeIBSCBS(IntEnum):
    None_ = -1
    SimplesRegimeRegular = 1
    PendenteSimplesNacional = 2
    PendenteSimplesExcesso = 3
    PendenteSimplesRegimeRegular = 4

class TpRest(IntEnum):
    None_ = -1
    Naoha = 0
    AlienacaoFiduciaria = 1
    ArrendamentoMercantil = 2
    ReservaDominio = 3
    PenhorVeiculos = 4
    Outras = 9

class TpViaTransp(IntEnum):
    None_ = -1
    Maritima = 1
    Fluvial = 2
    Lacustre = 3
    Aerea = 4
    Postal = 5
    Ferroviaria = 6
    Rodoviaria = 7
    CondutoRedeTransmissao = 8
    MeiosProprios = 9
    EntradaSaidaFicta = 10
    Courier = 11
    EmMaos = 12
    PorReboque = 13

class UF(IntEnum):
    None_ = -1
    RO = 11
    AC = 12
    AM = 13
    RR = 14
    PA = 15
    AP = 16
    TO = 17
    MA = 21
    PI = 22
    CE = 23
    RN = 24
    PB = 25
    PE = 26
    AL = 27
    SE = 28
    BA = 29
    MG = 31
    ES = 32
    RJ = 33
    SP = 35
    PR = 41
    SC = 42
    RS = 43
    MS = 50
    MT = 51
    GO = 52
    DF = 53

class VersaoNF(IntEnum):
    None_ = -1
    v400 = 0

class VersaoQrCodeNF(IntEnum):
    None_ = -1
    v200 = 0
    v300 = 1

__all__ = ['CAtivSN', 'CIndOpCN', 'CMotivoEstorno', 'CRegTrib', 'CondVeic', 'Crt', 'CsosnICMS', 'CstCOFINS', 'CstICMS', 'CstIPI', 'CstPIS', 'FinNFe', 'HttpType', 'IdDest', 'IndAutomotor', 'IndBemMovelUsado', 'IndDeduzDeson', 'IndDoacao', 'IndEscala', 'IndFinal', 'IndIEDest', 'IndISS', 'IndImport', 'IndIncentivo', 'IndIntermed', 'IndPag', 'IndPres', 'IndProc', 'IndRefPerda', 'IndSinc', 'IndTot', 'IndTransicao408', 'ModBC', 'ModBCST', 'ModFrete', 'ModeloDF', 'MotDesICMS', 'MotRedAdRem', 'Orig', 'ProcEmi', 'TBand', 'TPag', 'TpALCZFMCBS', 'TpAmb', 'TpArma', 'TpAto', 'TpAutor', 'TpAutorizacao', 'TpCredPresIBSZFM', 'TpEmis', 'TpEnteGov', 'TpEvento', 'TpIdentProd', 'TpImp', 'TpIntegra', 'TpIntermedio', 'TpMotivo', 'TpNF', 'TpNFCredito', 'TpNFDebito', 'TpOp', 'TpOperGov', 'TpRBSN', 'TpRegimeIBSCBS', 'TpRest', 'TpViaTransp', 'UF', 'VersaoNF', 'VersaoQrCodeNF']
