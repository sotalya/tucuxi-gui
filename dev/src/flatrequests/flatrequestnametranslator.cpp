/*
 * Tucuxi - Tucuxi-gui software.
 * This software is able to perform prediction of drug concentration in blood
 * and to propose dosage adaptations.
 * It has been developed by HEIG-VD, in close collaboration with CHUV.
 * Copyright (C) 2024 HEIG-VD, maintained by Yann Thoma  <yann.thoma@heig-vd.ch>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as
 * published by the Free Software Foundation, either version 3 of the
 * License, or any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <QMap>

#include "flatrequestnametranslator.h"


namespace Tucuxi {
namespace Gui {
namespace FlatRequest {


FlatrequestNameTranslator::FlatrequestNameTranslator() = default;

FlatrequestNameTranslator* FlatrequestNameTranslator::getInstance()
{
    static FlatrequestNameTranslator* instance = nullptr;
    if (instance == nullptr) {
        instance = new FlatrequestNameTranslator();
    }
    return instance;
}

QString FlatrequestNameTranslator::nameToInternalId(const QString& name)
{
    static const QMap<QString, QString> map{
        {"Sexe", "SEX"},
        {"DDN", "BIRTH_DATE"},
        {"poids", "BODY_WEIGHT"},
        {"Dosage creat", "CREATININE_MEASURE"},
        {"Dosage vanco", "DRUG_MEASURE"},
        {"Dosage cefepime", "DRUG_MEASURE"},
        {"Dosage tacrolimus", "DRUG_MEASURE"},
        {"Dosage Residuel cefepime", "DRUG_MEASURE"},
        {"Tx Vorico", "DRUG_MEASURE"},
        {"debit", "FLOW_RATE"},
        {"dose", "DOSAGE"},
        {"durée", "DURATION"},
    };
    return map.value(name, name);
}

} // namespace FlatRequest
} // namespace Gui
} // namespace Tucuxi
