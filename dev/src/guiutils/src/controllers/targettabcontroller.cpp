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


#include <cmath>

#include "targettabcontroller.h"

#include "admin/src/dal/interpretation.h"
#include "core/corefactory.h"
#include "core/dal/drug/drug.h"
#include "core/dal/drug/target.h"
#include "core/dal/drugresponseanalysis.h"
#include "core/dal/drugtreatment.h"
#include "core/utils/units.h"
#include "interpretationcontroller.h"

using namespace Tucuxi::Gui::GuiUtils;

STD_PROPERTY_IMPL(TargetTabController, Tucuxi::Gui::Core::TargetList*, targets, Targets)

TargetTabController::TargetTabController(QObject* parent) : AbstractViewController(parent)
{
    _targets = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::TargetList>(ABSTRACTREPO, this);
}

void TargetTabController::setTargetType(int index, int value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getType()->getValue() == value)
        return;

    _targets->at(index)->getType()->setValue(value);
}

void TargetTabController::setUnit(int index, QString unitString)
{
    if (!isIndexValid(index)) {
        return;
    }
    if (_targets->at(index)->getCbest()->getUnitstring() == unitString) {
        return;
    }
    _targets->at(index)->getCmin()->setUnitstring(unitString);
    _targets->at(index)->getCbest()->setUnitstring(unitString);
    _targets->at(index)->getCmax()->setUnitstring(unitString);
}

void TargetTabController::setCminDbValue(int index, double value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getCmin()->getDbvalue() == value)
        return;

    double min = NAN, best = NAN, max = NAN, dMinBest = NAN, dMaxBest = NAN;
    prepareCupdate(index, min, best, max, dMinBest, dMaxBest);
    min = value;
    adaptMin(min, best, max, dMinBest, dMaxBest);
    updateCvalues(index, min, best, max);
}

void TargetTabController::setCmaxDbValue(int index, double value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getCmax()->getDbvalue() == value)
        return;

    double min = NAN, best = NAN, max = NAN, dMinBest = NAN, dMaxBest = NAN;
    prepareCupdate(index, min, best, max, dMinBest, dMaxBest);
    max = value;
    adaptMax(min, best, max, dMinBest, dMaxBest);
    updateCvalues(index, min, best, max);
}

void TargetTabController::setCbestDbValue(int index, double value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getCbest()->getDbvalue() == value)
        return;

    double min = NAN, best = NAN, max = NAN, dMinBest = NAN, dMaxBest = NAN;
    prepareCupdate(index, min, best, max, dMinBest, dMaxBest);
    best = value;
    adaptBest(min, best, max, dMinBest, dMaxBest);
    updateCvalues(index, min, best, max);
}

void TargetTabController::setTminDbValue(int index, double value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getTmin()->getDbvalue() == value)
        return;

    double min = NAN, best = NAN, max = NAN, dMinBest = NAN, dMaxBest = NAN;
    prepareTupdate(index, min, best, max, dMinBest, dMaxBest);
    min = value;
    adaptMin(min, best, max, dMinBest, dMaxBest);
    updateTvalues(index, min, best, max);
}

void TargetTabController::setTmaxDbValue(int index, double value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getTmax()->getDbvalue() == value)
        return;

    double min = NAN, best = NAN, max = NAN, dMinBest = NAN, dMaxBest = NAN;
    prepareTupdate(index, min, best, max, dMinBest, dMaxBest);
    max = value;
    adaptMax(min, best, max, dMinBest, dMaxBest);
    updateTvalues(index, min, best, max);
}

void TargetTabController::setTbestDbValue(int index, double value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getTbest()->getDbvalue() == value)
        return;

    double min = NAN, best = NAN, max = NAN, dMinBest = NAN, dMaxBest = NAN;
    prepareTupdate(index, min, best, max, dMinBest, dMaxBest);
    best = value;
    adaptBest(min, best, max, dMinBest, dMaxBest);
    updateTvalues(index, min, best, max);
}

void TargetTabController::setMicDbValue(int index, double value)
{
    if (!isIndexValid(index))
        return;
    if (_targets->at(index)->getMic()->getDbvalue() == value)
        return;

    _targets->at(index)->getMic()->setDbvalue(value);
}

void TargetTabController::addTarget()
{
    Tucuxi::Gui::Core::TargetList* tlist =
            masterController->getInterpretation()->getDrugResponseAnalysis()->getTreatment()->getTargets();
    auto* target = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Target>(ABSTRACTREPO, tlist);
    Tucuxi::Gui::Core::Unit defaultUnit = Tucuxi::Gui::Core::Unit(masterController->getDefaultUnit());
    target->getCbest()->setUnit(defaultUnit);
    target->getCmax()->setUnit(defaultUnit);
    target->getCmin()->setUnit(defaultUnit);
    target->getMic()->setUnit(defaultUnit);
    tlist->append(target);
}

void TargetTabController::removeTarget(int index)
{
    if (index >= _targets->size())
        return;
    _targets->remove(index);
    masterController->targetUpdated();
}

void TargetTabController::forceRefresh()
{
    masterController->targetUpdated();
}

bool TargetTabController::isIndexValid(int index)
{
    return (index >= 0) && (index < _targets->size());
}

void TargetTabController::adaptMin(double& min, double& best, double& max, const double dMinBest, const double dMaxBest)
{
    if (min > best)
        best = min + dMinBest;
    if (best > max)
        max = best + dMaxBest;
}

void TargetTabController::adaptBest(
        double& min, double& best, double& max, const double dMinBest, const double dMaxBest)
{
    if (best > max)
        max = best + dMaxBest;
    if (best < min)
        min = best - dMinBest;
}

void TargetTabController::adaptMax(double& min, double& best, double& max, const double dMinBest, const double dMaxBest)
{
    if (max < best)
        best = max - dMaxBest;
    if (best < min)
        min = best - dMinBest;
}

void TargetTabController::prepareCupdate(
        int index, double& min, double& best, double& max, double& dMinBest, double& dMaxBest)
{
    min = _targets->at(index)->getCmin()->getDbvalue();
    best = _targets->at(index)->getCbest()->getDbvalue();
    max = _targets->at(index)->getCmax()->getDbvalue();
    dMinBest = best - min;
    dMaxBest = max - best;
}

void TargetTabController::updateCvalues(int index, double& min, double& best, double& max)
{
    _targets->at(index)->getCmin()->setDbvalue(min);
    _targets->at(index)->getCbest()->setDbvalue(best);
    _targets->at(index)->getCmax()->setDbvalue(max);
}

void TargetTabController::prepareTupdate(
        int index, double& min, double& best, double& max, double& dMinBest, double& dMaxBest)
{
    min = _targets->at(index)->getTmin()->getDbvalue();
    best = _targets->at(index)->getTbest()->getDbvalue();
    max = _targets->at(index)->getTmax()->getDbvalue();
    dMinBest = best - min;
    dMaxBest = max - best;
}

void TargetTabController::updateTvalues(int index, double& min, double& best, double& max)
{
    _targets->at(index)->getTmin()->setDbvalue(min);
    _targets->at(index)->getTbest()->setDbvalue(best);
    _targets->at(index)->getTmax()->setDbvalue(max);
}

QStringList TargetTabController::getTargetTypes()
{
    QStringList list = {
            tr("Residual"),                   //  0
            tr("Peak"),                       //  1
            tr("Mean"),                       //  2
            tr("AUC"),                        //  3
            tr("AUC 24h"),                    //  4
            tr("Cumulative AUC"),             //  5
            tr("AUC divided by MIC"),         //  6
            tr("AUC 24h divided by MIC"),     //  7
            tr("AUC over MIC"),               //  8
            tr("AUC 24h over MIC"),           //  9
            tr("Peak divided by MIC"),        // 10
            tr("Time over Mic"),              // 11
            tr("Residual divided by MIC"),    // 12
            tr("Fraction of time over MIC")}; // 13
    return list;
}

QString TargetTabController::calculateUnit(int type, QString baseUnit)
{
    QString result;
    switch (type) {
    case 0:
    case 1:
    case 2: {
        result = "ug/l";
    } break;
    case 3:
    case 4:
    case 5:
    case 8:
    case 9: {
        result = "ug*h/l";
    } break;
    case 10:
    case 12:
    case 13: {
        result = "";
    } break;
    case 6:
    case 7:
    case 11: {
        result = "h";
    } break;
    }

    return result;
}
