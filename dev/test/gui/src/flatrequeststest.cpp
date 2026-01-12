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


#include <QDebug>
#include <QQuickWindow>
#include <QTest>

#include <Spix/Events/Identifiers.h>
#include <Spix/QtQmlBot.h>
#include <gtest/gtest.h>

#include "admin/src/dal/partialrequest.h"
#include "core/dal/drug/drug.h"
#include "flatrequests/flatrequestfileclient.h"
#include "guitest.h"
#include "guiutils/src/requestscontroller.h"
#include "guiutils/src/controllers/interpretationcontroller.h"
#include "admin/src/dal/interpretation.h"
#include "admin/src/dal/interpretationrequest.h"
#include "core/dal/drugtreatment.h"
#include "core/dal/coremeasure.h"
#include "core/dal/uncastedvalue.h"

extern SpixGTest* srv;

using namespace Tucuxi::Gui::Admin;

const std::string flatString = R"(<?xml version="1.0"?>
<reports>
  <report name="cefepime">
    <details_list>
      <details site="N/A" drug_name="cefepime" time="2025-10-20 00:00:00.000000" unit="date" value="10-11-1980 12:00:00" data="DDN" encounterid="123"/>
      <details site="Sang" drug_name="cefepime" time="2025-10-20 09:00:00.0000000" unit="mg/l" value="19,6" data="Dosage cefepime" encounterid="123"/>
      <details site="Sang" drug_name="cefepime" time="2025-10-21 06:20:00.0000000" unit="asdf" value="20,2" data="Dosage cefepime" encounterid="123"/>
      <details site="Sang" drug_name="cefepime" time="2025-10-22 06:20:00.0000000" unit="mg/l" value="asdf" data="Dosage cefepime" encounterid="123"/>
      <details site="Sang" drug_name="cefepime" time="2025-10-20 08:20:00.0000000" unit="&#xB5;mol/l" value="102" data="Dosage creat" encounterid="123"/>
      <details site="N/A" drug_name="cefepime" time="2025-10-20 08:00:00.0000000" unit="g" value="2" data="dose" encounterid="123"/>
      <details site="N/A" drug_name="cefepime" time="2025-10-20 07:00:00.0000000" unit="min" value="180" data="dur&#xE9;e" encounterid="123"/>
      <details site="N/A" drug_name="cefepime" time="2025-10-11 08:00:00.0000000" unit="kg" value="93.50" data="poids" encounterid="123"/>
      <details site="N/A" drug_name="cefepime" time="2025-10-21 14:29:09.8779075" unit="N/A" value="masculin" data="Sexe" encounterid="123"/>
    </details_list>
  </report>
</reports>)";

TEST(FlatRequestsTest, Test1)
{
    int waitTime1 = 2;
    int waitTimeLong = 6;

    srv->waitPeriod(waitTimeLong);

    auto* client = new Tucuxi::Gui::FlatRequest::FlatRequestFileClient(srv->m_mainWindowController);
    client->setListString(QString::fromStdString(flatString));
    srv->m_mainWindowController->getRequestController()->setClient(client);

    srv->mouseClickIfPathOk("mainWindow/launchView/pendingRequests/mouseArea");
    srv->waitPeriod(waitTimeLong);

    int nbRequests = srv->m_mainWindowController->getRequestController()->nbRequests();

    int requestIndex = 0;

    //ASSERT_GE(srv->m_mainWindowController->getRequestController()->nbRequests(), 2);

    auto request = srv->m_mainWindowController->getRequestController()->getPartialRequest(requestIndex);

    std::cout << "Starting request " << request->requestId().toStdString() << " . Patient "
              << request->patient()->externalId().toStdString() << " . Drug "
              << request->drug()->getSubstanceId().toStdString() << std::endl;

    emit srv->m_mainWindowController->getRequestController()->queryRequestByIdSignal(requestIndex);
    srv->waitPeriod(waitTimeLong * 3);

    //--------------------------------------------------------------------------------------------------------------------

    // Patient tab :

    srv->mouseClickIfPathOk("mainWindow/flowView/patientButton"); // click on patient tab button to validate tab
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    ASSERT_EQ(srv->getCurrentTabIndex(), patientTab);

    //--------------------------------------------------------------------------------------------------------------------

    // Drug tab :

    srv->mouseClickIfPathOk("mainWindow/flowView/drugButton");
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    ASSERT_EQ(srv->getCurrentTabIndex(), drugsTab);

    srv->mouseClickIfPathOk("mainWindow/flowView/drugButton"); // click on drug tab button again to validate tab
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    //--------------------------------------------------------------------------------------------------------------------

    // Dosage tab :

    srv->mouseClickIfPathOk("mainWindow/flowView/dosageButton");
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    ASSERT_EQ(srv->getCurrentTabIndex(), dosagesTab);

    int uncastedIndex = 0; // Acknowledge all existing uncasted items

    while (srv->existsAndVisible(spix::ItemPath("mainWindow/flowView/UncastedItem_" + std::to_string(uncastedIndex)))) {
        srv->mouseClickIfPathOk("mainWindow/flowView/UncastedItem_" + std::to_string(uncastedIndex));
        uncastedIndex++;
        srv->waitPeriod(waitTimeLong);
    }

    srv->mouseClickIfPathOk("mainWindow/flowView/dosageButton");
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    //--------------------------------------------------------------------------------------------------------------------

    // Covariate tab :

    srv->mouseClickIfPathOk("mainWindow/flowView/covariateButton");
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    ASSERT_EQ(srv->getCurrentTabIndex(), covariatesTab);

    srv->mouseClickIfPathOk(
            "mainWindow/flowView/covariateButton"); // clicking once more to validate tab (no change made)
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    //--------------------------------------------------------------------------------------------------------------------

    // Measure tab :

    srv->mouseClickIfPathOk("mainWindow/flowView/measureButton");
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    ASSERT_EQ(srv->getCurrentTabIndex(), measuresTab);

    auto* interpretation = srv->m_mainWindowController->getInterpretationController()->getInterpretation();
    ASSERT_GE(interpretation->getRequest()->getTreatment()->getMeasures()->size(), 3);
    auto* measure = interpretation->getRequest()->getTreatment()->getMeasures()->at(2);
    ASSERT_EQ(measure->getUncastedValues()->size(), 1);

    measure = interpretation->getRequest()->getTreatment()->getMeasures()->at(1);
    ASSERT_EQ(measure->getUncastedValues()->size(), 1);

    srv->mouseClickIfPathOk("mainWindow/flowView/measureButton");
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    //--------------------------------------------------------------------------------------------------------------------

    // Target tab :

    srv->mouseClickIfPathOk("mainWindow/flowView/targetButton");
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    ASSERT_EQ(srv->getCurrentTabIndex(), targetsTab);


    srv->mouseClickIfPathOk("mainWindow/flowView/targetButton");
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    //--------------------------------------------------------------------------------------------------------------------

    // Adjustment tab :

    AdjustmentsData adjustmentsData1;

    srv->mouseClickIfPathOk("mainWindow/flowView/adjustmentButton");
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    ASSERT_EQ(srv->getCurrentTabIndex(), adjustmentsTab);

    srv->addAdjustments(adjustmentsData1);
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    //--------------------------------------------------------------------------------------------------------------------

    // Validation tab :

    srv->waitForSync();

    srv->validateInterpretation();
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    ASSERT_EQ(srv->getCurrentTabIndex(), validationTab);

    //--------------------------------------------------------------------------------------------------------------------

    //Print report :

    srv->mouseClickIfPathOk("mainWindow/flowView/reportButton");
    srv->synchronize();
    srv->waitPeriod(waitTime1);

    srv->printReport("Report_1234_b");
    srv->synchronize();
    srv->waitPeriod(waitTimeLong);

    //--------------------------------------------------------------------------------------------------------------------

    srv->waitPeriod(waitTimeLong * 3);
}
