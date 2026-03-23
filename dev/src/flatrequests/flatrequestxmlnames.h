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


#ifndef FLATREQUESTXMLNAMES_H
#define FLATREQUESTXMLNAMES_H

#include <QString>

namespace Tucuxi {
namespace Gui {
namespace FlatRequest {

namespace FlatRequestXmlNames {
inline const QString TagReport = QStringLiteral("report");
inline const QString TagReports = QStringLiteral("reports");
inline const QString TagFullData = QStringLiteral("name");
inline const QString TagDetailsList = QStringLiteral("details_list");
inline const QString TagDetails = QStringLiteral("details");
inline const QString AttrSite = QStringLiteral("site");
inline const QString AttrDrug = QStringLiteral("drug_name");
inline const QString AttrTime = QStringLiteral("time");
inline const QString AttrUnit = QStringLiteral("unit");
inline const QString AttrValue = QStringLiteral("value");
inline const QString AttrData = QStringLiteral("data");
inline const QString AttrEncounterId = QStringLiteral("encounterid");
inline const QString ValueTypeSex = QStringLiteral("SEX");
inline const QString ValueTypeBirthDate = QStringLiteral("BIRTH_DATE");
inline const QString ValueTypeBodyWeight = QStringLiteral("BODY_WEIGHT");
inline const QString ValueTypeCreatinine = QStringLiteral("CREATININE_MEASURE");
inline const QString ValueTypeSample = QStringLiteral("DRUG_MEASURE");
inline const QString ValueTypeFlowRate = QStringLiteral("FLOW_RATE");
inline const QString ValueTypeDosage = QStringLiteral("DOSAGE");
inline const QString ValueTypeDuration = QStringLiteral("DURATION");
} // namespace FlatRequestXmlNames

} // namespace FlatRequest
} // namespace Gui
} // namespace Tucuxi

#endif // FLATREQUESTXMLNAMES_H
