<img src="doc/cppbrasil-logo.png" alt="Logotipo do C++ Brasil" width="420">

# Projeto C++ Brasil
![GitHub](https://img.shields.io/github/license/cppbr/cppbrasil?color=blueviolet)

Bibliotecas multiplataforma em C++ e Qt para o desenvolvimento de software ERP, com foco nos documentos fiscais
eletrônicos brasileiros.

## Bibliotecas

| Biblioteca | Pasta | Função |
|---|---|---|
| `CppNFe` | `CppNFe/` e `CppBase/` | Geração, leitura, assinatura, validação e transmissão de NF-e (modelo 55) e NFC-e (modelo 65). Inclui a base comum de `CppBase/`: XML (libxml2), criptografia e certificado (OpenSSL), HTTP e utilitários, compilada dentro da própria `CppNFe`. |
| `CppDanfe` | `CppDanfe/` | Dados e regras do DANFE. Opcional. |
| `CppDanfeBrReport` | `DanfeBrReport/` | Impressão do DANFE com o [BrReport](https://github.com/cppbr/BrReport): NF-e no leiaute da NT 2026.010 v1.10 (`CppDanfeBrReport`), DANFE NFC-e e DANFE Simplificado Tipo 2 da NT 2026.003 (`CppDanfeNFCeBrReport`). Opcional. |
| `CppDanfeEscPos` | `DanfeEscPos/` | Impressão direta do DANFE NFC-e e DANFE Simplificado Tipo 2 em bobina térmica ESC/POS usando a [CppEscPos](https://github.com/cppbr/CppEscPos) (`CppDanfeEscPos`). Opcional. |

Consulte o histórico de commits do repositório para ver as alterações, incluindo mudanças de compatibilidade.

Ambientes testados: Linux, Windows e Android.

# Requisitos

| Dependência | Versão | Observação |
|---|---|---|
| Compilador C++17 | GCC, Clang, MSVC 2022 ou superior, MinGW/llvm-mingw | |
| CMake | 3.16 ou superior | O CMake e o Ninja que acompanham o Qt servem. |
| Qt | 6.5 ou superior | Módulos `Core` e `Network`. O Qt 5 não é mais suportado. |
| OpenSSL | 1.1.1 ou superior | Recomendado 3.x; a série 1.1.1 está fora de suporte. |
| libxml2 | 2.12 ou superior | Recomendado 2.13 ou superior (veja [libxml2](#libxml2-versão-e-recompilação)). |
| zlib | qualquer | No Windows, sem zlib instalada, é usada a que acompanha o Qt. |
| BrReport | 0.2 ou superior | Apenas para a `CppDanfeBrReport`; exige também os módulos `Gui`, `Widgets` e `PrintSupport` do Qt. |
| CppEscPos | 0.1 ou superior | Apenas para a `CppDanfeEscPos` (impressão térmica ESC/POS); exige também os módulos `Gui` e `Widgets` da `CppDanfe`. |
| libiconv | | Apenas se a libxml2 tiver sido compilada com ela. |

As dependências não acompanham o projeto: instale-as antes de compilar. O BrReport é compilado e instalado com o
CMake, pelas instruções do próprio projeto, com o mesmo kit do Qt usado na CppBrasil.

> **Use o mesmo compilador em tudo.** Qt, OpenSSL, libxml2, CppBrasil e a sua aplicação devem ser compilados com o
> mesmo compilador e a mesma versão do runtime. Misturar MSVC com MinGW, ou versões diferentes do GCC do MinGW, corrompe
> a memória em tempo de execução, mesmo quando a compilação e a ligação funcionam.

# Compilação

A compilação é feita pelo `CMakeLists.txt` da pasta `src/`, onde ficam os fontes da biblioteca, sempre em uma pasta
de build separada do código-fonte.

| Opção do CMake | Padrão | Função |
|---|---|---|
| `CPPBRASIL_BUILD_DANFE` | `ON` | Compila a `CppDanfe` e a `CppDanfeBrReport`, que exige o BrReport. Use `OFF` para compilar sem o DANFE do BrReport. |
| `CPPBRASIL_BUILD_DANFE_ESCPOS` | `OFF` | Compila a `CppDanfe` e a `CppDanfeEscPos`, que exige a CppEscPos (sem depender do BrReport). |
| `CPPBRASIL_BUILD_TESTS` | `OFF` | Compila os testes unitários dos módulos habilitados com `Qt6::Test`. |
| `CMAKE_PREFIX_PATH` | | Kit do Qt e, no Windows, as pastas de instalação da libxml2, do BrReport e da CppEscPos (separados por `;`). |
| `OPENSSL_ROOT_DIR` | | Pasta de instalação do OpenSSL, quando fora dos caminhos padrão. |
| `CMAKE_INSTALL_PREFIX` | `/usr` no Linux | Destino do `cmake --install`. |

Os binários ficam em `<pasta de build>/bin` (executáveis e DLLs) e `<pasta de build>/lib`.

## Linux

### 1. Dependências

Debian e Ubuntu:

```bash
sudo apt install build-essential cmake ninja-build libssl-dev libxml2-dev zlib1g-dev
```

Fedora e RHEL:

```bash
sudo dnf install gcc-c++ cmake ninja-build openssl-devel libxml2-devel zlib-devel
```

O Qt pode vir da distribuição (por exemplo, `qt6-base-dev` no Debian/Ubuntu ou `qt6-qtbase-devel` no Fedora), desde
que seja 6.5 ou superior, ou do instalador oficial do Qt. No Fedora/RHEL, libere a assinatura SHA1
(veja [abaixo](#fedorarhel-e-derivados-assinatura-sha1)).

### 2. Configurar e compilar

Sem o DANFE:

```bash
cmake -S src -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCPPBRASIL_BUILD_DANFE=OFF
```

```bash
cmake --build build/release
```

Com o Qt do instalador oficial, informe o kit:

```bash
cmake -S src -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=$HOME/Qt/6.12.0/gcc_64 -DCPPBRASIL_BUILD_DANFE=OFF
```

Com o DANFE, depois de instalar o BrReport (informe a pasta de instalação se ela não for padrão do sistema):

```bash
cmake -S src -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/caminho/BrReport
```

### 3. Instalar

```bash
sudo cmake --install build/release
```

O destino padrão é `/usr`. Para instalar em outro lugar, sem `sudo`, configure com
`-DCMAKE_INSTALL_PREFIX=$HOME/.local` (ou outra pasta) e rode `cmake --install build/release`.

## Windows

No Windows não há gerenciador de pacotes padrão para as dependências: o OpenSSL e a libxml2 precisam ser instalados ou
compilados para o mesmo compilador do kit do Qt. O caminho principal é o **MSVC**; o MinGW também funciona, com as
ressalvas abaixo.

Todos os comandos abaixo são executados no **x64 Native Tools Command Prompt** do Visual Studio (ou em um prompt em que
o `vcvars64.bat` já foi chamado) e com o CMake e o Ninja do Qt no `PATH`:

```bat
set PATH=C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;%PATH%
```

### 1. Qt

Instale pelo instalador oficial o kit **MSVC 2022 64-bit** (`msvc2022_64`). Os exemplos usam `C:\Qt\6.12.0`; ajuste
para a sua versão.

### 2. OpenSSL (MSVC)

Instale o OpenSSL 3.x para Windows 64 bits na versão completa, que traz os cabeçalhos e as bibliotecas de importação
(o pacote "Light" traz só as DLLs). Por exemplo, o instalador "Win64 OpenSSL" de
[slproweb.com](https://slproweb.com/products/Win32OpenSSL.html). A pasta de instalação é a que vai em
`OPENSSL_ROOT_DIR`.

### 3. libxml2 (MSVC)

Não há binários oficiais da libxml2 para Windows; compile-a a partir do código-fonte
([GNOME/libxml2](https://gitlab.gnome.org/GNOME/libxml2/-/releases)) com o mesmo compilador. Sem iconv, zlib e
Python, ela não tem dependências externas, e a CppBrasil não precisa delas:

```bat
cmake -S libxml2-2.15.4 -B libxml2-build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=C:\deps\libxml2-msvc -DBUILD_SHARED_LIBS=ON -DLIBXML2_WITH_ICONV=OFF -DLIBXML2_WITH_ZLIB=OFF -DLIBXML2_WITH_PYTHON=OFF -DLIBXML2_WITH_TESTS=OFF -DLIBXML2_WITH_DOCS=OFF
```

```bat
cmake --build libxml2-build
```

```bat
cmake --install libxml2-build
```

Os módulos usados pela CppBrasil (C14N, para a assinatura, e Schemas, para a validação pelo XSD) já vêm ligados por
padrão.

### 4. Configurar e compilar a CppBrasil

```bat
cmake -S src -B build\msvc -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/msvc2022_64;C:/deps/libxml2-msvc" -DOPENSSL_ROOT_DIR="C:/Program Files/OpenSSL-Win64" -DCPPBRASIL_BUILD_DANFE=OFF
```

```bat
cmake --build build\msvc
```

Para compilar o DANFE, instale o BrReport compilado com o mesmo kit, retire `-DCPPBRASIL_BUILD_DANFE=OFF` e
acrescente a pasta de instalação dele ao `CMAKE_PREFIX_PATH`, por exemplo `"C:/Qt/6.12.0/msvc2022_64;C:/deps/libxml2-msvc;C:/deps/BrReport"`.

Para instalar, configure também `-DCMAKE_INSTALL_PREFIX=C:\deps\cppbrasil` e rode `cmake --install build\msvc`.

### 5. Executar

A aplicação precisa encontrar, no `PATH` ou na própria pasta do executável, a DLL da CppBrasil (`CppNFe.dll`;
`libCppNFe.dll` no MinGW), do Qt (ou use o `windeployqt`), da libxml2 (`libxml2.dll`) e do OpenSSL (`libcrypto-3-x64.dll` e
`libssl-3-x64.dll`). Com o DANFE no BrReport, também `CppDanfe.dll`, `CppDanfeBrReport.dll`, `brreportcore.dll` e
`brreportwidgets.dll`.
Para certificados A1 com algoritmo legado, veja também o [aviso sobre o `legacy.dll`](#certificado-a1-com-algoritmo-legado).

### MinGW

- Qt, OpenSSL, libxml2 e a CppBrasil devem usar exatamente o mesmo toolchain MinGW. O kit `mingw_64` do Qt é compilado
  com uma versão do GCC que pode ser diferente da do MinGW oferecido no instalador; confira a versão nas notas do kit.
  O kit `llvm-mingw_64`, com o toolchain llvm-mingw correspondente do instalador, é a combinação testada.
- Compile a libxml2 como no passo 3, com o compilador do toolchain MinGW.
- O OpenSSL incluído em `C:\Qt\Tools\mingw*\opt` é da série 1.1.1, fora de suporte: não use. Compile o OpenSSL 3.5
  (LTS, a mesma série usada no MSVC) com o toolchain llvm-mingw. O `Configure` do OpenSSL precisa do Perl e do shell
  do MSYS2 (`pacman -S perl`). Como `make`, use o `mingw32-make` que já vem no `bin` do llvm-mingw. Em um shell MSYS2
  com o `bin` do llvm-mingw no início do `PATH`, dentro da pasta do código-fonte do OpenSSL:

  ```sh
  export PATH=/c/Qt/Tools/llvm-mingw2217_64/bin:/usr/bin
  ./Configure mingw64 shared no-tests no-docs CC=clang CXX=clang++ AR=llvm-ar RANLIB=llvm-ranlib RC=llvm-windres --prefix=/c/deps/openssl-llvm-mingw --libdir=lib
  mingw32-make -j8 && mingw32-make install_sw
  ```

  O `--libdir=lib` evita a pasta `lib64`, que o alvo `mingw64` usa por padrão. Testado com o OpenSSL 3.5.9.

  Informe a pasta de instalação em `OPENSSL_ROOT_DIR` e distribua `libcrypto-3-x64.dll` e `libssl-3-x64.dll` junto da
  aplicação. Alternativa sem compilar: o pacote `mingw-w64-clang-x86_64-openssl` do ambiente CLANG64 do MSYS2, que usa o
  mesmo runtime (UCRT e libc++) do llvm-mingw.

## Diagramas dos objetos

- [Objetos da CppNFe](doc/CppNFe-NotaFiscal.png): configurações, nota fiscal e eventos, com a quantidade permitida de cada
  grupo. A imagem é grande: abra e amplie para ler.
- [Container](doc/Container.png): como preencher e ler as listas de objetos, como os itens da nota (`det`).

## Uso na aplicação

Os includes seguem o nome do módulo (`<CppNFe/...>`, `<CppBase/...>`, `<CppDanfe/...>`, `<DanfeBrReport/...>` e
`<DanfeEscPos/...>`), e os arquivos de `CppBase/` fazem parte da `CppNFe`: ligue apenas `-lCppNFe`. Para o DANFE, use
`-lCppDanfeBrReport -lCppDanfe -lCppNFe` (os cabeçalhos do BrReport não são necessários na aplicação). Para o DANFE em
impressora térmica, use `-lCppDanfeEscPos -lCppDanfe -lCppNFe -lCppEscPos` (a aplicação usa os cabeçalhos da CppEscPos).
Em um projeto CMake que inclui a CppBrasil com `add_subdirectory`, basta ligar ao alvo `CppNFe`, `CppDanfeBrReport` ou
`CppDanfeEscPos`.

```cpp
#include <DanfeBrReport/CppDanfeBrReport>

CppDanfeBrReport danfe(cppnfe, 0);     // ponteiro ou referência; nota de índice 0 em cppnfe->notafiscal->NFe
danfe.caminhoArquivo("danfe.brt");    // modelo do BrReport (obrigatório)
danfe.caminhoLogo("logo.png");         // opcional
danfe.exportarPDF("danfe.pdf");        // ou print() para a visualização, imprimir() para a impressora
```

O modelo `.brt` não acompanha a biblioteca: ele é criado e editado no `brdesigner` do BrReport. A orientação, retrato ou
paisagem, é a do modelo informado.

Ao lado das bases, das alíquotas e dos valores dos tributos do item, o modelo deve usar os campos `prod_rot_bases`,
`prod_rot_aliq_esq`, `prod_rot_aliq_dir`, `prod_rot_valor_esq` e `prod_rot_valor_dir`, com `autoStretch` ligado. Os
nomes mudam na tributação monofásica e no IS por unidade de medida. Modelos anteriores, com textos fixos, imprimem o
nome errado nesses casos e precisam ser atualizados.

A NT 2026.010 v1.10 pede no DANFE os valores comerciais, com IBS, CBS e IS, que ainda não têm campo no XML. A aplicação
informa esses valores antes de imprimir; a biblioteca não os calcula e não altera a nota:

```cpp
danfe.valorComercialItem(1, 111.50);   // nItem e preço unitário com tributos; o total é qCom x preço
danfe.valorComercialFrete(50.00);      // também valorComercialSeguro, valorComercialDesconto e valorComercialOutros
danfe.valorComercialNota(161.50);      // valor final cobrado; deve ser igual ao vNFTot, se ele estiver no XML
```

O que não for informado sai com o valor do XML. O total da nota é o `vNFTot` e, na falta dele, o valor comercial
informado ou o `vNF`.

O DANFE NFC-e (modelo 65) e o DANFE Simplificado Tipo 2 (NF-e modelo 55 com `tpImp=6`, NT 2026.003) usam a
`CppDanfeNFCeBrReport`, com um modelo `.brt` de bobina (largura mínima de 56 mm e QR Code de no mínimo 25 x 25 mm). No
Tipo 2 emitido em contingência off-line (`tpEmis=9`), o documento sai com duas vias, a do consumidor e a "Via do
Estabelecimento"; `imprimirViaEstabelecimento()` muda esse padrão.

```cpp
#include <DanfeBrReport/CppDanfeNFCeBrReport>

CppDanfeNFCeBrReport danfe(cppnfe, 0);
danfe.caminhoArquivo("danfe-nfce.brt"); // modelo de bobina (obrigatório)
danfe.imprimir(false);                  // direto na impressora padrão, sem o diálogo
```

O modelo de bobina recebe os itens na fonte de dados `itens` (`prod_cProd`, `prod_xProd`, `prod_qCom`, `prod_uCom`,
`prod_vUnCom`, `prod_vProd`), as formas de pagamento em `pagamentos` (`pag_tPag`, `pag_vPag`) e o restante em variáveis
do relatório; os objetos `qrCode` e `logo` são preenchidos pelo código.

Os XSDs da NF-e não acompanham a biblioteca: informe a pasta deles na configuração (`ConfigNFe::arquivos`) para que a
assinatura e a validação funcionem.

### Impressora térmica ESC/POS

A `CppDanfeEscPos` imprime o DANFE NFC-e e o DANFE Simplificado Tipo 2 direto na impressora térmica, sem modelo `.brt` e
sem o BrReport. Exige a opção `CPPBRASIL_BUILD_DANFE_ESCPOS=ON`. A impressora é configurada pela aplicação, com a classe
da CppEscPos correspondente ao fabricante:

```cpp
#include <DanfeEscPos/CppDanfeEscPos>

CppEscPosDaruma impressora;             // ou CppEscPos (Epson), CppEscPosBematech, CppEscPosElgin, CppEscPosStar
impressora.set_porta("COM6:115200,8,N,1,N");
impressora.set_colunasFonteNormal(48);
impressora.set_paginaCodigo(EscPosPaginaCodigo::CP1252); // conforme a impressora; o padrão é CP850

CppDanfeEscPos danfe(cppnfe, 0);
danfe.set_posPrinter(&impressora);
danfe.caminhoLogo("logo.png");          // opcional
if (!danfe.imprimir())                  // ou imprimirResumido() (sem os itens) e imprimirCancelado()
    qWarning() << danfe.erro();
```

- **Acentos trocados:** a página de código informada não é a da impressora. A Daruma testada usa `CP1252`.
- **Logotipo:** a imagem não é reduzida. Use um arquivo com a largura máxima da bobina (576 pontos na de 80 mm). A Daruma
  testada não centraliza a imagem: inclua a margem branca no próprio arquivo.
- **Logotipo e QR Code laterais:** nas impressoras Bematech, Daruma e Elgin saem sempre centralizados.

Cupom de teste impresso em uma Daruma de 80 mm (dados fictícios, em homologação):

<img src="doc/danfe-nfce-escpos.png" alt="DANFE NFC-e impresso em impressora térmica ESC/POS" width="320">

### Tabela cClassTrib (opcional)

A biblioteca pode conferir, ao gerar a nota, se os grupos do `IBSCBS` combinam com os indicadores do CST e do cClassTrib
(NT 2025.002 e Informe Técnico 2025.002). A tabela muda com frequência e não acompanha a biblioteca: abra a
[página da SVRS](https://dfe-portal.svrs.rs.gov.br/DFE/ClassificacaoTributaria), exporte **sem filtros** pelo botão JSON
e informe o arquivo:

```cpp
if (!cppnfe->configuracoes->tabelaClassTrib->carregar("classificacao_tributaria.json"))
    qWarning() << cppnfe->configuracoes->tabelaClassTrib->get_error();
```

Com a tabela carregada, `gerar()` recusa a nota com divergência, e o `get_error()` de cada nota lista o item, o grupo e a
regra da NT. São conferidos CST e cClassTrib inexistentes ou não permitidos no modelo, os grupos exigidos ou vedados e o
percentual de redução. Sem a tabela, nada disso é verificado.

Mantenha o arquivo atualizado: uma tabela antiga pode recusar uma nota que a SEFAZ aceitaria. O arquivo do portal não traz
a vigência do cClassTrib nem o `ind_gpBioDiferenca`, que por isso não são conferidos.

## Exemplos

Veja o [guia dos exemplos com capturas de tela](examples/README.md).

Os alvos `consoleNFe` e `widgetsNFe` compilam a biblioteca junto, a partir de `src/`.
O exemplo gráfico requer o módulo Qt Widgets. Use `-DCPPBRASIL_EXAMPLES_WIDGETS=OFF` para compilar só o console.

```bash
cmake -S examples -B build/examples -G Ninja -DCMAKE_BUILD_TYPE=Release
```

```bash
cmake --build build/examples
```

No Windows, acrescente o `CMAKE_PREFIX_PATH` e o `OPENSSL_ROOT_DIR` do passo 4. Os executáveis ficam em
`build/examples/bin`. Para o console, copie `consoleNFe.ini.exemplo` como `consoleNFe.ini`, ajuste o emitente,
o certificado e a pasta dos XSDs e rode `consoleNFe --help`. Sem comando, o console abre um menu.
Para distribuir o exemplo gráfico no Windows, execute `windeployqt build/examples/bin/widgetsNFe.exe` com o kit
usado na compilação e siga o passo 5 para disponibilizar as demais DLLs.

Para o exemplo gráfico, execute `widgetsNFe`. O caminho do INI aparece na barra de status e pode ser escolhido
com `widgetsNFe --config arquivo.ini`. Para começar com os dados fictícios do console, copie o modelo
`consoleNFe.ini.exemplo` para outro arquivo e passe essa cópia com `--config`. Os dados fixos da operação,
como destinatário, produtos, alíquotas, série padrão e lote, são editados em `examples/nfe.h`. Recompile após editar.

Os valores preenchidos nos campos de senha são gravados no INI. Nos dois exemplos, deixe a senha do certificado
vazia para usar a variável de ambiente `CPPBR_CERT_SENHA`.

# Avisos importantes

## Fedora/RHEL e derivados: assinatura SHA1
A NF-e é assinada com **RSA-SHA1**, e o OpenSSL do Fedora/RHEL (e derivados, como CentOS Stream, Rocky, Alma e Nobara)
bloqueia assinaturas SHA1 por padrão. Sem liberar, `assinar()` falha com "Erro ao assinar documento"
(`evp_pkey_ctx_set_md: invalid digest`). Libere de uma das formas:

- No sistema todo: `sudo update-crypto-policies --set DEFAULT:SHA1` (para voltar: `--set DEFAULT`).
- Só na aplicação: aponte a variável `OPENSSL_CONF` para um arquivo como este:

```ini
openssl_conf = openssl_init

[openssl_init]
alg_section = evp_properties

[evp_properties]
rh-allow-sha1-signatures = yes
```

Windows, Debian e Ubuntu não têm esse bloqueio.

## Certificado A1 com algoritmo legado
Muitos certificados A1 (`.pfx`) exportados pelo Windows são cifrados com RC2-40, que o OpenSSL 3.x só abre com o módulo
`legacy`. Por padrão, a biblioteca carrega esse módulo quando o certificado precisa dele. Para não carregar, desligue a
opção antes de `carregarCertificado()`:

```cpp
cppnfe->configuracoes->certificado->set_carregarModoLegacy(false); // o padrão é true
```

Com a opção **ligada**, o módulo tem que existir no computador:

- **Windows:** distribua o `legacy.dll` do mesmo OpenSSL junto da aplicação e aponte a variável de ambiente
  `OPENSSL_MODULES` para a pasta dele.
- **Linux:** o módulo é o `legacy.so`. Algumas distribuições o trazem em um pacote separado do OpenSSL.

Com a opção **desligada**, um `.pfx` com RC2-40 não abre, e `get_error()` informa o motivo. Nesse caso, exporte o
certificado de novo com AES-256. Os certificados já cifrados com algoritmos atuais abrem normalmente.

## Certificado do servidor da SEFAZ: raízes da ICP-Brasil
Por padrão, a biblioteca verifica o certificado do servidor. Os autorizadores que usam a ICP-Brasil (SVRS, SP, PR, RS,
BA, MS, MT, AM e outros) exigem a raiz **v10**. Sem ela, a conexão é recusada com "unable to get local issuer
certificate". Baixe a raiz no site do ITI ([gov.br/iti](https://www.gov.br/iti/pt-br)) e informe o arquivo antes de
`carregarCertificado()`:

```cpp
cppnfe->configuracoes->certificado->addCaminhoCertificadoAC("C:/certificados/ICP-Brasilv10.crt");
```

- **Informe a raiz em todas as instalações.** O Windows pode instalar a v10 sozinho, quando outro programa acessa um
  servidor da ICP-Brasil. Por isso, a conexão pode funcionar em um computador e falhar em outro. No Linux, a raiz
  normalmente não acompanha o sistema.
- **O modo legacy não muda isso.** Ele só serve para abrir o `.pfx`: a raiz é necessária com ele ligado ou desligado, e
  informar raízes não abre um `.pfx` com RC2-40.
- **Outras raízes:** as v5, v6, v7, v11 e v12 não eram usadas por nenhum servidor de homologação conferido em dezembro
  de 2026. Se uma UF mudar de raiz, chame a função também para a nova.
- **MT em homologação:** com o TLS 1.3, o servidor não responde e a conexão termina por tempo esgotado. Limite ao TLS 1.2
  com `cppnfe->configuracoes->webservices->set_protocoloSSL(QSsl::TlsV1_2)`. Vale para o HttpQt e o HttpOpenSSL.

Para conectar sem informar a raiz, é preciso desligar a verificação. Não é recomendado, porque a aplicação deixa de
confirmar que está falando com o servidor da SEFAZ:

```cpp
cppnfe->configuracoes->webservices->set_verificarSslSocket(false); // o padrão é true
```

## libxml2: versão e recompilação
- **2.13 ou superior (recomendado):** erros de leitura dos XSDs incluídos pelo schema principal (por exemplo, um
  `leiauteNFe_v4.00.xsd` corrompido) aparecem na mensagem de erro da validação. Na 2.12 ou anterior, esse erro também é
  impresso no stderr da aplicação.
- **2.14 ou superior: o arquivo da biblioteca mudou** de `libxml2.so.2` para `libxml2.so.16` (no Windows, a DLL também
  pode mudar de nome). Ao atualizar a libxml2 a partir da 2.13 ou anterior, **recompile a CppBrasil e a sua aplicação**
  contra a versão nova; os binários compilados com a antiga não carregam a nova.
- A biblioteca funciona com a libxml2 compilada sem a interface antiga SAX1 (`--without-sax1`) e sem iconv.

# Autor
João Elson.

**Site do projeto e fórum para suporte, interação e sugestões**
- https://cppbrasil.com.br
