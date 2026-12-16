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

#ifndef CONTRANOTAPR_H
#define CONTRANOTAPR_H

#include <CppNFe/convnf.h>
#include <CppBase/cppbrasil_global.h>

//C26 - Contranota de produtor rural (NT 2025.002 v1.60)
class CPPNFE_EXPORT GContranotaPR
{
public:
    void clear();
    bool isEmpty() const;
    CIndOpCN get_cIndOpCN() const;
    void set_cIndOpCN(const CIndOpCN &cIndOpCN);

private:
    CIndOpCN m_cIndOpCN = CIndOpCN::None;
};

#endif // CONTRANOTAPR_H
