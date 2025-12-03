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


#ifndef WEBSOCKETTRANSPORT_H
#define WEBSOCKETTRANSPORT_H

#include <QObject>

#include <QtWebChannel/QWebChannelAbstractTransport>
#include <QtWebSockets/QtWebSockets>

namespace Tucuxi {
namespace Gui {
namespace GuiUtils {

class WebSocketTransport : public QWebChannelAbstractTransport
{
    Q_OBJECT
public:
    explicit WebSocketTransport(QWebSocket* socket);
    ~WebSocketTransport() override;

    void sendMessage(const QJsonObject& message) Q_DECL_OVERRIDE;

private Q_SLOTS:
    void textMessageReceived(const QString& message);

private:
    QWebSocket* m_socket;
};

} // namespace GuiUtils
} // namespace Gui
} // namespace Tucuxi

#endif // WEBSOCKETTRANSPORT_H
