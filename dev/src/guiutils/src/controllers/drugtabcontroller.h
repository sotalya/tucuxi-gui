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


#ifndef DRUGTABCONTROLLER_H
#define DRUGTABCONTROLLER_H

#include <QObject>

#include "abstractviewcontroller.h"
#include "core/utils/autoproperty.h"

namespace Tucuxi {
namespace Gui {
namespace Core {


class ActiveSubstance;
class DrugModel;

} // namespace Core
} // namespace Gui
} // namespace Tucuxi

namespace Tucuxi {
namespace Gui {
namespace GuiUtils {

class DrugTabController : public AbstractViewController
{
    Q_OBJECT

    STD_PROPERTY_DECL(QString, drugHtmlDescription, DrugHtmlDescription)

public:
    DrugTabController(QObject* parent = nullptr);

public slots:

    void setDrugInfo(Tucuxi::Gui::Core::ActiveSubstance* substance);
    void setDrugModelInfo(Tucuxi::Gui::Core::DrugModel* drugModel);
};

} // namespace GuiUtils
} // namespace Gui
} // namespace Tucuxi

#endif // DRUGTABCONTROLLER_H
