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


#ifndef FLATINTERPRETATIONREQUESTBUILDER_H
#define FLATINTERPRETATIONREQUESTBUILDER_H


#include <QDomDocument>

#include "admin/src/dal/interpretationrequest.h"
#include "core/dal/dosage.h"
#include "flatrequestnametranslator.h"
#include "flatrequestparameters.h"


namespace Tucuxi {
namespace Gui {

namespace Core {
class CoreMeasure;
class PatientVariate;
class PatientVariateList;
class CoreMeasureList;
} // Core

namespace Admin {
class Measure;
} // Admin

namespace FlatRequest {

class FlatInterpretationRequestBuilder
{

public:
    //    explicit InterpretationRequestBuilder(const MessageContent &content);
    explicit FlatInterpretationRequestBuilder(const QDomDocument& content);
    ~FlatInterpretationRequestBuilder();

    Tucuxi::Gui::Admin::InterpretationRequest* buildInterpretationRequest();

private:
    //    MessageContent content;
    QDomDocument content;
    QDomElement reportNode;

    FlatRequestParameters* flatRequestParameters;
    FlatrequestNameTranslator* nameTranslator;

    static bool compareDosageAppliedDate(const Tucuxi::Gui::Core::Dosage* a, const Tucuxi::Gui::Core::Dosage* b);
    static bool compareMeasureMoment(const Tucuxi::Gui::Core::CoreMeasure* a, const Tucuxi::Gui::Core::CoreMeasure* b);
    Tucuxi::Gui::Core::Duration findDuration(const QDomElement& currentElement);
    void createUncastedIntervalValue(Tucuxi::Gui::Core::Dosage* dosage, int interval_sec);
    void createUncastedDosageValue(Tucuxi::Gui::Core::Dosage* dosage, const QString& field, const QString& text, const QString& comment);
    void createCovariate(
            const QDomElement& element, const QString& covariateId, const QString& defaultUnit,
            Tucuxi::Gui::Core::PatientVariateList* covariates);
    void createMeasure(
            const QDomElement& element, const QString& activeSubstanceId,
            Tucuxi::Gui::Core::CoreMeasureList* measures);
    void createFlowRateDosage(
            const QDomElement& element, Tucuxi::Gui::Core::DosageHistory* dosages);
    void createDosage(
            const QDomElement& element, const QDomElement& firstElement,
            Tucuxi::Gui::Core::DosageHistory* dosages);
    void splitOverlappingDosage(Tucuxi::Gui::Core::DosageHistory* dosages);
    void setDosageEndDateInterval(Tucuxi::Gui::Core::DosageHistory* dosages);
    void groupDosage(Tucuxi::Gui::Core::DosageHistory* dosages);
};

} // namespace FlatRequest
} // namespace Gui
} // namespace Tucuxi


#endif // FLATINTERPRETATIONREQUESTBUILDER_H
