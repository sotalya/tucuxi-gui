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


#ifndef EPHEMERALDB_H
#define EPHEMERALDB_H

#include <QObject>
#include <QtAlgorithms>

#include "core/utils/errorenums.h"
//#include "../admin/src/dal/clinical.h"
//#include "curve.h"
#include "core/dal/covariate.h"
#include "core/dal/dosage.h"
#include "core/dal/drug/adme.h"
#include "core/dal/drug/doses.h"
#include "core/dal/drug/drug.h"
#include "core/dal/prediction.h"
//#include "../admin/src/dal/email.h"
#include "core/dal/drug/halflife.h"
#include "core/dal/drug/infusions.h"
//#include "../admin/src/dal/institute.h"
#include "core/dal/drug/intervals.h"
//#include "../admin/src/dal/location.h"
#include "core/dal/coremeasure.h"
//#include "../admin/src/dal/measure.h"
#include "core/dal/drug/parameters.h"
//#include "../admin/src/dal/patient.h"
//#include "../admin/src/dal/person.h"
#include "core/dal/percentile.h"
//#include "../admin/src/dal/phone.h"
//#include "../admin/src/dal/practician.h"
#include "admin/src/stdadminrepository.h"
#include "apputils/src/apputilsrepository.h"
#include "core/corerepository.h"
#include "core/dal/drug/doses.h"
#include "core/dal/drug/target.h"
#include "core/dal/drug/translatablestring.h"
#include "core/dal/residual.h"
#include "core/utils/ezutils.h"

// YTA: The methods instanciations should be in a cpp file

#include "core/dal/drugresponseanalysis.h"


class User;
namespace Tucuxi {

using namespace Gui::Core;

template<class T>
class EntityList : public QList<T>
{
    int currentId;

public:
    EntityList()
    {
        currentId = 1;
    }

    Response getById(int id, T& value)
    {
        Response r;
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i)->id() == id) {
                value = this->at(i);
                r.error = NoError;
                r.results.append(value);
                return r;
            }
        }
        r.error = NotFound;
        return r;
    }

    Response getByProperty(const char* propname, QVariant query, T& value)
    {
        Response r;
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i)->property(propname) == query) {
                value = this->at(i);
                r.error = NoError;
                r.results.append(value);
                return r;
            }
        }
        r.error = NotFound;
        return r;
    }

    Response getByName(QString name, T& value)
    {
        Response r;
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i)->getName()->value().toLower() == name.toLower()) {
                value = this->at(i);
                r.error = NoError;
                r.results.append(value);
                return r;
            }
        }
        r.error = NotFound;
        return r;
    }

    Response addEntity(T entity)
    {
        Response r;
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i) == entity) {
                r.error = NoError;
                return r;
            }
        }
        this->append(entity);
        entity->setId(currentId);
        currentId++;
        r.error = NoError;
        return r;
    }

    Response deleteEntity(T& entity)
    {
        Response r;
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i)->id() == entity->id()) {
                this->removeAt(i);
                r.error = NoError;
                return r;
            }
        }
        r.error = NotFound;
        return r;
    }

    Response deleteEntityById(int _id)
    {
        T entity;
        Response r;
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i)->id() == _id) {
                this->removeAt(i);
                r.error = NoError;
                return r;
            }
        }
        r.error = NotFound;
        return r;
    }

    Response getList(QList<T>& list)
    {
        for (int i = 0; i < this->size(); i++) {
            list.append(this->at(i));
        }
        Response r;
        r.error = NoError;
        return r;
    }


    static bool sortDate(const T& s1, const T& s2)
    {
        return s1->date() < s2->date();
    }


    Response getListByDate(QList<T>& list)
    {
        for (int i = 0; i < this->size(); i++) {
            list.append(this->at(i));
        }
        qSort(list.begin(), list.end(), sortDate);

        Response r;
        r.error = NoError;
        return r;
    }


    Response getListByPatient(int _pid, QList<T>& list)
    {
        // YTA: Commented this
        /*
        for(int i=0;i<this->size();i++) {
            if (this->at(i)->patient()->id() == _pid)
                list.append(this->at(i));
        }
        */
        Response r;
        r.error = NoError;

        return r;
    }

    Response getListByAnalysis(int _pid, QList<T>& list)
    {
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i)->getAnalysis()->id() == _pid)
                list.append(this->at(i));
        }
        Response r;
        r.error = NoError;

        return r;
    }

    Response getListByNames(QStringList& _names, QList<T>& list)
    {
        for (int i = 0; i < this->size(); i++) {
            if (_names.contains(this->at(i)->getName()))
                list.append(this->at(i));
        }
        Response r;
        r.error = NoError;

        return r;
    }

    Response getListByPatientAndDrug(int _pid, QString _did, QList<T>& list)
    {
        // YTA: Commented this
        /*
        for(int i=0;i<this->size();i++) {
            if (this->at(i)->patient()->id() == _pid && this->at(i)->drug()->descriptor().id == _did)
                list.append(this->at(i));
        }
        */
        Response r;
        r.error = NoError;
        return r;
    }

    Response getListByPatientAndDrug(int _pid, int _did, QList<T>& list)
    {
        // YTA: Commented this
        /*for(int i=0;i<this->size();i++) {
            if (this->at(i)->patient()->id() == _pid && this->at(i)->drug()->id() == _did)
                list.append(this->at(i));
        }
        */
        Response r;
        r.error = NoError;
        return r;
    }

    Response getListByPatientDate(int _pid, QList<T>& list)
    {
        for (int i = 0; i < this->size(); i++) {
            if (this->at(i)->patientId() == _pid)
                list.append(this->at(i));
        }
        qSort(list.begin(), list.end(), sortDate);

        Response r;
        r.error = NoError;
        return r;
    }

    /*
    Response getListByDrug(int _did,QList<T> &list) {
        for(int i=0;i<this->size();i++) {
            if (this->at(i)->drug()->id() == _did)
                list.append(this->at(i));
        }
        Response r;
        r.error = NoError;

        return r;
    }
*/
};

//! \brief The local database backend plugin
/** \ingroup databaseplugins
  This plugin use SQL to store information in a local SQLite file.
  The database file used is the one given in the URL part in connect().
  If no database is given (empty url), the default one is used (in the plugins data directory).

  \section sqlite SQLite
    SQLite is a software library that implements a self-contained, serverless, zero-configuration, transactional SQL database engine.
    SQLite is the most widely deployed SQL database engine in the world.
    The source code for SQLite is in the public domain.

    Website : http://www.sqlite.org/

  */

class EphemeralDB :
    public QObject,
    public CoreRepository,
    public AppUtilsRepository,
    public Tucuxi::Gui::Admin::StdAdminDbInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "ch.heig-vd.ezechiel.ephemeralDBInterface/0.1")
    Q_INTERFACES(AppUtilsRepository Tucuxi::Gui::Admin::StdAdminDbInterface)
    Q_INTERFACES(Tucuxi::Gui::Core::CoreRepository)
public:
    EphemeralDB()
    {
        _id = "ch.heig-vd.ezechiel.ephemeraldb";
        //    init(CORE->instance());
    }

    //If not already done, close the database
    ~EphemeralDB() override = default;

    //EphemeralDB();
    //~EphemeralDB();

    //void visit(CurveManager &cm) {}

    Descriptor getDescriptor() override
    {
        return descriptor();
    }
    Descriptor descriptor();
    [[nodiscard]] QString databaseName() const;

    bool init(Gui::Core::Core* core);

    bool tryRequest(const Response&, const QString&, QString&) override
    {
        return false;
    }

    QString errorString() override;
    bool connect(DBAccount& account) override;
    bool disconnect() override;

    void needs(bool& url, bool& parent, bool& password) override;

    Response getUser(int, User&) override
    {
        return Response();
    }
    Response getUserKey(const QString&, QString&) override
    {
        return Response();
    }
    Response setUserKey(QString, const QString&) override
    {
        return Response();
    }
    Response getUser(const QString&, User&) override
    {
        return Response();
    }
    Response getUsersList(QList<User>&) override
    {
        return Response();
    }
    Response setUser(const User&) override
    {
        return Response();
    }
    Response deleteUser(QString) override
    {
        return Response();
    }
    Response isEncrypted(bool)
    {
        return Response();
    }

    // Concenience ////////////////////////////////////////////////////////////////////////////////////

    Response getPatientFromId(const int& _id, SharedPatient& _p) override;

    Response getCorePatient(const int& _id, CorePatient* corepatient) override
    {
        SharedPatient _p = nullptr;
        Response r = patients.getById(_id, _p);
        if (r.error == NoError) {
            corepatient = static_cast<CorePatient*>(_p);
        }
        return r;
    }

    Response setPatient(SharedPatient& _p) override;
    Response getPatientsList(QList<SharedPatient>& _in) override;
    Response deletePatient(SharedPatient& _p) override;
    Response getPracticianFromId(const int& _id, SharedPractician& _p) override;
    Response setPractician(SharedPractician& _p) override;
    Response getPracticiansList(QList<SharedPractician>& _in) override;
    Response deletePractician(SharedPractician& _p);
    Response deletePractician(const int& _id) override;
    Response getInstituteFromId(const int& _id, SharedInstitute& _p) override;
    Response setInstitute(SharedInstitute& _p) override;
    Response getInstitutesList(QList<SharedInstitute>& _in) override;
    Response deleteInstitute(SharedInstitute& _p);
    Response deleteInstitute(const int& _id) override;

    Response getCoreMeasure(const int& _id, CoreMeasure* _m) override
    {
        return coremeasures.getById(_id, _m);
    }

    Response setCoreMeasure(CoreMeasure* _cm) override
    {
        return coremeasures.addEntity(_cm);
    }

    Response deleteCoreMeasure(const int& _id) override
    {
        return coremeasures.deleteEntityById(_id);
    }

    Response deleteCoreMeasure(CoreMeasure* _cm) override
    {
        return coremeasures.deleteEntity(_cm);
    }

    Response getCoreMeasuresList(QList<CoreMeasure*>& _cm) override
    {
        return coremeasures.getList(_cm);
    }

    Response getCoreMeasuresFromPatientAndDrug(
            const int& _id, const QString& _drugid, QList<CoreMeasure*>& _in) override
    {
        //FIX!!!
        Response r;
        r.error = NoError;
        return r;
    }

    Response getCoreMeasuresFromPatientAndDrug(const int& _id, const int& _drugid, QList<CoreMeasure*>& _in) override
    {
        _in.clear();
        QList<Tucuxi::Gui::Admin::Measure*> _measures;
        Response r = measures.getListByPatientAndDrug(_id, _drugid, _measures);
        if (r.error != NoError) {
            //throw
        }
        foreach (Tucuxi::Gui::Admin::Measure* _m, _measures) {
            _in.append(static_cast<CoreMeasure*>(_m));
        }

        return r;
    }

    Response getCoreMeasuresByDate(const int& _id, QList<CoreMeasure*>& _in) override
    {
        //FIX!!!
        Response r;
        r.error = NoError;
        return r;
    }

    Response getClinicalFromId(const int& _id, Tucuxi::Gui::Admin::Clinical* _p) override;
    Response setClinical(Tucuxi::Gui::Admin::Clinical* _p) override;
    Response getClinicalsList(QList<Tucuxi::Gui::Admin::Clinical*>& _in) override;
    Response getClinicalsByDate(const int& _id, QList<Tucuxi::Gui::Admin::Clinical*>& _in) override;
    Response deleteClinical(Tucuxi::Gui::Admin::Clinical* _p) override;
    Response deleteClinical(const int& _id) override;

    Response getPartialRequestFromId(const int& _id, Tucuxi::Gui::Admin::PartialRequest* _p) override;
    Response getPartialRequestFromRequestId(QString& _id, Tucuxi::Gui::Admin::PartialRequest*& _p) override;
    Response setPartialRequest(Tucuxi::Gui::Admin::PartialRequest* _p) override;
    Response getPartialRequestsList(QList<Tucuxi::Gui::Admin::PartialRequest*>& _in) override;
    Response getPartialRequestsByDate(const int& _id, QList<Tucuxi::Gui::Admin::PartialRequest*>& _in) override;
    Response deletePartialRequest(Tucuxi::Gui::Admin::PartialRequest* _p) override;
    Response deletePartialRequest(const int& _id) override;

    Response getPatientVariateFromId(const int& _id, PatientVariate* _p) override;
    Response setPatientVariate(PatientVariate* _p) override;
    Response setPatientVariate(const int& _pid, PatientVariate* _p) override;
    Response getPatientVariatesList(QList<PatientVariate*>& _in) override;
    Response getPatientVariatesofPatient(const int& _id, QList<PatientVariate*>& _in) override
    {
        _in.clear();
        return patientVariates.getListByPatient(_id, _in);
    }

    Response getPatientVariatesOfNames(const int& _id, QStringList& _names, QList<PatientVariate*>& _in) override
    {
        _in.clear();
        Response r = patientVariates.getListByPatient(_id, _in);
        if (r.error != NoError) {
            return r;
        }
        return patientVariates.getListByNames(_names, _in);
    }

    Response getPatientVariatesByDate(const int& _id, QList<PatientVariate*>& _in) override;
    Response deletePatientVariate(PatientVariate* _p) override;
    Response deletePatientVariate(const int& _id) override;
    Response getDrugVariateFromId(const int& _id, DrugVariate* _p) override;
    Response setDrugVariate(DrugVariate* _in) override;
    Response setDrugVariate(const int& _id, DrugVariate* _in) override;
    Response getDrugVariatesOfDrug(const int& _id, QList<DrugVariate*>& _in) override
    {
        _in.clear();
        // YTA: Check if that's not used somewhere
        Response r;
        return r;
        //return drugVariates.getListByDrug(_id, _in);
    }
    Response getDrugVariatesList(QList<DrugVariate*>& _in) override;
    Response getDrugVariatesByDate(const int& _id, QList<DrugVariate*>& _in) override;
    Response deleteDrugVariate(DrugVariate* _p) override;
    Response deleteDrugVariate(const int& _id) override;
    Response getPredictionFromId(const int& _id, Prediction* _p) override;
    Response setPrediction(Prediction* _p) override;
    Response getPredictionsList(QList<Prediction*>& _in) override;
    Response getPredictionsList(const int& pid, QList<Prediction*>& _in) override;
    Response getPredictionsList(QList<int>& _in, QStringList& _slist) override;
    Response getPredictionsList(QList<int>& _in, const ident& _id, const QString& _drugid) override;
    Response getPredictionsList(QList<Prediction*>& _in, const ident& _id, const QString& _drugid) override;
    Response deletePrediction(Prediction* _p) override;
    Response deletePrediction(const int& _id) override;
    Response getDosageFromId(const int& _id, Dosage*& _p) override;
    Response setDosage(Dosage*& _p) override;
    Response getDosagesList(DosageHistory* _in) override;
    //Response getDosagesOfPatientAndDrug(const int &_pid, const int &_did, DosageHistory* _in);
    //Response getDosagesTakenOfPatientAndDrug(const int &_pid, const int &_did, DosageHistory* _in);
    //Response getDosagesTakenOfPatientAndDrugAndOfPrediction(const int &_predid, const int &_patid, const int &_drugid, DosageHistory* _in);
    //Response getDosagesOfPred(const int &_prid, DosageHistory* _in);
    Response getDosagesByDate(const int& _id, DosageHistory* _in) override;
    Response deleteDosage(Dosage*& _p) override;
    Response deleteDosage(const int& _id) override;
    Response getValidDosesOfDrug(const int& _prid, ValidDoses* _in) override;
    Response getValidIntervalsOfDrug(const int& _prid, ValidIntervals* _in) override;
    Response getValidInfusionsOfDrug(const int& _prid, ValidInfusions* _in) override;
    Response getDrugFromId(const int& _id, DrugModel* _p) override;
    Response getDrugOfName(const QString& _name, DrugModel*& _p) override
    {
        return drugs.getByName(_name, _p);
    }

    Response getActiveSubstanceOfId(const QString& id, ActiveSubstance*& _p) override
    {
        Response r;
        foreach (DrugModel* model, drugs) {
            if (model->getActiveSubstance()->getSubstanceId().compare(id) == 0) {
                _p = model->getActiveSubstance();
                r.error = NoError;
            }
        }
        return r;
    }

    Response getDrugOfDrugId(const QString& _id, DrugModel*& _p) override
    {
        return drugs.getByProperty("drugId", QVariant::fromValue(_id), _p);
    }

    Response setDrug(DrugModel* _p) override;
    Response getDrugsList(QList<DrugModel*>& _in) override;
    Response deleteDrug(DrugModel* _p) override;
    Response setValidDoses(const int& _id, ValidDoses* _in) override;
    Response setValidInfusions(const int& _id, ValidInfusions* _in) override;
    Response setValidIntervals(const int& _id, ValidIntervals* _in) override;
    Response getEmailFromId(const int& _id, Tucuxi::Gui::Admin::Email* _p);
    Response setEmail(Tucuxi::Gui::Admin::Email* _p);
    Response getEmailsList(QList<Tucuxi::Gui::Admin::Email*>& _in);
    Response deleteEmail(Tucuxi::Gui::Admin::Email* _p);
    Response getMeasureFromId(const int& _id, Tucuxi::Gui::Admin::Measure* _p) override;
    Response setMeasure(Tucuxi::Gui::Admin::Measure* _p) override;
    Response setMeasure(const int& _pid, Tucuxi::Gui::Admin::Measure* _p) override;
    Response getMeasuresList(QList<Tucuxi::Gui::Admin::Measure*>& _in) override;
    Response deleteMeasure(Tucuxi::Gui::Admin::Measure* _p) override;
    Response deleteMeasure(const int& _id) override;
    Response getMeasuresByDate(const int& _id, QList<Tucuxi::Gui::Admin::Measure*>& _in) override;
    Response getMeasuresFromPatientAndDrug(
            const int& _id, const QString& _drugid, QList<Tucuxi::Gui::Admin::Measure*>& _in) override;
    Response getMeasuresFromPatientAndDrug(
            const int& _id, const int& _drugid, QList<Tucuxi::Gui::Admin::Measure*>& _in) override;
    Response getOperationFromId(const int& _id, Operation* _p) override;
    Response setOperation(Operation* _p) override;
    Response getOperationsList(QList<Operation*>& _in) override;
    Response deleteOperation(Operation* _p) override;
    Response getDrugResponseAnalysisFromId(const int& _id, DrugResponseAnalysis*& _resp) override
    {
        return drugResponseAnalyses.getById(_id, _resp);
    }

    Response setDrugResponseAnalysis(DrugResponseAnalysis* _p) override
    {
        return drugResponseAnalyses.addEntity(_p);
    }

    Response getDrugResponseAnalysissList(QList<DrugResponseAnalysis*>& _in)
    {
        return drugResponseAnalyses.getList(_in);
    }

    Response deleteDrugResponseAnalysis(DrugResponseAnalysis* _p)
    {
        return drugResponseAnalyses.deleteEntity(_p);
    }

    Response getParameterFromId(const int& _id, SharedParameter& _p) override;
    Response setParameter(SharedParameter& _p) override;
    Response getParametersList(QList<SharedParameter>& _in) override;
    Response deleteParameter(SharedParameter& _p) override;
    Response getPhoneFromId(const int& _id, SharedPhone& _p);
    Response setPhone(SharedPhone& _p);
    Response getPhonesList(QList<SharedPhone>& _in);
    Response deletePhone(SharedPhone& _p);
    Response getTargetFromId(const int& _id, Target* _p) override;
    Response setTarget(Target* _p) override;
    Response getTargetsList(QList<Target*>& _in) override;
    Response getTargetsOfDrug(const int& did, TargetList* _in) override
    {
        // YTA : To be checked
        return Response();
        //    return targets.getListByDrug(did, *_in);
    }

    Response deleteTarget(Target* _p) override;
    Response getLocationFromId(const int& _id, Tucuxi::Gui::Admin::Location* _p) override;
    Response setLocation(Tucuxi::Gui::Admin::Location* _p) override;
    Response getLocationsList(QList<Tucuxi::Gui::Admin::Location*>& _in) override;
    Response deleteLocation(const int& _id) override;
    Response deleteLocation(Tucuxi::Gui::Admin::Location* _p);
    // Encryption /////////////////////////////////////////////////////////////////////////////////////

    Response isEncrypted(const bool& encrypted) override;
    Response setEncrypted(const bool& encrypted) override;
    Response encryptDatabase(const bool& encrypt) override;

    // Utils //////////////////////////////////////////////////////////////////////////////////////////

    //Enable the foreign key support for SQLite
    bool enableFkSupport();
    int findOrCreate(const QString& id, const QString& table);
    //Response queryError(/*const QSqlQuery &query*/) const;
    [[nodiscard]] Response databaseError(/*const QSqlDatabase &database,*/ const QString& message) const;

private:
    //The encrypted status enum
    enum Encryption
    {
        Encrypted,
        Clear,
        Unknown
    };

    //Functions that help with the transactions
    Response startTransaction(const QString& id);
    Response rollbackTransaction(const QString& id);
    Response commitTransaction(const QString& id);

    //Functions that check if an ID already exists
    bool exists(const QString& table, const QString& pk, const QString& value);
    bool exists(const QString& table, const QString& pk, int value);

    //Functions that encrypt or decrypt whole tables
    Response encryptPersons(bool encrypt);
    Response encryptPatients(bool encrypt);
    Response encryptPracticians(bool encrypt);
    Response encryptLocations(bool encrypt);
    Response encryptInstitutes(bool encrypt);
    Response encryptReports(bool encrypt);
    Response encryptCovariates(bool encrypt);
    Response encryptClinicals(bool encrypt);
    Response encryptMeasures(bool encrypt);
    Response encryptCurves(bool encrypt);
    Response encryptDosages(bool encrypt);

    //The database connexion
    //    QSqlDatabase _db;

    //The database ID
    QString _id;

    //The encryption status
    Encryption _encryption{Unknown};

    //The transaction ID
    QString _transactionId;

private:
    EntityList<SharedPractician> practicians;
    EntityList<SharedPatient> patients;
    EntityList<PatientVariate*> patientVariates;
    EntityList<DrugVariate*> drugVariates;
    //    EntityList<SharedCurve> curves;
    EntityList<Prediction*> predictions;
    EntityList<Dosage*> dosages;
    EntityList<DrugModel*> drugs;
    EntityList<ValidDose*> validDoses;
    EntityList<ValidInterval*> validIntervals;
    EntityList<ValidInfusion*> validInfusions;
    EntityList<Tucuxi::Gui::Admin::Email*> emails;
    EntityList<Tucuxi::Gui::Admin::Measure*> measures;
    EntityList<CoreMeasure*> coremeasures;
    EntityList<Operation*> operations;
    EntityList<SharedParameter> parameters;
    EntityList<SharedPhone> phones;
    EntityList<Target*> targets;
    EntityList<DosageHistory*> dosageHistories;
    EntityList<Tucuxi::Gui::Admin::Location*> locations;
    EntityList<SharedInstitute> institutes;
    EntityList<Tucuxi::Gui::Admin::Clinical*> clinicals;
    EntityList<DrugResponseAnalysis*> drugResponseAnalyses;
    EntityList<Tucuxi::Gui::Admin::PartialRequest*> partialrequests;
};

} // namespace Tucuxi

#endif // EPHEMERALDB_H
