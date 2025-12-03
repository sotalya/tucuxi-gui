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


#ifndef PREDICTIONSPECCOPIER_H
#define PREDICTIONSPECCOPIER_H


#include <QObject>

namespace Tucuxi {
namespace Gui {
namespace Core {

class PredictionSpec;
class DrugResponseAnalysis;
class DrugTreatment;
class PatientVariateList;
class DosageHistory;
class PatientVariate;
class OperableAmount;
class IdentifiableAmount;
class OperationList;
class Operation;
class Dosage;
class Admin;
class DMAdmin;
class DrugModel;
class ADME;
class AdminList;
class DMAdminList;
class DrugVariateList;
class DrugVariate;
class Concentrations;
class ValidDoses;
class ValidDose;
class ErrorModel;
class Halflife;
class ValidInfusions;
class ValidInfusion;
class ValidIntervals;
class ValidInterval;
class TargetList;
class Target;
class CorePatient;
class CoreMeasureList;
class CoreMeasure;
class TargetMethod;
class ParameterSet;
class Parameters;
class Parameter;
class Bsv;
class ActiveSubstance;
class StandardTreatment;
} // namespace Core
} // namespace Gui
} // namespace Tucuxi

namespace Tucuxi {
namespace Gui {
namespace GuiUtils {

class PredictionSpecCopier
{
public:
    PredictionSpecCopier();

    Tucuxi::Gui::Core::PredictionSpec* copy(Tucuxi::Gui::Core::PredictionSpec* spec, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DrugResponseAnalysis* copy(
            Tucuxi::Gui::Core::DrugResponseAnalysis* analysis, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DrugTreatment* copy(Tucuxi::Gui::Core::DrugTreatment* treatment, QObject* parent = nullptr);
    Tucuxi::Gui::Core::PatientVariateList* copy(Tucuxi::Gui::Core::PatientVariateList* list, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DosageHistory* copy(Tucuxi::Gui::Core::DosageHistory* history, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Dosage* copy(Tucuxi::Gui::Core::Dosage* dosage, QObject* parent = nullptr);
    Tucuxi::Gui::Core::PatientVariate* copy(Tucuxi::Gui::Core::PatientVariate* variate, QObject* parent = nullptr);
    Tucuxi::Gui::Core::OperableAmount* copy(Tucuxi::Gui::Core::OperableAmount* amount, QObject* parent = nullptr);
    Tucuxi::Gui::Core::IdentifiableAmount* copy(
            Tucuxi::Gui::Core::IdentifiableAmount* amount, QObject* parent = nullptr);
    Tucuxi::Gui::Core::OperationList* copy(Tucuxi::Gui::Core::OperationList* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Operation* copy(Tucuxi::Gui::Core::Operation* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Admin* copy(Tucuxi::Gui::Core::Admin* admin, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DMAdmin* copy(Tucuxi::Gui::Core::DMAdmin* admin, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DrugModel* copy(Tucuxi::Gui::Core::DrugModel* drug, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ADME* copy(Tucuxi::Gui::Core::ADME* adme, QObject* parent = nullptr);
    Tucuxi::Gui::Core::AdminList* copy(Tucuxi::Gui::Core::AdminList* history, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DMAdminList* copy(Tucuxi::Gui::Core::DMAdminList* history, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DrugVariateList* copy(Tucuxi::Gui::Core::DrugVariateList* list, QObject* parent = nullptr);
    Tucuxi::Gui::Core::DrugVariate* copy(Tucuxi::Gui::Core::DrugVariate* variate, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Concentrations* copy(
            Tucuxi::Gui::Core::Concentrations* concentrations, QObject* parent = nullptr);
    Tucuxi::Gui::Core::StandardTreatment* copy(
            Tucuxi::Gui::Core::StandardTreatment* treatment, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ValidDoses* copy(Tucuxi::Gui::Core::ValidDoses* list, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ValidDose* copy(Tucuxi::Gui::Core::ValidDose* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ErrorModel* copy(Tucuxi::Gui::Core::ErrorModel* model, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Halflife* copy(Tucuxi::Gui::Core::Halflife* halflife, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ValidInfusion* copy(Tucuxi::Gui::Core::ValidInfusion* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ValidInfusions* copy(Tucuxi::Gui::Core::ValidInfusions* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ValidInterval* copy(Tucuxi::Gui::Core::ValidInterval* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ValidIntervals* copy(Tucuxi::Gui::Core::ValidIntervals* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::TargetList* copy(Tucuxi::Gui::Core::TargetList* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Target* copy(Tucuxi::Gui::Core::Target* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::CorePatient* copy(Tucuxi::Gui::Core::CorePatient* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::CoreMeasureList* copy(Tucuxi::Gui::Core::CoreMeasureList* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::CoreMeasure* copy(Tucuxi::Gui::Core::CoreMeasure* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::TargetMethod* copy(Tucuxi::Gui::Core::TargetMethod* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ParameterSet* copy(Tucuxi::Gui::Core::ParameterSet* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Parameters* copy(Tucuxi::Gui::Core::Parameters* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Parameter* copy(Tucuxi::Gui::Core::Parameter* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::Bsv* copy(Tucuxi::Gui::Core::Bsv* source, QObject* parent = nullptr);
    Tucuxi::Gui::Core::ActiveSubstance* copy(Tucuxi::Gui::Core::ActiveSubstance* source, QObject* parent = nullptr);
};

} // namespace GuiUtils
} // namespace Gui
} // namespace Tucuxi

#endif // PREDICTIONSPECCOPIER_H
