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


#ifndef ADME_H
#define ADME_H

#include <QMetaEnum>

#include "tucucore/drugmodel/formulationandroute.h"

#include "core/dal/entity.h"
#include "core/dal/drug/translatablestring.h"

namespace Tucuxi {
namespace Gui {
namespace Core {

class DMAdmin : public Entity
{
    Q_OBJECT
    ENTITY_UTILS(DMAdmin)

    Q_PROPERTY(bool hasInfusion READ hasInfusion NOTIFY hasInfusionChanged)

    Q_PROPERTY(QString description READ getDescription WRITE setDescription NOTIFY descriptionChanged)
public:

    Q_INVOKABLE DMAdmin(AbstractRepository* repository, QObject* parent = nullptr)
        : Entity(repository, parent), _formulationAndRoute(Tucuxi::Core::AbsorptionModel::Undefined)
    {
    }

    Q_INVOKABLE DMAdmin(AbstractRepository* repository, QObject* parent, DMAdmin* admin)
        : Entity(repository, parent),
          _formulationAndRoute(Tucuxi::Core::AbsorptionModel::Undefined)
    {
        setFormulationAndRoute(admin->_formulationAndRoute);
    }

    [[nodiscard]] bool hasInfusion() const
    {
        return _formulationAndRoute.hasInfusion();
    }

    void setDescription(QString description)
    {
        _description = description;
        emit descriptionChanged(description);
    }
    [[nodiscard]] QString getDescription() const
    {
        return _description;
    }

    Q_SIGNAL void descriptionChanged(QString description);
    Q_SIGNAL void hasInfusionChanged(bool value);

    bool isValid() override
    {
        return _formulationAndRoute.getAdministrationRoute() != Tucuxi::Core::AdministrationRoute::Undefined;
    }

    [[nodiscard]] Tucuxi::Core::DMFormulationAndRoute getFormulationAndRoute() const
    {
        return _formulationAndRoute;
    }
    void setFormulationAndRoute(Tucuxi::Core::DMFormulationAndRoute formulationAndRoute);

    [[nodiscard]] Q_INVOKABLE QString getAdministrationName() const
    {
        return QString::fromStdString(_formulationAndRoute.getAdministrationName());
    }
    [[nodiscard]] Q_INVOKABLE QString getFormulationString() const
    {
        static std::map<Tucuxi::Core::Formulation, std::string> map = {
                {Tucuxi::Core::Formulation::Undefined, "undefined"},
                {Tucuxi::Core::Formulation::ParenteralSolution, "parenteral solution"},
                {Tucuxi::Core::Formulation::OralSolution, "oral solution"},
                {Tucuxi::Core::Formulation::Test, "test"}};
        return QString::fromStdString(map.at(_formulationAndRoute.getFormulation()));
    }

    [[nodiscard]] Q_INVOKABLE QString getAdministrationRoute() const
    {
        static std::map<Tucuxi::Core::AdministrationRoute, std::string> m = {
                {Tucuxi::Core::AdministrationRoute::Undefined, "undefined"},
                {Tucuxi::Core::AdministrationRoute::Intramuscular, "intramuscular"},
                {Tucuxi::Core::AdministrationRoute::IntravenousBolus, "intravenous bolus"},
                {Tucuxi::Core::AdministrationRoute::IntravenousDrip, "intravenous drip"},
                {Tucuxi::Core::AdministrationRoute::Nasal, "nasal"},
                {Tucuxi::Core::AdministrationRoute::Oral, "oral"},
                {Tucuxi::Core::AdministrationRoute::Rectal, "rectal"},
                {Tucuxi::Core::AdministrationRoute::Subcutaneous, "subcutaneous"},
                {Tucuxi::Core::AdministrationRoute::Sublingual, "sublingual"},
                {Tucuxi::Core::AdministrationRoute::Transdermal, "transdermal"},
                {Tucuxi::Core::AdministrationRoute::Vaginal, "vaginal"}};
        return QString::fromStdString(m.at(_formulationAndRoute.getAdministrationRoute()));
    }

    [[nodiscard]] Q_INVOKABLE QString getAbsorptionModelString()  const
    {
        static std::map<Tucuxi::Core::AbsorptionModel, std::string> m = {
            {Tucuxi::Core::AbsorptionModel::Extravascular, "Extravascular"},
            {Tucuxi::Core::AbsorptionModel::ExtravascularLag, "Extravascular with lag time"},
            {Tucuxi::Core::AbsorptionModel::Infusion, "Infusion"},
            {Tucuxi::Core::AbsorptionModel::Intravascular, "Bolus"},
            {Tucuxi::Core::AbsorptionModel::Undefined, "Undefined"},
                };
        return QString::fromStdString(m.at(_formulationAndRoute.getAbsorptionModel()));
    }

private:
    QString _description;

    Tucuxi::Core::DMFormulationAndRoute _formulationAndRoute;
};

QML_POINTERLIST_CLASS_DECL(DMAdminList, DMAdmin)


class Admin : public Entity
{
    Q_OBJECT
    ENTITY_UTILS(Admin)

    Q_PROPERTY(QString description READ getDescription WRITE setDescription NOTIFY descriptionChanged)
    Q_PROPERTY(double hasInfusion READ hasInfusion NOTIFY hasInfusionChanged)

public:
    Q_INVOKABLE Admin(AbstractRepository* repository, QObject* parent = nullptr)
        : Entity(repository, parent),
          _formulationAndRoute()
    {
    }

    Q_INVOKABLE Admin(AbstractRepository* repository, QObject* parent, Admin* admin)
        : Entity(repository, parent),
          _formulationAndRoute()
    {
        setFormulationAndRoute(admin->_formulationAndRoute);
    }

    void setDescription(QString description)
    {
        _description = description;
        emit descriptionChanged(description);
    }

    [[nodiscard]] QString getDescription() const
    {
        return _description;
    }

    Q_SIGNAL void descriptionChanged(QString description);

    bool isValid() override
    {
        return _formulationAndRoute.getAdministrationRoute() != Tucuxi::Core::AdministrationRoute::Undefined;
    }

    [[nodiscard]] Tucuxi::Core::FormulationAndRoute getFormulationAndRoute() const
    {
        return _formulationAndRoute;
    }
    void setFormulationAndRoute(Tucuxi::Core::FormulationAndRoute formulationAndRoute);

    [[nodiscard]] Q_INVOKABLE QString getAdministrationName() const
    {
        return QString::fromStdString(_formulationAndRoute.getAdministrationName());
    }

    [[nodiscard]] Q_INVOKABLE QString getFormulationString() const
    {
        static std::map<Tucuxi::Core::Formulation, std::string> map = {
                {Tucuxi::Core::Formulation::Undefined, "undefined"},
                {Tucuxi::Core::Formulation::ParenteralSolution, "parenteral solution"},
                {Tucuxi::Core::Formulation::OralSolution, "oral solution"},
                {Tucuxi::Core::Formulation::Test, "test"}};
        return QString::fromStdString(map.at(_formulationAndRoute.getFormulation()));
    }

    [[nodiscard]] bool hasInfusion() const
    {
        return _formulationAndRoute.getAdministrationRoute() == Tucuxi::Core::AdministrationRoute::IntravenousDrip;
    }

    Q_SIGNAL void hasInfusionChanged(bool infusion);

    [[nodiscard]] Q_INVOKABLE QString getAdministrationRouteString() const
    {
        static std::map<Tucuxi::Core::AdministrationRoute, std::string> m = {
                {Tucuxi::Core::AdministrationRoute::Undefined, "undefined"},
                {Tucuxi::Core::AdministrationRoute::Intramuscular, "intramuscular"},
                {Tucuxi::Core::AdministrationRoute::IntravenousBolus, "intravenous bolus"},
                {Tucuxi::Core::AdministrationRoute::IntravenousDrip, "intravenous drip"},
                {Tucuxi::Core::AdministrationRoute::Nasal, "nasal"},
                {Tucuxi::Core::AdministrationRoute::Oral, "oral"},
                {Tucuxi::Core::AdministrationRoute::Rectal, "rectal"},
                {Tucuxi::Core::AdministrationRoute::Subcutaneous, "subcutaneous"},
                {Tucuxi::Core::AdministrationRoute::Sublingual, "sublingual"},
                {Tucuxi::Core::AdministrationRoute::Transdermal, "transdermal"},
                {Tucuxi::Core::AdministrationRoute::Vaginal, "vaginal"}};
        return QString::fromStdString(m.at(_formulationAndRoute.getAdministrationRoute()));
    }

private:
    QString _description;

    Tucuxi::Core::FormulationAndRoute _formulationAndRoute;
};

QML_POINTERLIST_CLASS_DECL(AdminList, Admin)

} // namespace Core
} // namespace Gui
} // namespace Tucuxi

Q_DECLARE_METATYPE(Tucuxi::Gui::Core::Admin*)
Q_DECLARE_METATYPE(QList<Tucuxi::Gui::Core::Admin*>)

Q_DECLARE_METATYPE(Tucuxi::Gui::Core::DMAdmin*)
Q_DECLARE_METATYPE(QList<Tucuxi::Gui::Core::DMAdmin*>)

namespace Tucuxi {
namespace Gui {
namespace Core {


class ADME : public Entity
{
    Q_OBJECT

    ENTITY_UTILS(ADME)

public:
    AUTO_PROPERTY_DECL(DMAdmin*, defaultIntake, DefaultIntake)
    AUTO_PROPERTY_DECL(QString, distribution, Distribution)
    AUTO_PROPERTY_DECL(QString, elimination, Elimination)
    AUTO_PROPERTY_DECL(DMAdminList*, intakes, Intakes)

    AUTO_PROPERTY_DECL(TranslatableString*, comments, Comments)

protected:
    Q_INVOKABLE ADME(AbstractRepository* repository, QObject* parent = nullptr)
        : Entity(repository, parent), _defaultIntake(CoreFactory::createEntity<DMAdmin>(repository, this)),
          _intakes(nullptr), _comments(nullptr)
    {
    }

public:
    bool isValid() override;
};

} // namespace Core
} // namespace Gui
} // namespace Tucuxi

Q_DECLARE_METATYPE(Tucuxi::Gui::Core::ADME*)
Q_DECLARE_METATYPE(QList<Tucuxi::Gui::Core::ADME*>)
#endif // ADME_H
