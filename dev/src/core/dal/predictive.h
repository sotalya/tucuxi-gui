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


#ifndef PREDICTIVE_H
#define PREDICTIVE_H

#include <QObject>

#include "core/dal/entity.h"
#include "core/utils/autoproperty.h"
#include "percentilepair.h"
#include "predictiondata.h"

namespace Tucuxi {
namespace Gui {
namespace Core {

class GoFMeasure : public Entity
{
    Q_OBJECT
    ENTITY_UTILS(GoFMeasure)
    AUTO_PROPERTY_DECL(QString, sampleID, SampleID);
    AUTO_PROPERTY_DECL(double, time, Time)
    AUTO_PROPERTY_DECL(double, value, Value)
    AUTO_PROPERTY_DECL(double, sampleValue, sampleValue)
    AUTO_PROPERTY_DECL(double, absError, AbsError)
    AUTO_PROPERTY_DECL(double, percentAbsoluteError, PercentAbsoluteError)

public:
    explicit GoFMeasure(AbstractRepository* repository, QObject* parent = nullptr);

};

QML_POINTERLIST_CLASS_DECL(GoFMeasures, GoFMeasure)

class GoodnessOfFit : public Entity
{
    Q_OBJECT
    ENTITY_UTILS(GoodnessOfFit)
    AMOUNT_PROPERTY_DECL(double, MAE, MAE)
    AMOUNT_PROPERTY_DECL(double, MAPE, MAPE)
    AMOUNT_PROPERTY_DECL(double, MSE, MSE)
    AMOUNT_PROPERTY_DECL(double, r2, R2)
    AMOUNT_PROPERTY_DECL(double, RMSE, RMSE)
    AMOUNT_PROPERTY_DECL(double, RMSLE, RMSLE)
    AMOUNT_PROPERTY_DECL(double, RRMSE, RRMSE)
    AUTO_PROPERTY_DECL(GoFMeasures*, measures, Measures)
    AUTO_PROPERTY_DECL(QString, unit, Unit)

public:
    explicit GoodnessOfFit(AbstractRepository* repository, QObject* parent = nullptr);
};

class Predictive : public Entity
{
    Q_OBJECT
    ENTITY_UTILS(Predictive)
    AUTO_PROPERTY_DECL(PredictionData*, predictionData, PredictionData)
    AUTO_PROPERTY_DECL(PercentileDataList*, percentilePairs, PercentileDataList)

    AUTO_PROPERTY_DECL(FancyPointMeasures*, pointsAtMeasures, PointsAtMeasures)

    AUTO_PROPERTY_DECL(GoodnessOfFit*, goodnessOfFit, GoodnessOfFit)
public:
    explicit Predictive(AbstractRepository* repository, QObject* parent = nullptr);

    Q_INVOKABLE bool isValid() Q_DECL_OVERRIDE
    {
        return true;
    }


signals:

public slots:
};

} // namespace Core
} // namespace Gui
} // namespace Tucuxi

Q_DECLARE_METATYPE(Tucuxi::Gui::Core::Predictive*)
Q_DECLARE_METATYPE(QList<Tucuxi::Gui::Core::Predictive*>)

Q_DECLARE_METATYPE(Tucuxi::Gui::Core::GoodnessOfFit*)
Q_DECLARE_METATYPE(Tucuxi::Gui::Core::GoFMeasure*)
Q_DECLARE_METATYPE(QList<Tucuxi::Gui::Core::GoFMeasure*>)
#endif // PREDICTIVE_H
