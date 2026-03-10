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


namespace FlatRequestXmlNames {
    inline const QString report = QStringLiteral("report");
    inline const QString reports = QStringLiteral("reports");
    inline const QString fullData = QStringLiteral("name");
    inline const QString detailsList = QStringLiteral("details_list");
    inline const QString site = QStringLiteral("site");
    inline const QString drug = QStringLiteral("drug_name");
    inline const QString time = QStringLiteral("time");
    inline const QString unit = QStringLiteral("unit");
    inline const QString value = QStringLiteral("value");
    inline const QString data = QStringLiteral("data");
    inline const QString encounterId = QStringLiteral("encounterid");
    inline const QString details = QStringLiteral("details");
} // namespace FlatRequestXmlNames

#endif // FLATREQUESTXMLNAMES_H
