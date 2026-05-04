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


#include <QObject>

#include "core/dal/drug/adme.h"

//#include "core/core.h"
#include "core/dal/drug/translatablestring.h"
//#include "core/definitionmanager.h"


namespace Tucuxi {
namespace Gui {
namespace Core {


AUTO_PROPERTY_IMPL(ADME, DMAdmin*, defaultIntake, DefaultIntake)
AUTO_PROPERTY_IMPL(ADME, QString, distribution, Distribution)
AUTO_PROPERTY_IMPL(ADME, QString, elimination, Elimination)
AUTO_PROPERTY_IMPL(ADME, DMAdminList*, intakes, Intakes)

AUTO_PROPERTY_IMPL(ADME, TranslatableString*, comments, Comments)

bool ADME::isValid()
{
    //    if (CORE->definitionManager()->validateIntake(_defaultIntake) && !_distribution.isEmpty() && !_elimination.isEmpty())
    //        return false;
    //    for(int i=0;i<_intakes.size();i++)
    //        if (CORE->definitionManager()->validateIntake(_intakes.at(i)) && !_distribution.isEmpty() && !_elimination.isEmpty())
    //            return false;
    return true;
}


QString formulationAndRoutedescription(const Tucuxi::Core::DMFormulationAndRoute& _formulationAndRoute)
{
    QString result;
    switch (_formulationAndRoute.getAdministrationRoute()) {
    case Tucuxi::Core::AdministrationRoute::Intramuscular:
        result = DMAdmin::tr("Intramuscular");
        break;
    case Tucuxi::Core::AdministrationRoute::IntravenousBolus:
        result = DMAdmin::tr("Intravenous bolus");
        break;
    case Tucuxi::Core::AdministrationRoute::IntravenousDrip:
        result = DMAdmin::tr("Intravenous drip");
        break;
    case Tucuxi::Core::AdministrationRoute::Nasal:
        result = DMAdmin::tr("Nasal");
        break;
    case Tucuxi::Core::AdministrationRoute::Oral:
        result = DMAdmin::tr("Oral");
        break;
    case Tucuxi::Core::AdministrationRoute::Rectal:
        result = DMAdmin::tr("Rectal");
        break;
    case Tucuxi::Core::AdministrationRoute::Subcutaneous:
        result = DMAdmin::tr("Subcutaneous");
        break;
    case Tucuxi::Core::AdministrationRoute::Sublingual:
        result = DMAdmin::tr("Sublingual");
        break;
    case Tucuxi::Core::AdministrationRoute::Transdermal:
        result = DMAdmin::tr("Transdermal");
        break;
    default:
        result = DMAdmin::tr("Undefined");
        break;
    }
    return result;
}

QString formulationAndRoutedescription(const Tucuxi::Core::FormulationAndRoute& _formulationAndRoute)
{
    QString result;
    switch (_formulationAndRoute.getAdministrationRoute()) {
    case Tucuxi::Core::AdministrationRoute::Intramuscular:
        result = DMAdmin::tr("Intramuscular");
        break;
    case Tucuxi::Core::AdministrationRoute::IntravenousBolus:
        result = DMAdmin::tr("Intravenous bolus");
        break;
    case Tucuxi::Core::AdministrationRoute::IntravenousDrip:
        result = DMAdmin::tr("Intravenous drip");
        break;
    case Tucuxi::Core::AdministrationRoute::Nasal:
        result = DMAdmin::tr("Nasal");
        break;
    case Tucuxi::Core::AdministrationRoute::Oral:
        result = DMAdmin::tr("Oral");
        break;
    case Tucuxi::Core::AdministrationRoute::Rectal:
        result = DMAdmin::tr("Rectal");
        break;
    case Tucuxi::Core::AdministrationRoute::Subcutaneous:
        result = DMAdmin::tr("Subcutaneous");
        break;
    case Tucuxi::Core::AdministrationRoute::Sublingual:
        result = DMAdmin::tr("Sublingual");
        break;
    case Tucuxi::Core::AdministrationRoute::Transdermal:
        result = DMAdmin::tr("Transdermal");
        break;
    default:
        result = DMAdmin::tr("Undefined");
        break;
    }
    return result;
}


void Admin::setFormulationAndRoute(Tucuxi::Core::FormulationAndRoute formulationAndRoute)
{
    auto oldInfusion = _formulationAndRoute.hasInfusion();
    _formulationAndRoute = formulationAndRoute;
    setDescription(formulationAndRoutedescription(_formulationAndRoute));
    auto newInfusion = _formulationAndRoute.hasInfusion();
    if (oldInfusion != newInfusion) {
        emit hasInfusionChanged(newInfusion);
    }
}

void DMAdmin::setFormulationAndRoute(Tucuxi::Core::DMFormulationAndRoute formulationAndRoute)
{
    _formulationAndRoute = formulationAndRoute;
    setDescription(formulationAndRoutedescription(_formulationAndRoute));
}

QML_POINTERLIST_CLASS_IMPL(AdminList, Admin)
QML_POINTERLIST_CLASS_IMPL(DMAdminList, DMAdmin)

} // namespace Core
} // namespace Gui
} // namespace Tucuxi
