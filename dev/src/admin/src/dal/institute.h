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


#ifndef INSTITUTE_H
#define INSTITUTE_H

#include <QImage>

#include "core/dal/entity.h"
#include "email.h"
#include "location.h"
#include "phone.h"

namespace Tucuxi {
namespace Gui {
namespace Admin {

class Institute : public Tucuxi::Gui::Core::Entity
{
    Q_OBJECT
    AUTO_PROPERTY(QString, name)
    AUTO_PROPERTY(QString, externalId)
    AUTO_PROPERTY(QImage, logo)
    AUTO_PROPERTY(Location*, location)
    AUTO_PROPERTY(int, location_id)

public:
    Q_INVOKABLE Institute(Tucuxi::Gui::Core::AbstractRepository* repository, QObject* parent = nullptr);
    Q_INVOKABLE Institute(Tucuxi::Gui::Core::AbstractRepository* repository, const int& id, QObject* parent = nullptr);

    [[nodiscard]] QList<SharedPhone> phones() const;
    void setPhones(const QList<SharedPhone>& phones);

    [[nodiscard]] QList<Email*> emails() const;
    void setEmails(const QList<Email*>& emails);

    [[nodiscard]] SharedPhone phone(const PhoneType& type) const;
    [[nodiscard]] Email* email(const EmailType& type) const;

    Q_INVOKABLE bool isValid() Q_DECL_OVERRIDE
    {
        return true;
    }

private:
    QList<SharedPhone> _phones;
    QList<Email*> _emails;
};

} // namespace Admin
} // namespace Gui
} // namespace Tucuxi

Q_DECLARE_METATYPE(Tucuxi::Gui::Admin::Institute*)
Q_DECLARE_METATYPE(QList<Tucuxi::Gui::Admin::Institute*>)

namespace Tucuxi {
namespace Gui {
namespace Admin {

class InstituteSet : public QList<Tucuxi::Gui::Admin::Institute*>
{
public:
    InstituteSet(Tucuxi::Gui::Core::AbstractRepository* repository, QObject* parent = nullptr) {}
    InstituteSet(Tucuxi::Gui::Core::AbstractRepository* repository, QObject* parent, const InstituteSet*& other);
};

} // namespace Admin
} // namespace Gui
} // namespace Tucuxi

Q_DECLARE_METATYPE(Tucuxi::Gui::Admin::InstituteSet*)

using SharedInstitute = Tucuxi::Gui::Admin::Institute*;
using SharedInstituteSet = Tucuxi::Gui::Admin::InstituteSet*;

#endif // INSTITUTE_H
