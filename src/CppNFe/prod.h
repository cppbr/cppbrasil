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


#ifndef PROD_H
#define PROD_H

#include <QString>
#include <QStringList>
#include <memory>
#include <CppBase/cppbrasil_global.h>
#include <CppBase/container.h>
#include <CppNFe/di.h>
#include <CppNFe/detexport.h>
#include <CppNFe/rastro.h>
#include <CppNFe/veicprod.h>
#include <CppNFe/med.h>
#include <CppNFe/arma.h>
#include <CppNFe/comb.h>
#include <CppNFe/convnf.h>
#include <CppNFe/gcred.h>
#include <CppNFe/identprod.h>

class CPPNFE_EXPORT Prod
{
public:
    Prod();
    ~Prod();
    void clear();
    int get_nItem() const;
    void set_nItem(const int &nItem);
    QString get_cProd() const;
    void set_cProd(const QString &cProd);
    QString get_cEAN() const;
    void set_cEAN(const QString &cEAN);
    QString get_cBarra() const;
    void set_cBarra(const QString &cBarra);
    QString get_xProd() const;
    void set_xProd(const QString &xProd);
    QString get_NCM() const;
    void set_NCM(const QString &NCM);
    QString get_NVE() const; //primeiro NVE informado
    void set_NVE(const QString &NVE); //substitui todos pelo informado
    QStringList get_listaNVE() const;
    void add_NVE(const QString &NVE); //I05a - 0 a 8 ocorrências
    QString get_EXTIPI() const;
    void set_EXTIPI(const QString &EXTIPI);
    QString get_nDPI() const;
    void set_nDPI(const QString &nDPI);
    QString get_CFOP() const;
    void set_CFOP(const QString &CFOP);
    QString get_uCom() const;
    void set_uCom(const QString &uCom);
    double get_qCom() const;
    void set_qCom(const double &qCom);
    double get_vUnCom() const;
    void set_vUnCom(const double &vUnCom);
    double get_vProd() const;
    void set_vProd(const double &vProd);
    // Valores sem tributos (NT 2026.008): informar os dois. O zero informado é gerado.
    bool has_vUnComLiq() const;
    double get_vUnComLiq() const;
    void set_vUnComLiq(const double &vUnComLiq);
    bool has_vProdLiq() const;
    double get_vProdLiq() const;
    void set_vProdLiq(const double &vProdLiq);
    QString get_cEANTrib() const;
    void set_cEANTrib(const QString &cEANTrib);
    QString get_cBarraTrib() const;
    void set_cBarraTrib(const QString &cBarraTrib);
    QString get_uTrib() const;
    void set_uTrib(const QString &uTrib);
    double get_qTrib() const;
    void set_qTrib(const double &qTrib);
    double get_vUnTrib() const;
    void set_vUnTrib(const double &vUnTrib);
    double get_vFrete() const;
    void set_vFrete(const double &vFrete);
    double get_vSeg() const;
    void set_vSeg(const double &vSeg);
    double get_vDesc() const;
    void set_vDesc(const double &vDesc);
    double get_vOutro() const;
    void set_vOutro(const double &vOutro);
    IndTot get_indTot() const;
    void set_indTot(const IndTot &indTot);
    QString get_CEST() const;
    void set_CEST(const QString &CEST);
    IndEscala get_indEscala() const;
    void set_indEscala(const IndEscala &indEscala);
    QString get_CNPJFab() const;
    void set_CNPJFab(const QString &CNPJFab);
    QString get_cBenef() const;
    void set_cBenef(const QString &cBenef);
    TpCredPresIBSZFM get_tpCredPresIBSZFM() const;
    void set_tpCredPresIBSZFM(const TpCredPresIBSZFM &tpCredPresIBSZFM);
    IndBemMovelUsado get_indBemMovelUsado() const;
    void set_indBemMovelUsado(const IndBemMovelUsado &indBemMovelUsado);
    CAtivSN get_cAtivSN() const;
    void set_cAtivSN(const CAtivSN &cAtivSN);
    QString get_xPed() const;
    void set_xPed(const QString &xPed);
    int get_nItemPed() const;
    void set_nItemPed(const int &nItemPed);
    QString get_nFCI() const;
    void set_nFCI(const QString &nFCI);
    QString get_nRECOPI() const;
    void set_nRECOPI(const QString &nRECOPI);

    std::unique_ptr<Container<Di>> DI;
    std::unique_ptr<Container<DetExport>> detExport;
    std::unique_ptr<Container<Rastro>> rastro;
    std::unique_ptr<VeicProd> veicProd;
    std::unique_ptr<Med> med;
    std::unique_ptr<Container<Arma>> arma;
    std::unique_ptr<Comb> comb;
    std::unique_ptr<Container<GCred>> gCred;
    std::unique_ptr<IdentProd> identProd; //LC01

private:
    int m_nItem; //pertence a tag det H01 - Número do item
    QString m_cProd;
    QString m_cEAN;
    QString m_cBarra;
    QString m_xProd;
    QString m_NCM;
    QStringList m_NVE;
    QString m_EXTIPI;
    QString m_nDPI; //I07
    QString m_CFOP;
    QString m_uCom;
    double m_qCom;
    double m_vUnCom;
    double m_vProd;
    bool m_vUnComLiqInformado = false;
    double m_vUnComLiq = 0.0; //I11b
    bool m_vProdLiqInformado = false;
    double m_vProdLiq = 0.0; //I11c
    QString m_cEANTrib;
    QString m_cBarraTrib;
    QString m_uTrib;
    double m_qTrib;
    double m_vUnTrib;
    double m_vFrete;
    double m_vSeg;
    double m_vDesc;
    double m_vOutro;
    IndTot m_indTot;
    QString m_CEST;
    IndEscala m_indEscala;
    QString m_CNPJFab;
    QString m_cBenef;
    TpCredPresIBSZFM m_tpCredPresIBSZFM = TpCredPresIBSZFM::None; //I05k
    IndBemMovelUsado m_indBemMovelUsado = IndBemMovelUsado::None; //I17c
    CAtivSN m_cAtivSN = CAtivSN::None; //I17d
    //abaixo de detExpor
    QString m_xPed;
    int m_nItemPed;
    QString m_nFCI;
    //abaixo de arma
    QString m_nRECOPI;
};

#endif // PROD_H
