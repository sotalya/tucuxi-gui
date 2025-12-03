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


#ifndef PROCESSINGTRAITS
#define PROCESSINGTRAITS


#include <QDateTime>
#include <QMap>
#include <QVariant>

#include "core/dal/drug/parameters.h"

namespace Tucuxi {
namespace Gui {
namespace Core {


class ParamTraits
{
public:
    ParamTraits() = default;
    ParamTraits(const QDateTime& adjDate) : _adjDate(adjDate) {}
    virtual ~ParamTraits() = default;
    [[nodiscard]] virtual ParameterType ptype() const = 0;
    virtual bool getAdjustmentDate(QDateTime& adjDate)
    {
        adjDate = _adjDate;
        return _adjDate.isValid();
    }
    ParameterSet* pset;

private:
    QDateTime _adjDate;
};

class PopulationTraits : public ParamTraits
{
public:
    [[nodiscard]] ParameterType ptype() const override
    {
        return POPULATION;
    }
};

class AprioriTraits : public ParamTraits
{
public:
    AprioriTraits() = default;
    AprioriTraits(const QDateTime& adjDate) : ParamTraits(adjDate) {}
    [[nodiscard]] ParameterType ptype() const override
    {
        return APRIORI;
    }
};

class AposterioriTraits : public ParamTraits
{
public:
    AposterioriTraits() = default;
    AposterioriTraits(const QDateTime& adjDate) : ParamTraits(adjDate) {}
    [[nodiscard]] ParameterType ptype() const override
    {
        return APOSTERIORI;
    }
};

class CalcTraits
{
public:
    CalcTraits() : traits(nullptr) {}
    CalcTraits(ParamTraits* ptraits, const QDateTime& _start, const QDateTime& _end, const int _nbPoints)
        : traits(ptraits), nbPoints(_nbPoints), start(_start), end(_end)
    {
    }

    virtual bool check()
    {
        if (traits == nullptr)
            return false;
        return true;
    }

    ParamTraits* traits;
    int nbPoints;
    QDateTime start;
    QDateTime end;
    QMap<QString, QVariant> options;
};

class PercentilesTraits : public CalcTraits
{
public:
    PercentilesTraits() = default;

    PercentilesTraits(
            const int _nbPoints,
            const std::vector<double> _percs,
            const QDateTime _start,
            const QDateTime _end,
            ParamTraits* ptraits)
        : CalcTraits(ptraits, _start, _end, _nbPoints), percs(_percs)
    {
    }
    const std::vector<double> percs;
    bool clearCache{true};
    int cacheId{-1};
};

class PointsTraits : public CalcTraits
{
public:
    PointsTraits() = default;

    PointsTraits(
            const QDateTime& _start,
            const QDateTime& _end,
            const int _nbPoints,
            ParamTraits* ptraits,
            const std::vector<double> _initialResiduals = std::vector<double>(0))
        : CalcTraits(ptraits, _start, _end, _nbPoints), initialResiduals(_initialResiduals)
    {
    }

    const std::vector<double> initialResiduals;
};

class PointTraits : public CalcTraits
{
public:
    PointTraits() = default;

    PointTraits(
            const QDateTime& _start,
            const QDateTime& _end,
            const QDateTime& _time,
            ParamTraits* ptraits,
            const std::vector<double> _initialResiduals = std::vector<double>(0))
        : CalcTraits(ptraits, _start, _end, 1), time(_time), initialResiduals(_initialResiduals)
    {
    }

    QDateTime time;
    const std::vector<double> initialResiduals;
};

class PeakTraits : public CalcTraits
{
public:
    PeakTraits() = default;

    PeakTraits(
            const QDateTime& _start,
            const QDateTime& _end,
            const QDateTime& _time,
            ParamTraits* ptraits,
            const std::vector<double> _initialResiduals = std::vector<double>(0))
        : CalcTraits(ptraits, _start, _end, 1), time(_time), initialResiduals(_initialResiduals)
    {
    }
    QDateTime time;
    const std::vector<double> initialResiduals;
};

class ReverseTraits : public CalcTraits
{
public:
    ReverseTraits() : adjWithLoadingDose(false), adjWithRestPeriod(false) {}

    ReverseTraits(
            bool _adjWithLoadingDose,
            bool _adjWithRestPeriod,
            const QDateTime& _start,
            const QDateTime& _end,
            const QDateTime& _time,
            const QDateTime& _endOfTreatment,
            const int _nbPoints,
            ParamTraits* ptraits,
            const std::vector<double> _initialResiduals = std::vector<double>(0))
        : CalcTraits(ptraits, _start, _end, _nbPoints), time(_time), adjWithLoadingDose(_adjWithLoadingDose),
          adjWithRestPeriod(_adjWithRestPeriod), initialResiduals(_initialResiduals), endOfTreatment(_endOfTreatment)
    {
    }

    const QDateTime time;
    const bool adjWithLoadingDose;
    const bool adjWithRestPeriod;
    const std::vector<double> initialResiduals;
    const QDateTime endOfTreatment;
};
} // namespace Core
} // namespace Gui
} // namespace Tucuxi

#endif // PROCESSINGTRAITS
