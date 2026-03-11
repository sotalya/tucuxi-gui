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

#ifndef FLATREQUESTNAMETRANSLATOR_H
#define FLATREQUESTNAMETRANSLATOR_H

#include <QString>

namespace Tucuxi {
namespace Gui {
namespace FlatRequest {

/// \brief The FlatrequestNameTranslator class is a singleton class that provides a method to translate names from the flat request to internal ids used in Tucuxi
/// This is useful to avoid having to update the map for each new name added in the flat request
/// For example, if the flat request contains a name "Sexe", it will be translated to "SEX".
class FlatrequestNameTranslator
{
public:
    static FlatrequestNameTranslator* getInstance();

    /// Translates a name from the flat request to an internal id used in Tucuxi
    /// If the name is not found in the map, it returns the original name
    /// This is useful to avoid having to update the map for each new name added in the flat request
    /// \param name the name to translate
    /// \return the internal id corresponding to the name, or the original name if not found
    QString nameToInternalId(const QString& name);

private:
    FlatrequestNameTranslator();
};

} // namespace FlatRequest
} // namespace Gui
} // namespace Tucuxi

#endif // FLATREQUESTNAMETRANSLATOR_H
