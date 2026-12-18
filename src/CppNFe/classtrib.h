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

#ifndef CLASSTRIB_H
#define CLASSTRIB_H

#include <QHash>
#include <QString>
#include <CppBase/cppbrasil_global.h>

class InfNFe;

//Tabela de CST e cClassTrib do IBS e da CBS (Informe Técnico 2025.002).
//A tabela muda com frequência e não acompanha a biblioteca. O arquivo lido é o JSON exportado, sem
//filtros, em https://dfe-portal.svrs.rs.gov.br/DFE/ClassificacaoTributaria (botão JSON).
//Com a tabela carregada, Nfe::gerarXML recusa a nota com grupos do IBSCBS exigidos ou vedados pelos
//indicadores da tabela (NT 2025.002). Sem a tabela, nada é verificado.
class CPPNFE_EXPORT TabelaClassTrib
{
public:
    bool carregar(const QString &caminhoArquivo); //em caso de erro, mantém a tabela anterior
    void clear();
    bool isEmpty() const;
    QString get_error() const;
    bool exigeReducao(const QString &CST) const; //ind_gRed = 1
    QString validar(const InfNFe &infNFe) const; //vazio quando não há divergência

private:
    struct Cst
    {
        bool gIBSCBS = false;
        bool gIBSCBSMono = false;
        bool gRed = false;
        bool gDif = false;
        bool gTransfCred = false;
        bool gCredPresIBSZFM = false;
        bool gAjusteCompet = false;
    };
    struct ClassTrib
    {
        QString CST;
        double pRedIBS = 0.0;
        double pRedCBS = 0.0;
        bool gTribRegular = false;
        bool gCredPresOper = false;
        bool gEstornoCred = false;
        bool gMonoPadrao = false;
        bool gMonoReten = false;
        bool gMonoRet = false;
        bool indNFe = false;
        bool indNFCe = false;
    };
    QHash<QString, Cst> m_cst;
    QHash<QString, ClassTrib> m_classTrib;
    QString m_error;
};

#endif // CLASSTRIB_H
