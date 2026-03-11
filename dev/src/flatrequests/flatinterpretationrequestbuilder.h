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

/// \brief Builds an InterpretationRequest from a flat XML document
///
/// Parses a flat XML report (typically imported from a hospital database)
/// containing patient data, dosages, measures, and covariates, and constructs
/// a fully populated InterpretationRequest suitable for Tucuxi's prediction engine.
///
/// The build process includes:
/// - Extracting patient identity and demographics (sex, birth date)
/// - Creating dosages from dose entries and flow rate entries
/// - Detecting and splitting overlapping dosages into non-overlapping segments
/// - Computing dosage intervals and end dates from consecutive dosage times
/// - Optionally grouping consecutive identical dosages
/// - Parsing drug concentration measures with validation
/// - Extracting covariates (body weight, creatinine)
class FlatInterpretationRequestBuilder
{

public:
    /// \param content The XML document containing a single report element with patient details
    explicit FlatInterpretationRequestBuilder(const QDomDocument& content);
    ~FlatInterpretationRequestBuilder();

    /// Builds and returns a complete InterpretationRequest from the XML content
    /// \return A fully populated InterpretationRequest owned by the caller
    Tucuxi::Gui::Admin::InterpretationRequest* buildInterpretationRequest();

private:
    QDomDocument content;       ///< The source XML document
    QDomElement reportNode;     ///< The root element of the report

    FlatrequestNameTranslator* nameTranslator;  ///< Translator for XML field names to internal identifiers

    /// Comparator for sorting dosages by applied date (ascending)
    /// \param a First dosage to compare
    /// \param b Second dosage to compare
    /// \return true if \p a was applied before \p b
    static bool compareDosageAppliedDate(const Tucuxi::Gui::Core::Dosage* a, const Tucuxi::Gui::Core::Dosage* b);

    /// Comparator for sorting measures by moment date (ascending)
    /// \param a First measure to compare
    /// \param b Second measure to compare
    /// \return true if \p a occurred before \p b
    static bool compareMeasureMoment(const Tucuxi::Gui::Core::CoreMeasure* a, const Tucuxi::Gui::Core::CoreMeasure* b);

    /// Searches sibling elements after \p currentElement for a duration entry
    /// \param currentElement The XML element from which to start searching
    /// \return The duration found, or an empty Duration if none exists
    Tucuxi::Gui::Core::Duration findDuration(const QDomElement& currentElement);

    /// Attaches uncasted warnings for a dosage interval (interval value, from/to dates)
    /// Used when the computed interval is zero or negative
    /// \param dosage The dosage to attach warnings to
    /// \param interval_sec The computed interval in seconds (typically <= 0)
    void createUncastedIntervalValue(Tucuxi::Gui::Core::Dosage* dosage, int interval_sec);

    /// Attaches a single uncasted warning value to a dosage
    /// \param dosage The dosage to attach the warning to
    /// \param field The field name for the uncasted value (e.g. "Dose", "Infusion")
    /// \param text The display text for the warning
    /// \param comment An explanatory comment for the user
    void createUncastedDosageValue(Tucuxi::Gui::Core::Dosage* dosage, const QString& field, const QString& text,
                                   const QString& comment);

    /// Creates a patient covariate from an XML element and appends it to the list
    /// \param element The XML element containing the covariate data
    /// \param covariateId Internal covariate identifier (e.g. "bodyweight", "creatinine")
    /// \param defaultUnit Unit to use if none is specified in the XML
    /// \param covariates The list to append the new covariate to
    void createCovariate(
            const QDomElement& element, const QString& covariateId, const QString& defaultUnit,
            Tucuxi::Gui::Core::PatientVariateList* covariates);

    /// Creates a drug concentration measure from an XML element and appends it to the list
    /// Handles value parsing, unit validation, and creates uncasted values on errors
    /// \param element The XML element containing the measure data
    /// \param activeSubstanceId The identifier of the active substance being measured
    /// \param measures The list to append the new measure to
    void createMeasure(
            const QDomElement& element, const QString& activeSubstanceId,
            Tucuxi::Gui::Core::CoreMeasureList* measures);

    /// Creates a dosage from a flow rate XML element (intravenous drip)
    /// \param element The XML element containing the flow rate data
    /// \param dosages The dosage history to append the new dosage to
    void createFlowRateDosage(
            const QDomElement& element, Tucuxi::Gui::Core::DosageHistory* dosages);

    /// Creates a dosage from a dose XML element, determining oral vs infusion route
    /// \param element The XML element containing the dose data
    /// \param firstElement The first detail element, used to search for an associated duration
    /// \param dosages The dosage history to append the new dosage to
    void createDosage(
            const QDomElement& element, const QDomElement& firstElement,
            Tucuxi::Gui::Core::DosageHistory* dosages);

    /// Detects temporally overlapping dosages and splits them into non-overlapping segments
    /// Overlapping portions have their quantities summed
    /// \param dosages The dosage history to process in place
    void splitOverlappingDosage(Tucuxi::Gui::Core::DosageHistory* dosages);

    /// Computes end dates and intervals for each dosage based on the next dosage's start time
    /// \param dosages The dosage history to process in place
    void setDosageEndDateInterval(Tucuxi::Gui::Core::DosageHistory* dosages);

    /// Groups consecutive dosages that share the same quantity, interval, and infusion time
    /// \param dosages The dosage history to process in place
    void groupDosage(Tucuxi::Gui::Core::DosageHistory* dosages);
};

} // namespace FlatRequest
} // namespace Gui
} // namespace Tucuxi


#endif // FLATINTERPRETATIONREQUESTBUILDER_H
