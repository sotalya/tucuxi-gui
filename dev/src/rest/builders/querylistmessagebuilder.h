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


#ifndef QUERYLISTMESSAGEBUILDER_H
#define QUERYLISTMESSAGEBUILDER_H

#include "xmlmessagebuilder.h"

namespace Tucuxi {
namespace Gui {
namespace Rest {


class QueryListMessageBuilder : public XmlMessageBuilder
{
    Q_OBJECT

public:
    explicit QueryListMessageBuilder(QObject* parent = nullptr);
    ~QueryListMessageBuilder() Q_DECL_OVERRIDE;

    [[nodiscard]] Message* message() const Q_DECL_OVERRIDE;
    [[nodiscard]] MessageContent messageContent() const Q_DECL_OVERRIDE;
};

} // namespace Rest
} // namespace Gui
} // namespace Tucuxi

#endif // QUERYLISTMESSAGEBUILDER_H
