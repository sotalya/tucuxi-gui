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


#include <QMessageBox>

#include "interpretationrequestbuilder.h"

#include "admin/src/adminfactory.h"
#include "apputils/src/apputilsfactory.h"
#include "apputils/src/apputilsrepository.h"
#include "core/core.h"
#include "core/corefactory.h"
#include "core/dal/drug/target.h"
#include "core/dal/drugtreatment.h"
#include "core/dal/uncastedvalue.h"
#include "covariateidtranslator.h"
#include "drugidtranslator.h"
#include "formulationandroutetranslator.h"
#include "routetranslator.h"

using namespace Tucuxi::Gui::Admin;

namespace Tucuxi {
namespace Gui {
namespace Rest {


//InterpretationRequestBuilder::InterpretationRequestBuilder(const MessageContent &content) :
InterpretationRequestBuilder::InterpretationRequestBuilder(const QDomDocument& content) : content(content)
{
    //Get the control ID
    //    content.setValue("controlId", doc.documentElement().attributeNode("controlId").value());
    datasetNode = content.documentElement().firstChildElement("dataset");

    //Get request data
    //    content.setValue("request.id",    datasetNode.firstChildElement("requestId").firstChild().toText().data());
    //    content.setValue("request.state", datasetNode.firstChildElement("requestState").firstChild().toText().data());
}


InterpretationRequestBuilder::~InterpretationRequestBuilder() = default;

InterpretationRequest* InterpretationRequestBuilder::buildInterpretationRequest()
{
    //ToDo: check critical info and build, or store incomplete data
    //ToDo: set requestId and state when added to DAL object
    //ToDo: set the practician when added to DAL object
    //ToDo: set the clinicals when added to DAL object

    auto* interpretationRequest = Tucuxi::Gui::Core::CoreFactory::createEntity<InterpretationRequest>(ABSTRACTREPO);
    Tucuxi::Gui::Core::DrugTreatment* treatment = interpretationRequest->getTreatment();
    treatment->setParent(interpretationRequest);
    //Prediction patient
    treatment->setPatient(buildPatient("patient"));
    treatment->getPatient()->setParent(treatment);
    //Prediction drug
    QString activeSubstanceId = buildDrug("drug");
    if (activeSubstanceId.isEmpty()) {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::NOEZERROR,
              QObject::tr("Drug not found, cannot build interpretationRequest for analysis."));
        return nullptr;
    }

    treatment->setActiveSubstanceId(activeSubstanceId);

    //Prediction dosage
    treatment->setDosages(buildDosages("dosages"));
    treatment->getDosages()->setParent(treatment);

    //Prediction samples
    Tucuxi::Gui::Core::CoreMeasureList* measures = buildSamples("samples", treatment->getPatient(), activeSubstanceId);
    treatment->setMeasures(measures);
    treatment->getMeasures()->setParent(treatment);

    //Prediction covariates
    Tucuxi::Gui::Core::PatientVariateList* covariates = buildCovariates("covariates", treatment->getPatient());
    treatment->setCovariates(covariates);

    interpretationRequest->setClinicals(buildClinical("clinicals"));

    auto mandator = buildPractician("mandator");
    interpretationRequest->setPractician(mandator);

    //targets


    return interpretationRequest;
}


QString InterpretationRequestBuilder::buildDrug(const QString& rootKey)
{

    // Currently we use the Chuv drug ID translator.
    // However in the future an XML file for translating it would be more flexible
    //DrugIdTranslator *translator = new ChuvDrugIdTranslator();
#ifdef CONFIG_DEMO
    DummyDrugIdTranslator* translator = new DummyDrugIdTranslator();
#else
    auto* translator = new ExternalDrugIdTranslator();
    translator->setFileName(QCoreApplication::applicationDirPath() + "/drugidtranslations.ini");
#endif // CONFIG_DEMO
    QString restDrugId = datasetNode.firstChildElement("drug").firstChildElement("drugId").firstChild().toText().data();
    QString drugId = translator->restToInternalId(restDrugId);



    delete translator;
    if (drugId.isEmpty()) {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::NOEZERROR,
              QObject::tr("The drug corresponding to ID %1 is not available").arg(restDrugId));
        return "";
    }

    QList<Tucuxi::Gui::Core::DrugModel*> list;
    APPUTILSREPO->getDrugsList(list);
    bool valid = false;
    foreach (Tucuxi::Gui::Core::DrugModel* drugModel, list) {
        if (drugModel->getActiveSubstance()->getSubstanceId() == drugId)
            valid = true;
    }
    if (!valid) {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::NOEZERROR,
              QObject::tr("Drug not found, cannot build drug for analysis."));
        return "";
    }

    return drugId;
}

Tucuxi::Gui::Core::DosageHistory* InterpretationRequestBuilder::buildDosages(const QString& rootKey)
{
    //ToDo: check critical info and build, or store incomplete data
    //ToDo: check how to deal with dosage end date

    auto* dosages = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::DosageHistory>(ABSTRACTREPO);

    //Get dosages data
    QDomElement dosageNode = datasetNode.firstChildElement("dosages").firstChildElement("dosage");
    while (!dosageNode.isNull()) {
        auto* dosage = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Dosage>(ABSTRACTREPO, dosages);

        //Dosage data
        auto* admin = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::Admin>(ABSTRACTREPO, dosage);

        QString restRoute = dosageNode.firstChildElement("intake").firstChild().toText().data();

        QString drugId = buildDrug("drug");

        //        FormulationAndRouteTranslator *translatorFormulationAndRoute = new ChuvFormulationAndRouteTranslator();
        auto* translatorFormulationAndRoute = new ExternalFormulationAndRouteTranslator();
        translatorFormulationAndRoute->setFileName(
                QCoreApplication::applicationDirPath() + "/formulationandroutetranslations.ini");

        Tucuxi::Core::FormulationAndRoute formulationAndRoute =
                translatorFormulationAndRoute->restToInternalFormulationAndRoute(drugId, restRoute);
        delete translatorFormulationAndRoute;
        /*
        switch (formulationAndRoute.getAbsorptionModel()) {
        case Tucuxi::Core::AbsorptionModel::Extravascular: admin->setRoute(Tucuxi::Gui::Core::DMAdmin::EXTRA); break;
        case Tucuxi::Core::AbsorptionModel::ExtravascularLag: admin->setRoute(Tucuxi::Gui::Core::DMAdmin::EXTRALAG); break;
        case Tucuxi::Core::AbsorptionModel::Infusion: admin->setRoute(Tucuxi::Gui::Core::DMAdmin::INFUSION); break;
        case Tucuxi::Core::AbsorptionModel::Intravascular: admin->setRoute(Tucuxi::Gui::Core::DMAdmin::BOLUS); break;
        case Tucuxi::Core::AbsorptionModel::Undefined: {
            admin->setRoute(Tucuxi::Gui::Core::DMAdmin::UNVALID);
            EXLOG(QtWarningMsg, Tucuxi::Gui::Core::DATAERROR, QObject::tr("The applied intake: %1 was not parsed into a valid intake").arg(restRoute));
            Tucuxi::Gui::Core::UncastedValue *uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(ABSTRACTREPO, dosage->getUncastedValues());
            uncasted->setField("intake");
            uncasted->setText(restRoute);
            uncasted->setComment("The applied intake was not parsed into a valid intake.");
            dosage->getUncastedValues()->append(uncasted);
        } break;
        }
*/
        Tucuxi::Core::FormulationAndRoute dmf(
                formulationAndRoute.getFormulation(),
                formulationAndRoute.getAdministrationRoute(),
                formulationAndRoute.getAdministrationName());

        admin->setFormulationAndRoute(dmf);
        dosage->setRoute(admin);

        {
            //Dosage date
            QString dateString = dosageNode.firstChildElement("startDate").firstChild().toText().data();
            QDateTime appl = QDateTime::fromString(dateString, Qt::ISODate);
            if (appl.isValid()) {
                dosage->setApplied(appl);
            }
            else {
                EXLOG(QtWarningMsg,
                      Tucuxi::Gui::Core::DATAERROR,
                      QObject::tr("The applied date: %1 was not parsed into a valid QDateTime").arg(dateString));
                auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                        ABSTRACTREPO, dosage->getUncastedValues());
                uncasted->setField("startDate");
                uncasted->setText(dateString);
                uncasted->setComment("The start time was not parsed into a valid date.");
                dosage->getUncastedValues()->append(uncasted);
            }
        }
        {
            QString dateString = dosageNode.firstChildElement("lastDate").firstChild().toText().data();
            QDateTime endt = QDateTime::fromString(dateString, Qt::ISODate);
            if (endt.isValid()) {
                dosage->setEndTime(endt);
            }
            else {
                EXLOG(QtWarningMsg,
                      Tucuxi::Gui::Core::DATAERROR,
                      QObject::tr("The endtime date: %1 was not parsed into a valid QDateTime").arg(dateString));
                auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                        ABSTRACTREPO, dosage->getUncastedValues());
                uncasted->setField("lastDate");
                uncasted->setText(dateString);
                uncasted->setComment("The end time was not parsed into a valid date.");
                dosage->getUncastedValues()->append(uncasted);
            }
        }

        if (dosage->getEndTime() < dosage->getApplied()) {

            EXLOG(QtWarningMsg,
                  Tucuxi::Gui::Core::DATAERROR,
                  QObject::tr("The endtime date: %1 is earlier than starttime %2")
                          .arg(dosage->getEndTime().toString())
                          .arg(dosage->getApplied().toString()));
            auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                    ABSTRACTREPO, dosage->getUncastedValues());
            uncasted->setField("End time");
            uncasted->setText(dosage->getEndTime().toString());
            uncasted->setComment(
                    QString("Dosage end time prior to apply time. Using a fake end time 3 days after start"));
            dosage->setEndTime(dosage->getApplied().addDays(3));
            dosage->getUncastedValues()->append(uncasted);
        }

        //Dosage value
        {
            bool ok = true;
            QString valueString =
                    dosageNode.firstChildElement("dose").firstChildElement("value").firstChild().toText().data();
            double value = valueString.toDouble(&ok);
            if (ok)
                dosage->getQuantity()->setValue(value);

            else {

                /***************************************************************/

                std::string dose, unit;
                std::string doseUnit = valueString.toStdString();

                for (int i = 0; i < valueString.length(); i++) {
                    if (isdigit(doseUnit[i]))
                        dose.push_back(doseUnit[i]);
                    else if (
                            (doseUnit[i]) >= 'a'
                            && doseUnit[i] <= 'z') /*|| (doseUnit[i] >= 'A' && doseUnit[i] >= 'Z'))*/
                        unit.push_back(doseUnit[i]);
                }

                std::cout << "Dose [unit] : " << dose << " [" << unit << "]" << std::endl;

                if (dose != "")
                    dosage->getQuantity()->setValue(
                            QString::fromStdString(dose)
                                    .toDouble() /*+ 1*/); // Runs Ok (adding 1 to check if change is effective)

                if (unit != "") {
                    QString QUnit = QString::fromStdString(unit);
                    dosage->getQuantity()->setUnitstring(QUnit);
                }
                else {
                    //                    Tucuxi::Gui::Core::Unit unit1;                // 1st way to set unit
                    //                    unit1.fromString("beans");
                    //                    dosage->getQuantity()->setUnit(unit1);

                    //                    QString unit2 = "sprouts";                    // 2nd way to set unit
                    //                    dosage->getQuantity()->setUnitstring(unit2);

                    //                    dosage->getQuantity()->setUnit(unit1);
                }

                if (dosage->getQuantity()->getUnitstring().toStdString() == "") {
                }

                std::cout << "Dosage : " << dosage->getQuantity()->getUnitstring().toStdString()
                          << std::endl; // Actually gets kg



                /***************************************************************/

                EXLOG(QtWarningMsg,
                      Tucuxi::Gui::Core::DATAERROR,
                      QObject::tr("The value: %1 was not parsed into a valid double").arg(valueString));
                auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                        ABSTRACTREPO, dosage->getUncastedValues());
                uncasted->setField("dose value");
                uncasted->setText(valueString);
                //                uncasted->setComment("Please fill yourself the dosage");
                uncasted->setComment("Please check dosage value and unit");
                dosage->getUncastedValues()->append(uncasted);
            }
        }

        {
                /**************************************************
             * TODO: Generated Uncasted values if required. Not yet ready to handle that correctly
             *************************************************/
                //            dosage->getQuantity()->setUnit(dosageNode.firstChildElement("dose").firstChildElement("unit").firstChild().toText().data());
        }

        //Dosage interval
        {
            bool ok = true;
            QString valueString =
                    dosageNode.firstChildElement("interval").firstChildElement("value").firstChild().toText().data();
            QString unit =
                    dosageNode.firstChildElement("interval").firstChildElement("unit").firstChild().toText().data();
            int value = valueString.toInt(&ok);
            if (ok) {
                if (unit == "h") {
                    dosage->setInterval(Tucuxi::Gui::Core::Duration(value));
                }
                else if (unit == "d") {
                    dosage->setInterval(Tucuxi::Gui::Core::Duration(24 * value));
                }
                else if ((unit == "m") || (unit == "min")) {
                    dosage->setInterval(Tucuxi::Gui::Core::Duration((( double )(value)) / 60));
                }
                else if ((value >= 1) && (value <= 4)) {
                    dosage->setInterval(Tucuxi::Gui::Core::Duration(24 / value));
                    auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                            ABSTRACTREPO, dosage->getUncastedValues());
                    uncasted->setField("interval value");
                    uncasted->setText(valueString);
                    uncasted->setStatus(Tucuxi::Gui::Core::UncastedStatus::PartiallyCasted);
                    uncasted->setComment("Assuming the interval indicates the number of doses per day");
                    dosage->getUncastedValues()->append(uncasted);
                }
                else {
                    dosage->setInterval(Tucuxi::Gui::Core::Duration(value));
                    auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                            ABSTRACTREPO, dosage->getUncastedValues());
                    uncasted->setField("interval value");
                    uncasted->setText(valueString);
                    uncasted->setStatus(Tucuxi::Gui::Core::UncastedStatus::PartiallyCasted);
                    uncasted->setComment("Assuming hours as unit");
                    dosage->getUncastedValues()->append(uncasted);
                }
            }
            else if (valueString.split(":").size() == 3) {
                QStringList list = valueString.split(":");
                bool ok1 = true;
                bool ok2 = true;
                bool ok3 = true;
                int h = list[0].toInt(&ok1);
                int m = list[1].toInt(&ok2);
                int s = list[2].toInt(&ok3);
                if (ok1 && ok2 && ok3) {
                    dosage->setInterval(Tucuxi::Gui::Core::Duration(h, m, s));
                }
                else {
                    EXLOG(QtWarningMsg,
                          Tucuxi::Gui::Core::DATAERROR,
                          QObject::tr("The interval time: %1 was not parsed into a valid double").arg(valueString));
                    auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                            ABSTRACTREPO, dosage->getUncastedValues());
                    uncasted->setField("interval value");
                    uncasted->setText(valueString);
                    uncasted->setComment("Please fill yourself the dosage interval");
                    dosage->getUncastedValues()->append(uncasted);
                }
            }
            else {
                EXLOG(QtWarningMsg,
                      Tucuxi::Gui::Core::DATAERROR,
                      QObject::tr("The interval time: %1 was not parsed into a valid double").arg(valueString));
                auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                        ABSTRACTREPO, dosage->getUncastedValues());
                uncasted->setField("interval value");
                uncasted->setText(valueString);
                uncasted->setComment("Please fill yourself the dosage interval");
                dosage->getUncastedValues()->append(uncasted);
            }
        }

        //Dosage infusion time, only do it in case of infusion
        if (dosage->getRoute()->getFormulationAndRoute().getAdministrationRoute()
            == Tucuxi::Core::AdministrationRoute::IntravenousDrip) {
            bool ok = true;
            QString valueString =
                    dosageNode.firstChildElement("infusion").firstChildElement("value").firstChild().toText().data();
            QString unit =
                    dosageNode.firstChildElement("infusion").firstChildElement("unit").firstChild().toText().data();
            int value = valueString.toInt(&ok);
            if (!ok) {
                double dValue = valueString.toDouble(&ok);
                if (ok) {
                    value = static_cast<int>(dValue);
                    if (static_cast<double>(value) != dValue) {
                        ok = false;
                    }
                }
            }
            if (ok) {

                if (unit == "h") {
                    dosage->setTinf(Tucuxi::Gui::Core::Duration(value));
                }
                else if (unit == "d") {
                    dosage->setTinf(Tucuxi::Gui::Core::Duration(24 * value));
                }
                else if ((unit == "m") || (unit == "min")) {
                    dosage->setTinf(Tucuxi::Gui::Core::Duration(0, value));
                }
                else {
                    dosage->setTinf(Tucuxi::Gui::Core::Duration(0, value));
                    auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                            ABSTRACTREPO, dosage->getUncastedValues());
                    uncasted->setField("infusion time value");
                    uncasted->setText(valueString);
                    uncasted->setStatus(Tucuxi::Gui::Core::UncastedStatus::PartiallyCasted);
                    uncasted->setComment("Assuming minutes as unit");
                    dosage->getUncastedValues()->append(uncasted);
                }
            }
            else {
                // Set 60 minutes by default
                dosage->setTinf(Tucuxi::Gui::Core::Duration(0, 60));
                EXLOG(QtWarningMsg,
                      Tucuxi::Gui::Core::DATAERROR,
                      QObject::tr("The infusion time: %1 was not parsed into a valid double").arg(valueString));
                auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                        ABSTRACTREPO, dosage->getUncastedValues());
                uncasted->setField("infusion value");
                uncasted->setText(valueString);
                uncasted->setComment("Assuming 1 hour, but please fill yourself the dosage infusion time");
                dosage->getUncastedValues()->append(uncasted);
            }
        }

        // TODO : To be checked
        dosage->setIsAtSteadyState(false);

        dosages->append(dosage);

        dosageNode = dosageNode.nextSiblingElement("dosage");
    }

    return dosages;
}

Tucuxi::Gui::Core::PatientVariateList* InterpretationRequestBuilder::buildCovariates(
        const QString& rootKey, const SharedPatient patient)
{
    //ToDo: check critical info and build, or store incomplete data
    //ToDo: set the covariate type based on the drug data
    //ToDo: set the covariate nature when added to DAL object

    // ChuvCovariateIdTranslator covariateIdTranslator;
    ExternalCovariateIdTranslator covariateIdTranslator;
    covariateIdTranslator.setFileName(QCoreApplication::applicationDirPath() + "/covariateidtranslations.ini");

    auto* covariates =
            Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::PatientVariateList>(ABSTRACTREPO, patient);

    //Get covariates data
    QDomElement covariateNode = datasetNode.firstChildElement("covariates").firstChildElement("covariate");
    while (!covariateNode.isNull()) {
        auto* covariate = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::PatientVariate>(ABSTRACTREPO);

        //Covariate data
        QString covariateId = covariateIdTranslator.restToInternalId(
                covariateNode.firstChildElement("name").firstChild().toText().data());
        covariate->setCovariateId(covariateId);


        //date
        QString dateString = covariateNode.firstChildElement("date").firstChild().toText().data();
        QDateTime date = QDateTime::fromString(dateString, Qt::ISODate);
        if (date.isValid()) {
            covariate->setDate(date);
        }
        else {
            EXLOG(QtWarningMsg,
                  Tucuxi::Gui::Core::DATAERROR,
                  QObject::tr("The date: %1 was not parsed into a valid QDateTime").arg(dateString));
            auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                    ABSTRACTREPO, covariate->getUncastedValues());
            uncasted->setField("date");
            uncasted->setText(dateString);
            covariate->getUncastedValues()->append(uncasted);
        }


        //Covariate value
        {
            bool ok = true;
            QString valueString =
                    covariateNode.firstChildElement("value").firstChildElement("value").firstChild().toText().data();

            /************************************************************
             * TODO: Check that. It uses int, but could be double I guess
             ************************************************************/
            double value = valueString.toDouble(&ok);
            if (ok)
                covariate->getQuantity()->setValue(value);
            else {
                EXLOG(QtWarningMsg,
                      Tucuxi::Gui::Core::DATAERROR,
                      QObject::tr("The value: %1 was not parsed into a valid double").arg(valueString));
                auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                        ABSTRACTREPO, covariate->getUncastedValues());
                uncasted->setField("covariate value");
                uncasted->setText(valueString);
                covariate->getUncastedValues()->append(uncasted);
            }
        }

        /********************************************************************
         * TODO: The unit should be checked. Not yet ready to be implemented.
         ********************************************************************/
        covariate->getQuantity()->setUnit(
                covariateNode.firstChildElement("value").firstChildElement("unit").firstChild().toText().data());

        /************************************************************
         * TODO: Check that. It uses int, but could be double I guess.
         * This is related to the conversion also (See above).
         ************************************************************/
        covariate->setType(QMetaType::Int);

        covariates->append(covariate);
        covariateNode = covariateNode.nextSiblingElement("covariate");
    }

    return covariates;
}

/*
bool InterpretationRequestBuilder::buildClinicals(const QString &rootKey, InterpretationRequest *InterpretationRequest)
{

    QDomElement clinicalNode = datasetNode.firstChildElement(rootKey).firstChildElement("clinical");
        while (!clinicalNode.isNull()) {
            QString name = clinicalNode.firstChildElement("name").firstChild().toText().data();
            QString value = clinicalNode.firstChildElement("value").firstChild().toText().data();
            QString date = clinicalNode.firstChildElement("date").firstChild().toText().data();
            QString comment = clinicalNode.firstChildElement("comment").firstChild().toText().data();

            Clinical* clinical = AdminFactory::createEntity<Clinical>(ABSTRACTREPO);

            //Covariate data
            clinical->setName(clinicalNode.firstChildElement("name").firstChild().toText().data());
            clinical->setDate(QDateTime::fromString(clinicalNode.firstChildElement("date").firstChild().toText().data(), Qt::ISODate));
            clinical->setValue(clinicalNode.firstChildElement("value").firstChild().toText().data());
            clinical->setComment(clinicalNode.firstChildElement("comment").firstChild().toText().data());

    //        clinicals.append(clinical);
    //        clinicalNode = clinicalNode.nextSiblingElement("clinical");
        }
}
*/

ClinicalSet* InterpretationRequestBuilder::buildClinical(const QString& rootKey)
{
    auto* clinicals = AdminFactory::createEntity<ClinicalSet>(ABSTRACTREPO);

    //Get clinicals data
    QDomElement clinicalNode = datasetNode.firstChildElement("clinicals").firstChildElement("clinical");
    while (!clinicalNode.isNull()) {
        auto* clinical = AdminFactory::createEntity<Clinical>(ABSTRACTREPO);

        //Covariate data
        clinical->setName(clinicalNode.firstChildElement("name").firstChild().toText().data());
        clinical->setDate(QDateTime::fromString(
                clinicalNode.firstChildElement("date").firstChild().toText().data(), Qt::ISODate));
        clinical->setValue(clinicalNode.firstChildElement("value").firstChild().toText().data());
        clinical->setComment(clinicalNode.firstChildElement("comment").firstChild().toText().data());

        clinicals->append(clinical);
        clinicalNode = clinicalNode.nextSiblingElement("clinical");
    }
    return clinicals;
}

SharedPatient InterpretationRequestBuilder::buildPatient(const QString& rootKey)
{
    //ToDo: check critical info and build, or store incomplete data
    //ToDo: add the patient institute when added to DAL object

    SharedPatient shpatient = AdminFactory::createEntity<Patient>(ABSTRACTREPO);

    auto patientNode = datasetNode.firstChildElement("patient");

    //Patient data
    auto* patient = static_cast<Patient*>(shpatient);
    patient->externalId(patientNode.firstChildElement("patientId").firstChild().toText().data());
    patient->stayNumber(patientNode.firstChildElement("stayNumber").firstChild().toText().data());
    patient->person()->firstname(
            patientNode.firstChildElement("name").firstChildElement("firstName").firstChild().toText().data());
    patient->person()->name(
            patientNode.firstChildElement("name").firstChildElement("lastName").firstChild().toText().data());
    patient->person()->gender(
            patientNode.firstChildElement("gender").firstChild().toText().data() == "male" ? Person::Male
                                                                                           : Person::Female);

    //date
    QString dateString = patientNode.firstChildElement("birthdate").firstChild().toText().data();
    QDate date = QDateTime::fromString(dateString, Qt::ISODate).date();
    if (date.isValid()) {
        patient->person()->birthday(date);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The date: %1 was not parsed into a valid QDateTime").arg(dateString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, patient->person()->getUncastedValues());
        uncasted->setField("birthdate");
        uncasted->setText(dateString);
        patient->person()->getUncastedValues()->append(uncasted);
    }


    //Patient contact
    patient->person()->location()->address(
            patientNode.firstChildElement("contact").firstChildElement("address").firstChild().toText().data());
    patient->person()->location()->postcode(
            patientNode.firstChildElement("contact").firstChildElement("postcode").firstChild().toText().data());
    patient->person()->location()->city(
            patientNode.firstChildElement("contact").firstChildElement("city").firstChild().toText().data());
    patient->person()->location()->state(
            patientNode.firstChildElement("contact").firstChildElement("state").firstChild().toText().data());
    patient->person()->location()->country(
            patientNode.firstChildElement("contact").firstChildElement("country").firstChild().toText().data());

    //Patient phones
    patient->person()->setPhones(buildPhoneList(rootKey, ""));

    //Patient mails
    patient->person()->setEmails(buildEmails(rootKey, ""));

    //Get patient data
    //    content.setValue("patient.name.middle", patientNode.firstChildElement("name").firstChildElement("middleName").firstChild().toText().data());
    return shpatient;
}

SharedPractician InterpretationRequestBuilder::buildPractician(const QString& rootKey)
{
    //ToDo: check critical info and build, or store incomplete data

    auto practician = AdminFactory::createEntity<Practician>(ABSTRACTREPO);

    auto mandatorNode = datasetNode.firstChildElement("mandator");

    //Practician data
    practician->externalId(mandatorNode.firstChildElement("practicianId").firstChild().toText().data());
    practician->title(mandatorNode.firstChildElement("title").firstChild().toText().data());
    practician->person()->firstname(
            mandatorNode.firstChildElement("name").firstChildElement("firstName").firstChild().toText().data());
    practician->person()->name(
            mandatorNode.firstChildElement("name").firstChildElement("lastName").firstChild().toText().data());
    practician->person()->gender(
            mandatorNode.firstChildElement("gender").firstChild().toText().data() == "male" ? Person::Male
                                                                                            : Person::Female);

    //date
    QString dateString = mandatorNode.firstChildElement("birthdate").firstChild().toText().data();
    QDate date = QDateTime::fromString(dateString, Qt::ISODate).date();
    if (date.isValid()) {
        practician->person()->birthday(date);
    }
    else {
        EXLOG(QtWarningMsg,
              Tucuxi::Gui::Core::DATAERROR,
              QObject::tr("The date: %1 was not parsed into a valid QDate").arg(dateString));
        auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                ABSTRACTREPO, practician->person()->getUncastedValues());
        uncasted->setField("birthdate");
        uncasted->setText(dateString);
        practician->person()->getUncastedValues()->append(uncasted);
    }


    //Practician contact
    practician->person()->location()->address(
            mandatorNode.firstChildElement("contact").firstChildElement("address").firstChild().toText().data());
    practician->person()->location()->postcode(
            mandatorNode.firstChildElement("contact").firstChildElement("postcode").firstChild().toText().data());
    practician->person()->location()->city(
            mandatorNode.firstChildElement("contact").firstChildElement("city").firstChild().toText().data());
    practician->person()->location()->state(
            mandatorNode.firstChildElement("contact").firstChildElement("state").firstChild().toText().data());
    practician->person()->location()->country(
            mandatorNode.firstChildElement("contact").firstChildElement("country").firstChild().toText().data());

    //Practician phones
    practician->person()->setPhones(buildPhoneList(rootKey, ""));

    //Practician mails
    practician->person()->setEmails(buildEmails(rootKey, ""));

    //Practician institute
    practician->institute(buildInstitute(rootKey));

    //Get mandator data
    //    content.setValue("mandator.name.middle", mandatorNode.firstChildElement("name").firstChildElement("middleName").firstChild().toText().data());
    return practician;
}

SharedInstitute InterpretationRequestBuilder::buildInstitute(const QString& rootKey)
{
    //ToDo: check critical info and build, or store incomplete data

    auto institute = AdminFactory::createEntity<Institute>(ABSTRACTREPO);

    //Institute data
    institute->externalId(datasetNode.firstChildElement(rootKey)
                                  .firstChildElement("institute")
                                  .firstChildElement("instituteId")
                                  .firstChild()
                                  .toText()
                                  .data());
    institute->name(datasetNode.firstChildElement(rootKey)
                            .firstChildElement("institute")
                            .firstChildElement("name")
                            .firstChild()
                            .toText()
                            .data());

    //Institute contact
    institute->location()->address(datasetNode.firstChildElement(rootKey)
                                           .firstChildElement("institute")
                                           .firstChildElement("contact")
                                           .firstChildElement("address")
                                           .firstChild()
                                           .toText()
                                           .data());
    //    institute->location()->postcode(content.value(rootKey + ".contact.postcode"));
    institute->location()->city(datasetNode.firstChildElement(rootKey)
                                        .firstChildElement("institute")
                                        .firstChildElement("contact")
                                        .firstChildElement("city")
                                        .firstChild()
                                        .toText()
                                        .data());
    institute->location()->state(datasetNode.firstChildElement(rootKey)
                                         .firstChildElement("institute")
                                         .firstChildElement("contact")
                                         .firstChildElement("state")
                                         .firstChild()
                                         .toText()
                                         .data());
    institute->location()->country(datasetNode.firstChildElement(rootKey)
                                           .firstChildElement("institute")
                                           .firstChildElement("contact")
                                           .firstChildElement("country")
                                           .firstChild()
                                           .toText()
                                           .data());

    //Institute phones
    institute->setPhones(buildPhones(rootKey, "institute"));

    //Institute mails
    institute->setEmails(buildEmails(rootKey, "institute"));

    //Get patient institute contact
    //    content.setValue("patient.institute.contact.postcode", patientNode.firstChildElement("institute").firstChildElement("contact").firstChildElement("postcode").firstChild().toText().data());
    return institute;
}

Tucuxi::Gui::Core::CoreMeasureList* InterpretationRequestBuilder::buildSamples(
        const QString& rootKey, const SharedPatient patient, const QString& activeSubstance)
{
    //ToDo: check critical info and build, or store incomplete data
    //ToDo: add multiple concentrations when DAL object supports it

    //Get samples data
    auto* measures = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::CoreMeasureList>(ABSTRACTREPO);
    QDomElement sampleNode = datasetNode.firstChildElement("samples").firstChildElement("sample");
    while (!sampleNode.isNull()) {

        // We iterate over the concentrations to build a Measure for each concentration
        QDomElement concentrationNode =
                sampleNode.firstChildElement("concentrations").firstChildElement("concentration");
        while (!concentrationNode.isNull()) {
            auto* measure = AdminFactory::createEntity<Measure>(ABSTRACTREPO, measures);

            //Measure data
            measure->sampleID(sampleNode.firstChildElement("id").firstChild().toText().data());

            //Measure dates
            {
                //date
                QString dateString = sampleNode.firstChildElement("sampleDate").firstChild().toText().data();
                QDateTime date = QDateTime::fromString(dateString, Qt::ISODate);
                if (date.isValid()) {
                    measure->setMoment(date);
                }
                else {
                    EXLOG(QtWarningMsg,
                          Tucuxi::Gui::Core::DATAERROR,
                          QObject::tr("The date: %1 was not parsed into a valid QDateTime").arg(dateString));
                    auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                            ABSTRACTREPO, measure->getUncastedValues());
                    uncasted->setField("sampleDate");
                    uncasted->setText(dateString);
                    measure->getUncastedValues()->append(uncasted);
                    measure->setEnable(false);
                }
            }

            {
                //date
                QString dateString = sampleNode.firstChildElement("arrivalDate").firstChild().toText().data();
                QDateTime date = QDateTime::fromString(dateString, Qt::ISODate);
                if (date.isValid()) {
                    measure->arrivalDate(date);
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
            }

            auto* amt = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::IdentifiableAmount>(
                    ABSTRACTREPO, measure);

            //Concentration value
            {
                bool ok = true;
                QString valueString = concentrationNode.firstChildElement("value").firstChild().toText().data();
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

            //Analyte Id
            {

#ifdef CONFIG_DEMO
                DummyDrugIdTranslator* translator = new DummyDrugIdTranslator();
#else
                auto* translator = new ExternalDrugIdTranslator();
                translator->setFileName(QCoreApplication::applicationDirPath() + "/drugidtranslations.ini");
#endif // CONFIG_DEMO
                QString restDrugId = concentrationNode.firstChildElement("analyte").firstChild().toText().data();
                QString drugId = translator->restToInternalId(restDrugId);

                delete translator;
                if (drugId.isEmpty()) {
                    EXLOG(QtWarningMsg,
                          Tucuxi::Gui::Core::DATAERROR,
                          QObject::tr("The drug corresponding to ID %1 is not available").arg(restDrugId));
                    auto* uncasted = Tucuxi::Gui::Core::CoreFactory::createEntity<Tucuxi::Gui::Core::UncastedValue>(
                            ABSTRACTREPO, measure->getUncastedValues());
                    uncasted->setField("analyte");
                    uncasted->setText(restDrugId);
                    uncasted->setComment(
                            QObject::tr("The drug corresponding to ID %1 is not available").arg(restDrugId));
                    measure->getUncastedValues()->append(uncasted);
                    measure->setEnable(false);
                }

                measure->setAnalyteId(drugId);
            }

            auto sUnit = concentrationNode.firstChildElement("unit").firstChild().toText().data();
            if (Common::UnitManager::isKnown(TucuUnit(sUnit.toStdString()))) {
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


            //Measure value
            measure->setConcentration(amt);
            measures->append(measure);

            concentrationNode = concentrationNode.nextSiblingElement("concentration");
        }

        sampleNode = sampleNode.nextSiblingElement("sample");
    }

    return measures;
}

QList<SharedPhone> InterpretationRequestBuilder::buildPhones(const QString& rootKey, const QString& rootKey2)
{
    QList<SharedPhone> phones;

    QDomElement patientPhoneNode;
    if (rootKey2 != "") {
        patientPhoneNode = datasetNode.firstChildElement(rootKey)
                                   .firstChildElement(rootKey2)
                                   .firstChildElement("contact")
                                   .firstChildElement("phones")
                                   .firstChildElement("phone");
    }
    else {
        patientPhoneNode = datasetNode.firstChildElement(rootKey)
                                   .firstChildElement("contact")
                                   .firstChildElement("phones")
                                   .firstChildElement("phone");
    }
    //Get patient phones
    while (!patientPhoneNode.isNull()) {
        auto phone = AdminFactory::createEntity<Phone>(ABSTRACTREPO);
        if (patientPhoneNode.hasAttribute("type")) {
            phone->setNumber(patientPhoneNode.firstChild().toText().data());
            phone->setType(toPhoneType(patientPhoneNode.attributeNode("type").value()));
        }
        else {
            phone->setNumber(patientPhoneNode.firstChildElement("number").firstChild().toText().data());
            phone->setType(toPhoneType(patientPhoneNode.firstChildElement("type").firstChild().toText().data()));
        }
        phones.append(phone);

        patientPhoneNode = patientPhoneNode.nextSiblingElement("phone");
    }

    return phones;
}


PhoneList* InterpretationRequestBuilder::buildPhoneList(const QString& rootKey, const QString& rootKey2)
{
    auto* phones = AdminFactory::createEntity<PhoneList>(ABSTRACTREPO);

    QDomElement patientPhoneNode;
    if (rootKey2 != "") {
        patientPhoneNode = datasetNode.firstChildElement(rootKey)
                                   .firstChildElement(rootKey2)
                                   .firstChildElement("contact")
                                   .firstChildElement("phones")
                                   .firstChildElement("phone");
    }
    else {
        patientPhoneNode = datasetNode.firstChildElement(rootKey)
                                   .firstChildElement("contact")
                                   .firstChildElement("phones")
                                   .firstChildElement("phone");
    }
    //Get patient phones
    while (!patientPhoneNode.isNull()) {
        auto phone = AdminFactory::createEntity<Phone>(ABSTRACTREPO);
        if (patientPhoneNode.hasAttribute("type")) {
            phone->setNumber(patientPhoneNode.firstChild().toText().data());
            phone->setType(toPhoneType(patientPhoneNode.attributeNode("type").value()));
        }
        else {
            phone->setNumber(patientPhoneNode.firstChildElement("number").firstChild().toText().data());
            phone->setType(toPhoneType(patientPhoneNode.firstChildElement("type").firstChild().toText().data()));
        }
        phones->append(phone);

        patientPhoneNode = patientPhoneNode.nextSiblingElement("phone");
    }

    return phones;
}

QList<Email*> InterpretationRequestBuilder::buildEmails(const QString& rootKey, const QString& rootKey2)
{
    QList<Email*> emails;

    //Get patient emails
    QDomElement patientEmailNode;
    if (rootKey2 != "") {
        patientEmailNode = datasetNode.firstChildElement(rootKey)
                                   .firstChildElement(rootKey2)
                                   .firstChildElement("contact")
                                   .firstChildElement("emails")
                                   .firstChildElement("email");
    }
    else {
        patientEmailNode = datasetNode.firstChildElement(rootKey)
                                   .firstChildElement("contact")
                                   .firstChildElement("emails")
                                   .firstChildElement("email");
    }
    while (!patientEmailNode.isNull()) {
        auto* email = AdminFactory::createEntity<Email>(ABSTRACTREPO);
        if (patientEmailNode.hasAttribute("type")) {
            email->setEmail(patientEmailNode.firstChild().toText().data());
            email->setType(toEmailType(patientEmailNode.attributeNode("type").value()));
        }
        else {
            email->setEmail(patientEmailNode.firstChildElement("address").firstChild().toText().data());
            email->setType(toEmailType(patientEmailNode.firstChildElement("type").firstChild().toText().data()));
        }
        emails.append(email);

        patientEmailNode = patientEmailNode.nextSiblingElement("email");
    }
    return emails;
}


PhoneType InterpretationRequestBuilder::toPhoneType(const QString& type)
{
    if (type == "work")
        return PhoneType::Professional;
    if (type == "home")
        return PhoneType::Private;
    if (type == "mobile")
        return PhoneType::Cell;

    return PhoneType::UnknownPhoneType;
}

EmailType InterpretationRequestBuilder::toEmailType(const QString& type)
{
    if (type == "work")
        return EmailType::Professional;
    if (type == "home")
        return EmailType::Private;
    if (type == "personal")
        return EmailType::Private;

    return EmailType::Unknown;
}

} // namespace Rest
} // namespace Gui
} // namespace Tucuxi
