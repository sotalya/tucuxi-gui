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


#include "predictive.h"

namespace Tucuxi {
namespace Gui {
namespace Core {


AUTO_PROPERTY_IMPL(GoFMeasure, QString, sampleID, SampleID);
AUTO_PROPERTY_IMPL(GoFMeasure, double, time, Time)
AUTO_PROPERTY_IMPL(GoFMeasure, double, value, Value)
AUTO_PROPERTY_IMPL(GoFMeasure, double, sampleValue, sampleValue)
AUTO_PROPERTY_IMPL(GoFMeasure, double, absError, AbsError)
AUTO_PROPERTY_IMPL(GoFMeasure, double, percentAbsoluteError, PercentAbsoluteError)

GoFMeasure::GoFMeasure(AbstractRepository* repository, QObject* parent) : Entity(repository, parent),
      _time(0), _value(0), _sampleValue(0.0), _absError(0), _percentAbsoluteError(0)
{

}

QML_POINTERLIST_CLASS_IMPL(GoFMeasures, GoFMeasure)


AMOUNT_PROPERTY_IMPL(GoodnessOfFit,double, MAE, MAE)
AMOUNT_PROPERTY_IMPL(GoodnessOfFit,double, MAPE, MAPE)
AMOUNT_PROPERTY_IMPL(GoodnessOfFit,double, MSE, MSE)
AMOUNT_PROPERTY_IMPL(GoodnessOfFit,double, r2, R2)
AMOUNT_PROPERTY_IMPL(GoodnessOfFit,double, RMSE, RMSE)
AMOUNT_PROPERTY_IMPL(GoodnessOfFit,double, RMSLE, RMSLE)
AMOUNT_PROPERTY_IMPL(GoodnessOfFit,double, RRMSE, RRMSE)
AUTO_PROPERTY_IMPL(GoodnessOfFit, GoFMeasures*, measures, Measures)
AUTO_PROPERTY_IMPL(GoodnessOfFit, QString, unit, Unit)


GoodnessOfFit::GoodnessOfFit(AbstractRepository* repository, QObject* parent) : Entity(repository, parent),
      _measures(CoreFactory::createEntity<GoFMeasures>(repository, this))
{
    _MAE = 0.0;
    _MAPE = 0.0;
    _MSE = 0.0;
    _r2 = 0.0;
    _RMSE = 0.0;
    _RMSLE = 0.0;
    _RRMSE = 0.0;
}

Q_AUTO_PROPERTY_IMPL(Predictive, PredictionData*, predictionData, PredictionData)
Q_AUTO_PROPERTY_IMPL(Predictive, PercentileDataList*, percentilePairs, PercentileDataList)

Q_AUTO_PROPERTY_IMPL(Predictive, FancyPointMeasures*, pointsAtMeasures, PointsAtMeasures)
Q_AUTO_PROPERTY_IMPL(Predictive, GoodnessOfFit*, goodnessOfFit, GoodnessOfFit)

Predictive::Predictive(AbstractRepository* repository, QObject* parent)
    : Entity(repository, parent), _predictionData(CoreFactory::createEntity<PredictionData>(repository, this)),
      _percentilePairs(CoreFactory::createEntity<PercentileDataList>(repository, this)),
      _pointsAtMeasures(CoreFactory::createEntity<FancyPointMeasures>(repository, this)),
      _goodnessOfFit(CoreFactory::createEntity<GoodnessOfFit>(repository, this))
{
}

} // namespace Core
} // namespace Gui
} // namespace Tucuxi
