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


#ifndef MESSAGEBUILDER_H
#define MESSAGEBUILDER_H

#include <QObject>

#include "messagecontent.h"

namespace Tucuxi {
namespace Gui {
namespace Rest {


class Message;

class MessageBuilder : public QObject
{
    Q_OBJECT

public:
    explicit MessageBuilder(QObject* parent = nullptr);
    ~MessageBuilder() Q_DECL_OVERRIDE;

    [[nodiscard]] virtual Message* message() const = 0;
    virtual void setMessage(Message* message);

    [[nodiscard]] virtual MessageContent messageContent() const = 0;
    virtual void setMessageContent(const MessageContent& content);

protected:
    const Message* _message;
    MessageContent _content;
};

} // namespace Rest
} // namespace Gui
} // namespace Tucuxi

#endif // MESSAGEBUILDER_H
