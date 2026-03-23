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


#include "flatinterpretationrequestbuilder.h"

#include "admin/src/adminfactory.h"
#include "flatrequestxmlnames.h"
#include "admin/src/dal/measure.h"
#include "admin/src/dal/patient.h"
#include "core/core.h"
#include "core/corefactory.h"
#include "core/dal/covariate.h"
#include "core/dal/drugtreatment.h"
#include "core/dal/uncastedvalue.h"
#include "guiutils/src/appglobals.h"

using namespace Tucuxi::Gui::Admin;
using namespace Tucuxi::Gui::Core;

namespace Tucuxi {
namespace Gui {
namespace FlatRequest {


FlatInterpretationRequestBuilder::FlatInterpretationRequestBuilder(const QDomDocument& content)
    : content(content), nameTranslator(FlatrequestNameTranslator::getInstance())
{
    reportNode = content.documentElement();
}


FlatInterpretationRequestBuilder::~FlatInterpretationRequestBuilder() = default;

bool FlatInterpretationRequestBuilder::compareDosageAppliedDate(
        const Tucuxi::Gui::Core::Dosage* a, const Tucuxi::Gui::Core::Dosage* b)
{
    return (a->getApplied() < b->getApplied());
}

bool FlatInterpretationRequestBuilder::compareMeasureMoment(
        const Tucuxi::Gui::Core::CoreMeasure* a, const Tucuxi::Gui::Core::CoreMeasure* b)
{
    return (a->getMoment() < b->getMoment());
}

Tucuxi::Gui::Core::Duration FlatInterpretationRequestBuilder::findDuration(const QDomElement& currentElement)
{
    QDomElement element = currentElement.nextSiblingElement(FlatRequestXmlNames::TagDetails);
    Tucuxi::Gui::Core::Duration duration;

    // Find the first "durée" element, a duration of 0 will be returned if no duration found
    while (!element.isNull()) {
        // The translation shouldn't be necessary with the current dbConnect
        if (nameTranslator->nameToInternalId(element.attribute(FlatRequestXmlNames::AttrData)) == "DURATION") {
            QString unit = element.attribute(FlatRequestXmlNames::AttrUnit);
            QString duree = element.attribute(FlatRequestXmlNames::AttrValue);

            // Currently only minutes should be used as unit for duration
            if (unit == "min") {
                duration = Tucuxi::Gui::Core::Duration(0, duree.toLongLong());
            }
            break;
        }
        else {
            element = element.nextSiblingElement(FlatRequestXmlNames::TagDetails);
        }
    }

    return duration;
}

void FlatInterpretationRequestBuilder::createUncastedIntervalValue(Tucuxi::Gui::Core::Dosage* dosage, int interval_sec)
{
    createUncastedDosageValue(dosage, "Interval", QString::number(interval_sec),
            "Interval was computed to 0 and therefore replaced by default value");
    createUncastedDosageValue(dosage, "From", dosage->getApplied().toString("dd/MM/yy hh:mm"),
            "Verify if the date is not overlapping another dosage");
    createUncastedDosageValue(dosage, "To", dosage->getEndTime().toString("dd/MM/yy hh:mm"),
            "Verify if the date is not overlapping another dosage");
}

void FlatInterpretationRequestBuilder::createUncastedDosageValue(
        Tucuxi::Gui::Core::Dosage* dosage, const QString& field, const QString& text, const QString& comment)
{
    auto* uncasted = CoreFactory::createEntity<UncastedValue>(ABSTRACTREPO, dosage->getUncastedValues());
    uncasted->setField(field);
    uncasted->setText(text);
    uncasted->setComment(comment);
    dosage->getUncastedValues()->append(uncasted);
}

void FlatInterpretationRequestBuilder::createCovariate(
        const QDomElement& element, const QString& covariateId, const QString& defaultUnit,
        Tucuxi::Gui::Core::PatientVariateList* covariates)
{
    auto* covariate =
            Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::PatientVariate>(ABSTRACTREPO, covariates);
    covariate->setCovariateId(covariateId);

    QString dateString = element.attribute(FlatRequestXmlNames::AttrTime);
    QDateTime date = QDateTime::fromString(dateString, Qt::ISODate);
    if (date.isValid()) {
        covariate->setDate(date);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The covariate date: %1 was not parsed into a valid QDateTime").arg(dateString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, covariate->getUncastedValues());
        uncasted->setField("date");
        uncasted->setText(dateString);
        uncasted->setComment(
                QObject::tr("The covariate date: %1 was not parsed into a valid QDateTime").arg(dateString));
        covariate->getUncastedValues()->append(uncasted);
    }

    QString valueString = element.attribute(FlatRequestXmlNames::AttrValue);
    valueString.replace(',', '.');
    QString unit = element.attribute(FlatRequestXmlNames::AttrUnit, defaultUnit);
    bool ok = false;
    double value = valueString.toDouble(&ok);
    if (ok) {
        covariate->getQuantity()->setValue(value);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The covariate value: %1 was not parsed into a valid double").arg(valueString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, covariate->getUncastedValues());
        uncasted->setField("value");
        uncasted->setText(valueString);
        uncasted->setComment(
                QObject::tr("The covariate value: %1 was not parsed into a valid double").arg(valueString));
        covariate->getUncastedValues()->append(uncasted);
    }
    covariate->getQuantity()->setUnit(Tucuxi::Gui::Core::Unit(unit));

    covariate->setType(QMetaType::Double);

    covariates->append(covariate);
}

void FlatInterpretationRequestBuilder::createMeasure(
        const QDomElement& element, const QString& activeSubstanceId,
        Tucuxi::Gui::Core::CoreMeasureList* measures)
{
    auto* measure = AdminFactory::createEntity<Measure>(ABSTRACTREPO, measures);

    measure->setAnalyteId(activeSubstanceId);

    QString dateString = element.attribute(FlatRequestXmlNames::AttrTime);
    QDateTime date = QDateTime::fromString(dateString, Qt::ISODate);
    if (date.isValid()) {
        measure->arrivalDate(date);
        measure->setMoment(date);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The date: %1 was not parsed into a valid QDateTime").arg(dateString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, measure->getUncastedValues());
        uncasted->setField("arrivalDate");
        uncasted->setText(dateString);
        measure->getUncastedValues()->append(uncasted);
        measure->setEnable(false);
    }

    auto* amt = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::IdentifiableAmount>(
            ABSTRACTREPO, measure);

    //Concentration value
    {
        bool ok = true;
        QString valueString = element.attribute(FlatRequestXmlNames::AttrValue);
        valueString.replace(',', '.');
        double value = valueString.toDouble(&ok);
        if (ok)
            amt->setValue(value);
        else {
            EXLOG(QtWarningMsg,
                  Tucuxi::Gui::Core::DATAERROR,
                  QObject::tr("The value: %1 was not parsed into a valid double").arg(valueString));
            auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                    ABSTRACTREPO, measure->getUncastedValues());
            uncasted->setField("concentration value");
            uncasted->setText(valueString);
            uncasted->setComment(
                    QObject::tr("The value: %1 was not parsed into a valid double").arg(valueString));
            measure->getUncastedValues()->append(uncasted);
            measure->setEnable(false);
        }
    }


    QString sUnit = element.attribute(FlatRequestXmlNames::AttrUnit, "mg/l");
    sUnit = sUnit.toLower();
    if (Common::UnitManager::isKnown(TucuUnit(sUnit.toStdString()))) {
        amt->setUnit(Tucuxi::Gui::Core::Unit(sUnit));
    }
    else if (sUnit == "none") {
        sUnit = "ug/l";
        amt->setUnit(Tucuxi::Gui::Core::Unit(sUnit));
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The unit: %1 is not tolerated by Tucuxi").arg(sUnit));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, measure->getUncastedValues());
        uncasted->setField("unit value");
        uncasted->setText(sUnit);
        uncasted->setComment(QObject::tr("The unit: %1 is not tolerated by Tucuxi").arg(sUnit));
        measure->getUncastedValues()->append(uncasted);
        measure->setEnable(false);
    }

    measure->setConcentration(amt);

    measures->append(measure);
}

void FlatInterpretationRequestBuilder::createFlowRateDosage(
        const QDomElement& element, Tucuxi::Gui::Core::DosageHistory* dosages)
{
    auto* dosage =
            Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Dosage>(ABSTRACTREPO, dosages);

    auto* admin = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Admin>(ABSTRACTREPO, dosage);

    Tucuxi::Core::FormulationAndRoute formulationAndRoute(
            Tucuxi::Core::Formulation::ParenteralSolution,
            Tucuxi::Core::AdministrationRoute::IntravenousDrip,
            "");

    admin->setFormulationAndRoute(formulationAndRoute);

    dosage->setRoute(admin);

    // Date validation
    QString dateString = element.attribute(FlatRequestXmlNames::AttrTime);
    QDateTime appl = QDateTime::fromString(dateString, Qt::ISODate);
    if (appl.isValid()) {
        dosage->setApplied(appl);
        dosage->setEndTime(appl.addSecs(3600));
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The flow rate dosage date: %1 was not parsed into a valid QDateTime").arg(dateString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, dosage->getUncastedValues());
        uncasted->setField("applied date");
        uncasted->setText(dateString);
        uncasted->setComment(
                QObject::tr("The flow rate dosage date: %1 was not parsed into a valid QDateTime").arg(dateString));
        dosage->getUncastedValues()->append(uncasted);
    }

    // Value validation
    QString valueString = element.attribute(FlatRequestXmlNames::AttrValue);
    valueString.replace(',', '.');
    bool ok = false;
    double value = valueString.toDouble(&ok);
    if (ok) {
        dosage->getQuantity()->setValue(value);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The flow rate value: %1 was not parsed into a valid double").arg(valueString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, dosage->getUncastedValues());
        uncasted->setField("flow rate value");
        uncasted->setText(valueString);
        uncasted->setComment(
                QObject::tr("The flow rate value: %1 was not parsed into a valid double").arg(valueString));
        dosage->getUncastedValues()->append(uncasted);
    }
    dosage->getQuantity()->setUnit(Tucuxi::Gui::Core::Unit("ml/h"));

    //Set 60 minutes infusion and interval
    dosage->setInterval(Tucuxi::Gui::Core::Duration(0, 60));
    dosage->setTinf(Tucuxi::Gui::Core::Duration(0, 60));

    dosage->setIsAtSteadyState(false);

    dosages->append(dosage);
}

void FlatInterpretationRequestBuilder::createDosage(
        const QDomElement& element, const QDomElement& firstElement,
        Tucuxi::Gui::Core::DosageHistory* dosages)
{
    auto* dosage =
            Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Dosage>(ABSTRACTREPO, dosages);

    auto* admin = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Admin>(ABSTRACTREPO, dosage);

    // Date validation
    QString dateString = element.attribute(FlatRequestXmlNames::AttrTime);
    QDateTime appl = QDateTime::fromString(dateString, Qt::ISODate);
    if (appl.isValid()) {
        // Get rid of milliseconds, else it generates issues during computation
        appl.setSecsSinceEpoch(appl.toSecsSinceEpoch());
        dosage->setApplied(appl);
        dosage->setEndTime(appl);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The dosage date: %1 was not parsed into a valid QDateTime").arg(dateString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, dosage->getUncastedValues());
        uncasted->setField("applied date");
        uncasted->setText(dateString);
        uncasted->setComment(
                QObject::tr("The dosage date: %1 was not parsed into a valid QDateTime").arg(dateString));
        dosage->getUncastedValues()->append(uncasted);
    }

    // Value validation
    QString valueString = element.attribute(FlatRequestXmlNames::AttrValue);
    valueString.replace(',', '.');
    QString unit = element.attribute(FlatRequestXmlNames::AttrUnit, "g");
    bool ok = false;
    double value = valueString.toDouble(&ok);
    if (ok) {
        dosage->getQuantity()->setValue(value);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The dosage value: %1 was not parsed into a valid double").arg(valueString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, dosage->getUncastedValues());
        uncasted->setField("dosage value");
        uncasted->setText(valueString);
        uncasted->setComment(
                QObject::tr("The dosage value: %1 was not parsed into a valid double").arg(valueString));
        dosage->getUncastedValues()->append(uncasted);
    }
    dosage->getQuantity()->setUnit(Tucuxi::Gui::Core::Unit(unit));

    // Find duration (Tinf corresponding to dosage)
    Tucuxi::Gui::Core::Duration tinf = findDuration(firstElement);
    if (tinf.isEmpty()) {
        // Oral with lag time
        Tucuxi::Core::FormulationAndRoute formulationAndRoute(
                Tucuxi::Core::Formulation::ParenteralSolution, Tucuxi::Core::AdministrationRoute::Oral, "");
        admin->setFormulationAndRoute(formulationAndRoute);
    }
    else {
        // Infusion
        Tucuxi::Core::FormulationAndRoute formulationAndRoute(
                Tucuxi::Core::Formulation::ParenteralSolution,
                Tucuxi::Core::AdministrationRoute::IntravenousDrip,
                "");
        admin->setFormulationAndRoute(formulationAndRoute);
        dosage->setTinf(tinf);
    }
    dosage->setRoute(admin);

    dosage->setIsAtSteadyState(false);

    dosages->append(dosage);
}

void FlatInterpretationRequestBuilder::splitOverlappingDosage(Tucuxi::Gui::Core::DosageHistory* dosages)
{
    // TODO : The overlap grouping logic advances by 2 when it finds an overlap, 
    // so if three consecutive dosages overlap, the third won't be grouped with the second.
    //  This may be intentional but is worth verifying.
    
    // Build a list of list of Dosages that overlap
    QList<QList<Tucuxi::Gui::Core::Dosage*>> overlapingDosages;

    // Sort the dosages by applied date
    dosages->sort(compareDosageAppliedDate);

    QList<Tucuxi::Gui::Core::Dosage*>::iterator it = dosages->getList().begin();
    QList<Tucuxi::Gui::Core::Dosage*>::iterator next;
    while (it != dosages->getList().end()) {
        QDateTime applied = (*it)->getApplied();
        QDateTime end = applied.addMSecs((*it)->getTinf().mSecs());

        // Check if next dosage exist and overlap
        next = it + 1;
        if ((next != dosages->getList().end()) && ((*next)->getApplied() < end)) {
            // The dosages overlap so we add both to the map and skip
            // the next as we just added it in the map
            QList<Tucuxi::Gui::Core::Dosage*> multipleDosages;
            multipleDosages.append(*it);
            multipleDosages.append(*next);
            overlapingDosages.append(multipleDosages);
            it += 2;
        }
        else {
            QList<Tucuxi::Gui::Core::Dosage*> singleDosage;
            singleDosage.append(*it);
            overlapingDosages.append(singleDosage);
            ++it;
        }
    }

    // Reset the dosage history list
    dosages->clear();

    // Iterate through the list and treat overlapping dosage (if any)
    for (auto& overlapingDosage : overlapingDosages) {
        // Cannot be empty and greater than 2
        Q_ASSERT(!overlapingDosage.isEmpty() && (overlapingDosage.size() <= 2));

        // Only single dosage
        if (overlapingDosage.size() == 1) {
            dosages->append(overlapingDosage.first());
        }
        else {
            // Multiple dosage overlapping
            // Get the start and end times of the both dosages
            QDateTime applied1 = overlapingDosage.first()->getApplied();
            QDateTime end1 = applied1.addMSecs(overlapingDosage.first()->getTinf().mSecs());
            QDateTime applied2 = overlapingDosage.last()->getApplied();
            QDateTime end2 = applied2.addMSecs(overlapingDosage.last()->getTinf().mSecs());

            // Add the two dosage value for the overlapping part
            double totalDosageValue = overlapingDosage.first()->getQuantity()->getDbvalue()
                                      + overlapingDosage.last()->getQuantity()->getDbvalue();

            // Applied date are the same
            if (applied1 == applied2) {
                // Dosage are fully overlapping
                if (end1 == end2) {
                    overlapingDosage.first()->getQuantity()->setValue(totalDosageValue);

                    // Warning message
                    QString msg = "This dose was automatically computed from 2 dosages given at "
                                  + overlapingDosage.first()->getApplied().toString("dd/MM/yy hh:mm");
                    createUncastedDosageValue(overlapingDosage.first(), "Dose", QString::number(totalDosageValue), msg);

                    dosages->append(overlapingDosage.first());
                    // End of dosage are not the same
                }
                else {
                    // Find the dosage that end the first
                    Tucuxi::Gui::Core::Dosage* firstDosage = nullptr;
                    Tucuxi::Gui::Core::Dosage* secondDosage = nullptr;
                    QDateTime firstDosageEnd;
                    QDateTime secondDosageEnd;


                    if (end1 < end2) {
                        firstDosage = overlapingDosage.first();
                        firstDosageEnd = end1;
                        secondDosage = overlapingDosage.last();
                        secondDosageEnd = end2;
                    }
                    else {
                        firstDosage = overlapingDosage.last();
                        firstDosageEnd = end2;
                        secondDosage = overlapingDosage.first();
                        secondDosageEnd = end1;
                    }

                    // The overlapping part amount should be added in the first dosage
                    firstDosage->getQuantity()->setValue(totalDosageValue);

                    // The second dosage applied date and infusion time should be corrected
                    secondDosage->setApplied(firstDosageEnd);
                    secondDosage->setTinf(Duration(0, 0, 0, firstDosageEnd.msecsTo(secondDosageEnd)));

                    // First dosage warning message
                    QString msg = "This dose was automatically computed from 2 dosages given at "
                                  + overlapingDosage.first()->getApplied().toString("dd/MM/yy hh:mm");
                    createUncastedDosageValue(firstDosage, "Dose", QString::number(totalDosageValue), msg);
                    //Second dosage warning message
                    msg = "This applied time was automatically adjusted";
                    createUncastedDosageValue(
                            secondDosage, "From", secondDosage->getApplied().toString("dd/MM/yy hh:mm"), msg);
                    msg = "This infusion time was automatically adjusted";
                    createUncastedDosageValue(secondDosage, "Infusion", secondDosage->getTinf().toString(), msg);

                    dosages->append(firstDosage);
                    dosages->append(secondDosage);
                }
                // Applied date are different
            }
            else {
                QDateTime minEnd = end1 < end2 ? end1 : end2;
                QDateTime maxEnd = end1 < end2 ? end2 : end1;

                // The first dosage infusion time finish when second dosage begin (overlapping part)
                overlapingDosage.first()->setTinf(Duration(0, 0, 0, applied1.msecsTo(applied2)));

                // Keep the quantity of last ending dosage in case a third dosage must be added
                double lastDosageValue = end1 > end2 ? overlapingDosage.first()->getQuantity()->getDbvalue()
                                                     : overlapingDosage.last()->getQuantity()->getDbvalue();

                // Correct the second dosage to be the fully overlapping part of both dosages
                overlapingDosage.last()->getQuantity()->setValue(totalDosageValue);
                overlapingDosage.last()->setTinf(Duration(0, 0, 0, applied2.msecsTo(minEnd)));

                // Warning messages
                // First dosage
                QString msg = "This infusion time was automatically adjusted";
                createUncastedDosageValue(
                        overlapingDosage.first(), "Infusion", overlapingDosage.first()->getTinf().toString(), msg);
                // Second dosage
                msg = "This dose was automatically computed from 2 dosages given at "
                      + overlapingDosage.last()->getApplied().toString("dd/MM/yy hh:mm");
                createUncastedDosageValue(overlapingDosage.last(), "Dose", QString::number(totalDosageValue), msg);
                msg = "This infusion time was automatically adjusted";
                createUncastedDosageValue(
                        overlapingDosage.last(), "Infusion", overlapingDosage.last()->getTinf().toString(), msg);

                dosages->append(overlapingDosage.first());
                dosages->append(overlapingDosage.last());

                // If end date are not the same a third dosage should be added
                if (end1 != end2) {
                    auto* dosage = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Dosage>(
                            ABSTRACTREPO, dosages);
                    dosage->setRoute(overlapingDosage.last()->getRoute());
                    dosage->setIsAtSteadyState(overlapingDosage.last()->getIsAtSteadyState());

                    dosage->setApplied(minEnd);
                    // End date is currently the same as applied date because the end date is corrected later on the xml flat import process
                    dosage->setEndTime(dosage->getApplied());

                    dosage->getQuantity()->setUnit(
                            Tucuxi::Gui::Core::Unit(overlapingDosage.last()->getQuantity()->getUnitstring()));
                    dosage->getQuantity()->setValue(lastDosageValue);

                    dosage->setTinf(Duration(0, 0, 0, dosage->getApplied().msecsTo(maxEnd)));

                    //Warning
                    msg = "This is an automatically created dosage representing the end of a previous dosage";
                    createUncastedDosageValue(dosage, "Dose", QString::number(lastDosageValue), msg);
                    createUncastedDosageValue(dosage, "From", dosage->getApplied().toString("dd/MM/yy hh:mm"), msg);
                    createUncastedDosageValue(dosage, "Infusion", dosage->getTinf().toString(), msg);

                    dosages->append(dosage);
                }
            }
        }
    }
}

void FlatInterpretationRequestBuilder::setDosageEndDateInterval(Tucuxi::Gui::Core::DosageHistory* dosages)
{
    //Sort the dosages by applied date
    dosages->sort(compareDosageAppliedDate);
    //Iterate the dosages to correctly set interval time and end date
    QList<Tucuxi::Gui::Core::Dosage*>::iterator next;
    qint64 interval_sec = -1;
    for (QList<Tucuxi::Gui::Core::Dosage*>::iterator it = dosages->getList().begin(); it != dosages->getList().end();
         ++it) {
        next = it + 1;
        //The end time and interval is computed using next dosage applied time, if any
        if (next != dosages->getList().end()) {
            (*it)->setEndTime((*next)->getApplied());
            interval_sec = (*it)->getApplied().secsTo((*it)->getEndTime());

            if (interval_sec > 0) {
                (*it)->setInterval(Tucuxi::Gui::Core::Duration(0, 0, interval_sec));
            }
            else {
                createUncastedIntervalValue(*it, interval_sec);
            }

            //If there is no next dosage, check if there is one previous interval
        }
        else if (interval_sec != -1) {
            //Use last interval to compute end time
            (*it)->setEndTime((*it)->getApplied().addSecs(interval_sec));

            if (interval_sec > 0) {
                (*it)->setInterval(Tucuxi::Gui::Core::Duration(0, 0, interval_sec));
            }
            else {
                createUncastedIntervalValue(*it, interval_sec);
            }
        }
    }
}

void FlatInterpretationRequestBuilder::groupDosage(Tucuxi::Gui::Core::DosageHistory* dosages)
{
    if (dosages->isEmpty()) {
        return;
    }

    //Build a list for grouped Dosages
    QList<Tucuxi::Gui::Core::Dosage*> groupedDosages;
    QList<Tucuxi::Gui::Core::Dosage*>::iterator next;

    //Sort the dosages by applied date
    dosages->sort(compareDosageAppliedDate);

    //Iterate the dosages to group dosages that follow each other with same interval and infusion time
    for (QList<Tucuxi::Gui::Core::Dosage*>::iterator it = dosages->getList().begin(); it != dosages->getList().end();
         ++it) {
        //Initiate the groupedDosage with the first dosage
        if (it == dosages->getList().begin()) {
            groupedDosages.append(*it);
        }

        next = it + 1;
        if (next != dosages->getList().end()) {
            //Check if next dosage begin when current dosage end and have the same quantity, interval and infusion time
            if (groupedDosages.last()->getEndTime() == (*next)->getApplied()
                && groupedDosages.last()->getQuantity()->getDbvalue() == (*next)->getQuantity()->getDbvalue()
                && groupedDosages.last()->getInterval() == (*next)->getInterval()
                && groupedDosages.last()->getTinf() == (*next)->getTinf()) {

                groupedDosages.last()->setEndTime((*next)->getEndTime());
            }
            else {
                groupedDosages.append(*next);
            }
        }
    }

    //Clear and update the dosages list
    dosages->clear();
    for (auto& groupedDosage : groupedDosages) {
        dosages->append(groupedDosage);
    }
}

InterpretationRequest* FlatInterpretationRequestBuilder::buildInterpretationRequest()
{
    auto* interpretationRequest = Tucuxi::Gui::Core::CoreFactory::createEntity<InterpretationRequest>(ABSTRACTREPO);
    auto* treatment = interpretationRequest->getTreatment();

    //Build patient
    SharedPatient shpatient = AdminFactory::createEntity<Patient>(ABSTRACTREPO);
    //Patient data
    auto* patient = dynamic_cast<Patient*>(shpatient);

    QString activeSubstanceId = reportNode.attribute(FlatRequestXmlNames::TagFullData);

    //Take the first element
    QDomElement firstElement = reportNode.firstChildElement(FlatRequestXmlNames::TagDetailsList)
                                       .firstChildElement(FlatRequestXmlNames::TagDetails);

    QDomElement detailElement = firstElement;

    //Take the encounter id each details element have the same encounter id for the current interpretation
    patient->externalId(detailElement.attribute(FlatRequestXmlNames::AttrEncounterId));

    //Build dosages to be filled when parsing the file
    auto* dosages = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::DosageHistory>(ABSTRACTREPO);

    //Build measure to be filled when parsing the file
    auto* measures = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::CoreMeasureList>(ABSTRACTREPO);

    //Build covariate list when parsing the file
    auto* covariates =
            Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::PatientVariateList>(ABSTRACTREPO, patient);

    //Iterate through all details element to built an interpretation request
    while (!detailElement.isNull()) {
        // The translation shouldn't be necessary with the current dbConnect
        QString internalId = nameTranslator->nameToInternalId(
                detailElement.attribute(FlatRequestXmlNames::AttrData));

        if (internalId == FlatRequestXmlNames::ValueTypeSex) {
            patient->person()->gender(
                    detailElement.attribute(FlatRequestXmlNames::AttrValue).toLower() == "masculin"
                            ? Person::Male
                            : Person::Female);
        }
        else if (internalId == FlatRequestXmlNames::ValueTypeBirthDate) {
            QString dateString = detailElement.attribute(FlatRequestXmlNames::AttrValue);
            QDate date = QDateTime::fromString(dateString, "MM-dd-yyyy hh:mm:ss").date();
            patient->person()->birthday(date);
        }
        else if (internalId == FlatRequestXmlNames::ValueTypeBodyWeight) {
            createCovariate(detailElement, "bodyweight", "kg", covariates);
        }
        else if (internalId == FlatRequestXmlNames::ValueTypeCreatinine) {
            createCovariate(detailElement, "creatinine", "µmol/l", covariates);
        }
        else if (internalId == FlatRequestXmlNames::ValueTypeSample) {
            createMeasure(detailElement, activeSubstanceId, measures);
        }
        else if (internalId == FlatRequestXmlNames::ValueTypeFlowRate) {
            createFlowRateDosage(detailElement, dosages);
        }
        else if (internalId == FlatRequestXmlNames::ValueTypeDosage) {
            createDosage(detailElement, firstElement, dosages);
        }

        detailElement = detailElement.nextSiblingElement(FlatRequestXmlNames::TagDetails);
    }

    //Prediction patient
    treatment->setPatient(shpatient);
    patient->setParent(treatment);

    treatment->setActiveSubstanceId(activeSubstanceId);

    splitOverlappingDosage(dosages);
    setDosageEndDateInterval(dosages);

    if (GuiUtils::AppGlobals::getInstance()->getGroupIntake()) {
        groupDosage(dosages);
    }

    //Prediction dosage
    treatment->setDosages(dosages);
    dosages->setParent(treatment);

    // Sort the measures chronologicaly
    measures->sort(compareMeasureMoment);

    //Prediction samples
    treatment->setMeasures(measures);
    measures->setParent(treatment);

    //Prediction covariates
    treatment->setCovariates(covariates);
    covariates->setParent(treatment);

    return interpretationRequest;
}

} // namespace FlatRequest
} // namespace Gui
} // namespace Tucuxi
