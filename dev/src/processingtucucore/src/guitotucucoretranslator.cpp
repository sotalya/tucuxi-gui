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


#include <vector>
#include "guitotucucoretranslator.h"

#include "tucucommon/duration.h"
#include "tucucommon/timeofday.h"
#include "tucucommon/utils.h"

#include "tucucore/definitions.h"
#include "tucucore/dosage.h"
#include "tucucore/drugmodel/drugmodel.h"
#include "tucucore/drugmodel/formulationandroute.h"
#include "tucucore/drugmodelrepository.h"
#include "tucucore/drugtreatment/drugtreatment.h"

#include "core/core.h"
#include "core/dal/coremeasure.h"
#include "core/dal/covariate.h"
#include "core/dal/dosage.h"
#include "core/dal/drug/drug.h"
#include "core/dal/drug/target.h"
#include "core/dal/drugtreatment.h"
#include "core/dal/predictiondata.h"
#include "core/dal/predictionresult.h"
#include "core/dal/predictionspec.h"
#include "core/dal/predictive.h"
#include "core/interfaces/processingtraits.h"
#include "core/utils/logging.h"




DateTime GuiToTucucoreTranslator::buildDateTime(const QDateTime& qDate)
{
    //    if (!qDate.isValid()) {
    //        return DateTime();
    //    }
    //    return DateTime(std::chrono::milliseconds(qDate.toMSecsSinceEpoch()));

    DateTime d = DateTime(qDate.toString("yyyy-MM-dd-hh-mm-ss").toStdString(), "%Y-%m-%d-%H-%M-%S");

    //    std::cout << "DateTime in : " << qDate.toString().toStdString() << std::endl;
    //    std::cout << "DateTime in : " << qDate.toString("yyyy-MM-dd-hh-mm-ss").toStdString() << std::endl;
    //    std::cout << "DateTime out: " << d << std::endl;

    return d;
}


Tucuxi::Common::TucuUnit GuiToTucucoreTranslator::buildUnit(const QString& _strUnit)
{
    return Tucuxi::Common::TucuUnit(_strUnit.toStdString());
}

Tucuxi::Core::PredictionParameterType GuiToTucucoreTranslator::buildParameterType(
        const Tucuxi::Gui::Core::ParamTraits* traits)
{
    switch (traits->ptype()) {
    case Tucuxi::Gui::Core::ParameterType::POPULATION:
        return Tucuxi::Core::PredictionParameterType::Population;
    case Tucuxi::Gui::Core::ParameterType::APRIORI:
        return Tucuxi::Core::PredictionParameterType::Apriori;
    case Tucuxi::Gui::Core::ParameterType::APOSTERIORI:
        return Tucuxi::Core::PredictionParameterType::Aposteriori;
    default:
        return Tucuxi::Core::PredictionParameterType::Population;
    }
}

Tucuxi::Core::DosageTimeRange* GuiToTucucoreTranslator::buildTimeRange(const Tucuxi::Gui::Core::Dosage* guiDosage)
{
    Tucuxi::Core::FormulationAndRoute formulationAndRoute = guiDosage->getRoute()->getFormulationAndRoute();
    Tucuxi::Common::DateTime appliedDate = buildDateTime(guiDosage->getApplied());
    Tucuxi::Common::DateTime endDate = buildDateTime(guiDosage->getEndTime());

    if (guiDosage->getDosageType() == Tucuxi::Gui::Core::DosageType::Interval) {
        Tucuxi::Core::LastingDose lastingDose(
                guiDosage->getQuantity()->getDbvalue(),
                Tucuxi::Common::TucuUnit(guiDosage->getQuantity()->getUnitstring().toStdString()),
                formulationAndRoute,
                std::chrono::seconds(static_cast<int>(guiDosage->getDbtinf() * 60.0)),
                std::chrono::seconds(static_cast<int>(guiDosage->getDbinterval() * 3600.0)));

        if (appliedDate == endDate) {
            if (guiDosage->getDbinterval() > 0.0) {
                // Seems that the user wants a single dose, so add the interval
                endDate = appliedDate
                          + Duration(std::chrono::seconds(static_cast<int>(guiDosage->getDbinterval() * 3600.0)));
            }
            else {
                // Don't know how to manage a 0 time interval with no end time
                return nullptr;
            }
        }
        else if (appliedDate > endDate) {
            // Something wrong here
            return nullptr;
        }

        if (guiDosage->getIsAtSteadyState()) {
            Tucuxi::Core::DosageSteadyState steadyState(lastingDose, buildDateTime(guiDosage->getApplied()));
            return new Tucuxi::Core::DosageTimeRange(
                    appliedDate,  // startDate,
                    endDate,      // endDate,
                    steadyState); // dosage
        }
        else {
            Tucuxi::Core::DosageLoop loop(lastingDose);
            return new Tucuxi::Core::DosageTimeRange(
                    appliedDate, // startDate,
                    endDate,     // endDate,
                    loop);       // dosage
        }
    }
    else {
        std::vector<Tucuxi::Core::WeeklyDose> weeklyDoses;
        for (auto dose = guiDosage->getDoses().begin(); dose != guiDosage->getDoses().end(); ++dose) {
            for (auto day = 0; day < guiDosage->getDays().size(); ++day) {
                if (guiDosage->getDays().at(day) == true) {
                    Tucuxi::Core::FormulationAndRoute formulationAndRoute =
                            guiDosage->getRoute()->getFormulationAndRoute();

                    Tucuxi::Core::WeeklyDose weeklyDose(
                            dose.value()->getDbvalue(),
                            Tucuxi::Common::TucuUnit(dose.value()->getUnitstring().toStdString()),
                            formulationAndRoute,
                            std::chrono::seconds(static_cast<int>(guiDosage->getDbtinf() * 60.0)),
                            TimeOfDay(std::chrono::seconds(QTime(0, 0).secsTo(dose.key()))),
                            Tucuxi::Core::DayOfWeek(
                                    day == 6 ? 0 : day + 1) // Convert from Qt (0=Monday) to TucuCore (0=Sunday)
                    );

                    weeklyDoses.push_back(weeklyDose);
                }
            }
        }

        if (weeklyDoses.empty()) {
            // No dose
            return nullptr;
        }

        Tucuxi::Core::ParallelDosageSequence sequence(weeklyDoses[0], Duration());

        for (auto dose = weeklyDoses.begin() + 1; dose != weeklyDoses.end(); ++dose) {
            sequence.addDosage(*dose, Duration());
        }

        if (guiDosage->getIsAtSteadyState()) {
            Tucuxi::Core::DosageSteadyState steadyState(sequence, buildDateTime(guiDosage->getApplied()));
            return new Tucuxi::Core::DosageTimeRange(
                    appliedDate,  // startDate,
                    endDate,      // endDate,
                    steadyState); // dosage
        }
        else {
            Tucuxi::Core::DosageLoop loop(sequence);
            return new Tucuxi::Core::DosageTimeRange(
                    appliedDate, // startDate,
                    endDate,     // endDate,
                    loop);       // dosage
        }
    }
}

Tucuxi::Core::DrugTreatment* GuiToTucucoreTranslator::buildTreatment(
        const Tucuxi::Gui::Core::DrugTreatment* guiTreatment, QDateTime adjTime)
{

    auto* newTreatment = new Tucuxi::Core::DrugTreatment();
    QList<Tucuxi::Gui::Core::Dosage*> dosageList = guiTreatment->getDosages()->getList();
    QList<Tucuxi::Gui::Core::Dosage*>::iterator itDosages = dosageList.begin();
    while (itDosages != dosageList.end()) {
        Tucuxi::Gui::Core::Dosage* dosage = *itDosages++;

        Tucuxi::Core::DosageTimeRange* timeRange = buildTimeRange(dosage);
        if (timeRange != nullptr) {
            newTreatment->addDosageTimeRange(std::unique_ptr<Tucuxi::Core::DosageTimeRange>(timeRange));
        }
    }


    if (adjTime.isValid() && guiTreatment->getAdjustments()->size() > 0) {

        foreach (Tucuxi::Gui::Core::Dosage* dosage, guiTreatment->getAdjustments()->getList()) {
            if (dosage->getApplied() >= adjTime) {

                Tucuxi::Core::DosageTimeRange* timeRange = buildTimeRange(dosage);
                if (timeRange != nullptr) {
                    newTreatment->mergeDosageTimeRange(std::unique_ptr<Tucuxi::Core::DosageTimeRange>(timeRange));
                }
            }
        }
    }


    QList<Tucuxi::Gui::Core::PatientVariate*> covariateList = guiTreatment->getCovariates()->getList();
    QList<Tucuxi::Gui::Core::PatientVariate*>::iterator itCovariates = covariateList.begin();
    while (itCovariates != covariateList.end()) {
        Tucuxi::Gui::Core::PatientVariate* covariate = *itCovariates++;
        if (covariate->getCovariateId() == "birthdate") {
            QDateTime birthdate;
            birthdate = QDateTime::fromString(covariate->getValueAsString(), Qt::ISODate);
            // Do not use setSecsSinceEpoch as Qt5.7 does not support it
            //            birthdate.setMSecsSinceEpoch(covariate->getQuantity()->getDbvalue() * 1000);

            newTreatment->addCovariate(std::make_unique<Tucuxi::Core::PatientCovariate>(
                    covariate->getCovariateId().toStdString(),                    // _id,
                    Tucuxi::Common::Utils::varToString(buildDateTime(birthdate)), // _value,
                    Tucuxi::Core::DataType::Date,                                 // _dataType,
                    Tucuxi::Common::TucuUnit(),                                   // _unit,
                    buildDateTime(covariate->getDate())));                        // _date
        }
        else {
            newTreatment->addCovariate(std::make_unique<Tucuxi::Core::PatientCovariate>(
                    covariate->getCovariateId().toStdString(),              // _id,
                    std::to_string(covariate->getQuantity()->getDbvalue()), // _value,
                    Tucuxi::Core::DataType::Double,                         // _dataType,
                    buildUnit(covariate->getQuantity()->getUnitstring()),   // _unit,
                    buildDateTime(covariate->getDate())));                  // _date
        }
    }

    // TODO : Be careful her, we use the active substance ID
    std::string analyteId = guiTreatment->getActiveSubstanceId().toStdString();
    Tucuxi::Core::ActiveMoietyId activeMoietyId =
            Tucuxi::Core::ActiveMoietyId(guiTreatment->getActiveSubstanceId().toStdString());

    QList<Tucuxi::Gui::Core::CoreMeasure*> sampleList = guiTreatment->getMeasures()->getList();
    QList<Tucuxi::Gui::Core::CoreMeasure*>::iterator itSamples = sampleList.begin();
    while (itSamples != sampleList.end()) {
        Tucuxi::Gui::Core::CoreMeasure* sample = *itSamples++;

        // QString mess = QString("AnalyteId: %1").arg(sample->getAnalyteId());

#define LLOG(ERRTYPE, ERROR, MSG)                                                            \
    {                                                                                        \
        Tucuxi::logging::Logger::log<ERROR>(ERRTYPE, MSG, __FILE__, __LINE__, __FUNCTION__); \
    }

        // LLOG(QtWarningMsg, Tucuxi::Gui::Core::NOEZERROR, mess)

        newTreatment->addSample(std::make_unique<Tucuxi::Core::Sample>(
                buildDateTime(sample->getMoment()), // date,
                //Tucuxi::Core::AnalyteId(analyteId),                     // analyteId,
                Tucuxi::Core::AnalyteId(sample->getAnalyteId().toStdString()), // analyteId,
                sample->getConcentration()->getDbvalue(),                      // value,
                buildUnit(sample->getConcentration()->getUnitstring())         // unit
                ));
    }

    QList<Tucuxi::Gui::Core::Target*> targetList = guiTreatment->getTargets()->getList();
    QList<Tucuxi::Gui::Core::Target*>::iterator itTargets = targetList.begin();
    while (itTargets != targetList.end()) {
        Tucuxi::Gui::Core::Target* target = *itTargets++;
        Tucuxi::Core::TargetType targetType = Tucuxi::Core::TargetType::UnknownTarget;
        switch (target->getType()->getTargetType()) {
        case Tucuxi::Gui::Core::TargetMethod::TargetType::ResidualTarget:
            targetType = Tucuxi::Core::TargetType::Residual;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::PeakTarget:
            targetType = Tucuxi::Core::TargetType::Peak;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::MeanTarget:
            targetType = Tucuxi::Core::TargetType::Mean;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::AUCTarget:
            targetType = Tucuxi::Core::TargetType::Auc;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::AUC24Target:
            targetType = Tucuxi::Core::TargetType::Auc24;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::CumulativeAUCTarget:
            targetType = Tucuxi::Core::TargetType::CumulativeAuc;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::AUCOverMicTarget:
            targetType = Tucuxi::Core::TargetType::AucOverMic;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::AUC24OverMicTarget:
            targetType = Tucuxi::Core::TargetType::Auc24OverMic;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::TimeOverMicTarget:
            targetType = Tucuxi::Core::TargetType::TimeOverMic;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::AUCDividedByMicTarget:
            targetType = Tucuxi::Core::TargetType::AucDividedByMic;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::AUC24DividedByMicTarget:
            targetType = Tucuxi::Core::TargetType::Auc24DividedByMic;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::PeakDividedByMicTarget:
            targetType = Tucuxi::Core::TargetType::PeakDividedByMic;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::UnknownTarget:
            targetType = Tucuxi::Core::TargetType::UnknownTarget;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::ResidualDividedByMicTarget:
            targetType = Tucuxi::Core::TargetType::ResidualDividedByMic;
            break;
        case Tucuxi::Gui::Core::TargetMethod::TargetType::FractionTimeOverMicTarget:
            targetType = Tucuxi::Core::TargetType::FractionTimeOverMic;
            break;
        }
        if (target->getTbest()->getUnitstring() == "h") {
            newTreatment->addTarget(std::make_unique<Tucuxi::Core::Target>(
                    activeMoietyId,
                    targetType,
                    target->getCmin()->getUnitstring().toStdString(),
                    target->getCmin()->getDbvalue(),
                    target->getCbest()->getDbvalue(),
                    target->getCmax()->getDbvalue(),
                    target->getMic()->getDbvalue(),
                    target->getMic()->getUnitstring().toStdString(),
                    // Here we consider the target times to be in hours
                    std::chrono::seconds(static_cast<int>(60 * 60 * target->getTmin()->getDbvalue())),
                    std::chrono::seconds(static_cast<int>(60 * 60 * target->getTbest()->getDbvalue())),
                    std::chrono::seconds(static_cast<int>(60 * 60 * target->getTmax()->getDbvalue()))));
        }
        else if ((target->getTbest()->getUnitstring() == "m") || (target->getTbest()->getUnitstring() == "min")) {
            newTreatment->addTarget(std::make_unique<Tucuxi::Core::Target>(
                    activeMoietyId,
                    targetType,
                    target->getCmin()->getUnitstring().toStdString(),
                    target->getCmin()->getDbvalue(),
                    target->getCbest()->getDbvalue(),
                    target->getCmax()->getDbvalue(),
                    target->getMic()->getDbvalue(),
                    target->getMic()->getUnitstring().toStdString(),
                    // Here we consider the target times to be in minutes
                    std::chrono::seconds(static_cast<int>(60 * target->getTmin()->getDbvalue())),
                    std::chrono::seconds(static_cast<int>(60 * target->getTbest()->getDbvalue())),
                    std::chrono::seconds(static_cast<int>(60 * target->getTmax()->getDbvalue()))));
        }
        else if (target->getTbest()->getUnitstring() == "s") {
            newTreatment->addTarget(std::make_unique<Tucuxi::Core::Target>(
                    activeMoietyId,
                    targetType,
                    target->getCmin()->getUnitstring().toStdString(),
                    target->getCmin()->getDbvalue(),
                    target->getCbest()->getDbvalue(),
                    target->getCmax()->getDbvalue(),
                    target->getMic()->getDbvalue(),
                    target->getMic()->getUnitstring().toStdString(),
                    // Here we consider the target times to be in seconds
                    std::chrono::seconds(static_cast<int>(target->getTmin()->getDbvalue())),
                    std::chrono::seconds(static_cast<int>(target->getTbest()->getDbvalue())),
                    std::chrono::seconds(static_cast<int>(target->getTmax()->getDbvalue()))));
        }
        else {
            // Something went wrong
        }
    }

    return newTreatment;
}

#include "drugs2manager.h"

Tucuxi::Core::DrugModel* GuiToTucucoreTranslator::buildDrugModel(const Tucuxi::Gui::Core::DrugModel* guiDrugModel)
{
    Tucuxi::Core::DrugModel* pDrugModel = nullptr;

    pDrugModel = Tucuxi::Gui::Processing::Drugs2Manager::getInstance()->getTucucoreById(
            guiDrugModel->getDrugModelId().toStdString());
    if (pDrugModel == nullptr) {
        std::cout << "Can not import the drugs2 drug model" << std::endl;
    }

    return pDrugModel;
}
