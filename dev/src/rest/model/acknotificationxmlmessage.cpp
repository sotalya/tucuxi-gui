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

#include "acknotificationxmlmessage.h"

#include "core/utils/xmlvalidator.h"

namespace Tucuxi {
namespace Gui {
namespace Rest {


const char* const AckNotificationXmlMessage::_MESSAGE_TYPE = "ACK_NOTIFICATION";

AckNotificationXmlMessage::AckNotificationXmlMessage(QObject* parent) : IngoingXmlMessage(parent) {}

AckNotificationXmlMessage::~AckNotificationXmlMessage() = default;

QString AckNotificationXmlMessage::schemaPath() const
{
    return Tucuxi::Gui::Core::XmlValidator::Acks;
}

QString AckNotificationXmlMessage::messageType() const
{
    return _MESSAGE_TYPE;
}

} // namespace Rest
} // namespace Gui
} // namespace Tucuxi
