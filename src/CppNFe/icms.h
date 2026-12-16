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


#ifndef ICMS_H
#define ICMS_H

#include <QString>
#include <CppBase/cppbrasil_global.h>
#include <CppNFe/convnf.h>

class CPPNFE_EXPORT Icms
{
public:
    Icms();
    ~Icms();
    void clear();
    Orig get_orig() const;
    void set_orig(const Orig &orig);
    CstICMS get_CST() const;
    void set_CST(const CstICMS &CST);
    CsosnICMS get_CSOSN() const;
    void set_CSOSN(const CsosnICMS &CSOSN);
    ModBC get_modBC() const;
    void set_modBC(const ModBC &modBC);
    bool has_vBC() const;
    double get_vBC() const;
    void set_vBC(const double &vBC);
    bool has_pICMS() const;
    double get_pICMS() const;
    void set_pICMS(const double &pICMS);
    bool has_vICMS() const;
    double get_vICMS() const;
    void set_vICMS(const double &vICMS);
    double get_pFCP() const;
    void set_pFCP(const double &pFCP);
    double get_vFCP() const;
    void set_vFCP(const double &vFCP);
    double get_vBCFCP() const;
    void set_vBCFCP(const double &vBCFCP);
    ModBCST get_modBCST() const;
    void set_modBCST(const ModBCST &modBCST);
    double get_pMVAST() const;
    void set_pMVAST(const double &pMVAST);
    double get_pRedBCST() const;
    void set_pRedBCST(const double &pRedBCST);
    double get_vBCST() const;
    void set_vBCST(const double &vBCST);
    double get_pICMSST() const;
    void set_pICMSST(const double &pICMSST);
    double get_vICMSST() const;
    void set_vICMSST(const double &vICMSST);
    double get_vBCFCPST() const;
    void set_vBCFCPST(const double &vBCFCPST);
    double get_pFCPST() const;
    void set_pFCPST(const double &pFCPST);
    double get_vFCPST() const;
    void set_vFCPST(const double &vFCPST);
    double get_vICMSDeson() const;
    void set_vICMSDeson(const double &vICMSDeson);
    MotDesICMS get_motDesICMS() const;
    void set_motDesICMS(const MotDesICMS &motDesICMS);
    bool has_vICMSOp() const;
    double get_vICMSOp() const;
    void set_vICMSOp(const double &vICMSOp);
    bool has_pDif() const;
    double get_pDif() const;
    void set_pDif(const double &pDif);
    bool has_vICMSDif() const;
    double get_vICMSDif() const;
    void set_vICMSDif(const double &vICMSDif);
    bool has_ICMSSTRet() const;
    bool has_pST() const;
    bool has_vICMSSubstituto() const;
    bool has_FCPSTRet() const;
    bool has_ICMSEfet() const;
    double get_vBCSTRet() const;
    void set_vBCSTRet(const double &vBCSTRet);
    double get_pST() const;
    void set_pST(const double &pST);
    double get_vICMSSubstituto() const;
    void set_vICMSSubstituto(const double &vICMSSubstituto);
    double get_vICMSSTRet() const;
    void set_vICMSSTRet(const double &vICMSSTRet);
    double get_vBCFCPSTRet() const;
    void set_vBCFCPSTRet(const double &vBCFCPSTRet);
    double get_pFCPSTRet() const;
    void set_pFCPSTRet(const double &pFCPSTRet);
    double get_vFCPSTRet() const;
    void set_vFCPSTRet(const double &vFCPSTRet);
    double get_vBCSTDest() const;
    void set_vBCSTDest(const double &vBCSTDest);
    double get_vICMSSTDest() const;
    void set_vICMSSTDest(const double &vICMSSTDest);
    double get_pRedBCEfet() const;
    void set_pRedBCEfet(const double &pRedBCEfet);
    double get_vBCEfet() const;
    void set_vBCEfet(const double &vBCEfet);
    double get_pICMSEfet() const;
    void set_pICMSEfet(const double &pICMSEfet);
    double get_vICMSEfet() const;
    void set_vICMSEfet(const double &vICMSEfet);
    double get_pBCOp() const;
    void set_pBCOp(const double &pBCOp);
    QString get_UFST() const;
    void set_UFST(const QString &UFST);
    bool has_pRedBC() const;
    double get_pRedBC() const;
    void set_pRedBC(const double &pRedBC);
    QString get_cBenefRBC() const;
    void set_cBenefRBC(const QString &cBenefRBC);
    double get_pCredSN() const;
    void set_pCredSN(const double &pCredSN);
    double get_vCredICMSSN() const;
    void set_vCredICMSSN(const double &vCredICMSSN);
    double get_vICMSSTDeson() const;
    void set_vICMSSTDeson(const double &vICMSSTDeson);
    MotDesICMS get_motDesICMSST() const;
    void set_motDesICMSST(const MotDesICMS &motDesICMSST);
    bool has_FCPDif() const;
    bool has_vFCPEfet() const;
    double get_pFCPDif() const;
    void set_pFCPDif(const double &pFCPDif);
    double get_vFCPDif() const;
    void set_vFCPDif(const double &vFCPDif);
    double get_vFCPEfet() const;
    void set_vFCPEfet(const double &vFCPEfet);
    // Setters preservam zero explicito; clear() restaura ausencia dos opcionais.
    bool has_qBCMono() const;
    double get_qBCMono() const;
    void set_qBCMono(const double &qBCMono);
    bool has_adRemICMS() const;
    double get_adRemICMS() const;
    void set_adRemICMS(const double &adRemICMS);
    bool has_vICMSMono() const;
    double get_vICMSMono() const;
    void set_vICMSMono(const double &vICMSMono);
    bool has_qBCMonoReten() const;
    double get_qBCMonoReten() const;
    void set_qBCMonoReten(const double &qBCMonoReten);
    double get_adRemICMSReten() const;
    void set_adRemICMSReten(const double &adRemICMSReten);
    double get_vICMSMonoReten() const;
    void set_vICMSMonoReten(const double &vICMSMonoReten);
    bool has_pRedAdRem() const;
    double get_pRedAdRem() const;
    void set_pRedAdRem(const double &pRedAdRem);
    MotRedAdRem get_motRedAdRem() const;
    void set_motRedAdRem(const MotRedAdRem &motRedAdRem);
    bool has_vICMSMonoOp() const;
    double get_vICMSMonoOp() const;
    void set_vICMSMonoOp(const double &vICMSMonoOp);
    bool has_vICMSMonoDif() const;
    double get_vICMSMonoDif() const;
    void set_vICMSMonoDif(const double &vICMSMonoDif);
    bool has_qBCMonoRet() const;
    double get_qBCMonoRet() const;
    void set_qBCMonoRet(const double &qBCMonoRet);
    double get_adRemICMSRet() const;
    void set_adRemICMSRet(const double &adRemICMSRet);
    double get_vICMSMonoRet() const;
    void set_vICMSMonoRet(const double &vICMSMonoRet);
    IndDeduzDeson get_indDeduzDeson() const;
    void set_indDeduzDeson(const IndDeduzDeson &indDeduzDeson);
    // Grupo ICMSPrevistoPagtoAntecip (NT 2026.008), sem CST nem CSOSN. O zero informado é gerado.
    bool has_vICMSPrevisto() const;
    double get_vICMSPrevisto() const;
    void set_vICMSPrevisto(const double &vICMSPrevisto);

private:
    bool m_vICMSPrevistoInformado = false;
    double m_vICMSPrevisto = 0.0; //NB02
    IndDeduzDeson m_indDeduzDeson;
    Orig m_orig;
    CstICMS m_CST;
    CsosnICMS m_CSOSN;
    ModBC m_modBC;
    bool m_vBCInformado = false;
    double m_vBC;
    bool m_pICMSInformado = false;
    double m_pICMS;
    bool m_vICMSInformado = false;
    double m_vICMS;
    double m_pFCP;
    double m_vFCP;
    double m_vBCFCP;
    ModBCST m_modBCST;
    double m_pMVAST;
    double m_pRedBCST;
    double m_vBCST;
    double m_pICMSST;
    double m_vICMSST;
    double m_vBCFCPST;
    double m_pFCPST;
    double m_vFCPST;
    double m_vICMSDeson;
    MotDesICMS m_motDesICMS;
    bool m_vICMSOpInformado = false;
    double m_vICMSOp;
    bool m_pDifInformado = false;
    double m_pDif;
    bool m_vICMSDifInformado = false;
    double m_vICMSDif;
    bool m_ICMSSTRetInformado = false;
    bool m_pSTInformado = false;
    bool m_vICMSSubstitutoInformado = false;
    bool m_FCPSTRetInformado = false;
    bool m_ICMSEfetInformado = false;
    double m_vBCSTRet;
    double m_pST;
    double m_vICMSSubstituto;
    double m_vICMSSTRet;
    double m_vBCFCPSTRet;
    double m_pFCPSTRet;
    double m_vFCPSTRet;
    double m_vBCSTDest;
    double m_vICMSSTDest;
    double m_pRedBCEfet;
    double m_vBCEfet;
    double m_pICMSEfet;
    double m_vICMSEfet;
    double m_pBCOp;
    QString m_UFST;
    bool m_pRedBCInformado = false;
    double m_pRedBC;
    QString m_cBenefRBC;
    double m_pCredSN;
    double m_vCredICMSSN;
    double m_vICMSSTDeson;
    MotDesICMS m_motDesICMSST;
    bool m_FCPDifInformado = false;
    bool m_vFCPEfetInformado = false;
    double m_pFCPDif;
    double m_vFCPDif;
    double m_vFCPEfet;
    bool m_qBCMonoInformado = false;
    double m_qBCMono;
    bool m_adRemICMSInformado = false;
    double m_adRemICMS;
    bool m_vICMSMonoInformado = false;
    double m_vICMSMono;
    bool m_qBCMonoRetenInformado = false;
    double m_qBCMonoReten;
    double m_adRemICMSReten;
    double m_vICMSMonoReten;
    bool m_pRedAdRemInformado = false;
    double m_pRedAdRem;
    MotRedAdRem m_motRedAdRem;
    bool m_vICMSMonoOpInformado = false;
    double m_vICMSMonoOp;
    bool m_vICMSMonoDifInformado = false;
    double m_vICMSMonoDif;
    bool m_qBCMonoRetInformado = false;
    double m_qBCMonoRet;
    double m_adRemICMSRet;
    double m_vICMSMonoRet;
};

#endif // ICMS_H
