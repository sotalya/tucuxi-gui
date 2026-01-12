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

#include <QCoreApplication>
#include <QDir>
#include <QProcess>
#include <QSettings>
#include <qmessagebox.h>

#include "flatrequestfileclient.h"

#include "flatrequestparameters.h"
// #include "LoginDialog.h"

using namespace Tucuxi::Gui::FlatRequest;

FlatRequestFileClient::FlatRequestFileClient(QObject* parent) : FlatRequestsClientProcessing(parent) {}

FlatRequestFileClient::~FlatRequestFileClient() = default;

void FlatRequestFileClient::constructFileFromDB()
{
    QProcess process;
    QString username;
    QString password;

    // Currently deactivated, can be use if we need a login
#if 0
    LoginDialog dialog;
    if (dialog.exec() == QDialog::Accepted) {
        username = dialog.getUsername();
        password = dialog.getPassword();
    }
#endif

    QString configFilename = QCoreApplication::applicationDirPath() + "/flatrequest.ini";

    // Display a warning and return if config file don't exist
    if (!QFile::exists(configFilename)) {
        QMessageBox::warning(
                nullptr,
                "Error while loading configuration file",
                "The flatrequest .ini configuration file could not be loaded");
        return;
    }

    QSettings settings(configFilename, QSettings::IniFormat);

    QString drugsString = settings.value("Settings/drugs_query", "").toString();

    // Split the string into a QStringList, skip if there is empty elements
    QStringList drugsList = drugsString.split(",", Qt::SkipEmptyParts);

    // Put the drug in correct parameter format
    QString drugsParameter = drugsList.join(",");

    QString pythonCommand = "dbConnect.exe -o import.xml -d " + drugsParameter + " -u " + username + " -p " + password;
    // QString pythonCommand = "python main.py -r -o import.xml -d cefepime -u " + username + " -p " + password;

    process.startCommand(pythonCommand);
    process.waitForFinished();

    QTextStream informer(stdout);

    informer << "Python script output: " << process.readAllStandardOutput();
    informer << Qt::endl;
    informer.flush();

    m_listFileName = "import.xml";
}

void FlatRequestFileClient::setListFile(const QString& fileName)
{
    m_listFileName = fileName;
}

void FlatRequestFileClient::setListString(const QString& listString)
{
    m_listString = listString;
}

void FlatRequestFileClient::queryList(QDateTime from, QDateTime to, bool state)
{
    FlatRequestParameters* flatRequestParam = FlatRequestParameters::getInstance();

    // If no file is already set then construct a file from a DB request
    if (m_listFileName.isEmpty() && m_listString.isEmpty()) {
        constructFileFromDB();
    }

    QString list;
    QString controlId;

    // We go through a real file
    if (!m_listFileName.isEmpty()) {

        QFile source(m_listFileName);
        if (!source.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::warning(nullptr, "Error while loading file", "The xml file could not be loaded");
            return;
        }

        source.seek(0);
        list = QString(source.readAll());
    }
    else if (!m_listString.isEmpty()) {
        list = m_listString;
    }
    else {
        // Something strange here
    }
    analyzeList(list, controlId);
}

void FlatRequestFileClient::queryRequest(const QString& requestId, const QString& patientId, const QString& drugId)
{
    QDomDocument doc;

    QFile reqFile(m_listFileName);
    if (!m_listFileName.isEmpty()) {
        if (!reqFile.open(QFile::ReadOnly)) {
            return;
        }

        if (!doc.setContent(&reqFile)) {
            return;
        }
    }
    else if (!m_listString.isEmpty()) {
        if (!doc.setContent(m_listString)) {
            return;
        }
    }
    else {
        // Something strange here
    }
    QDomDocument filtredDoc;

    FlatRequestParameters* flatRequestParam = FlatRequestParameters::getInstance();

    QDomElement reportElement = doc.documentElement().firstChildElement(flatRequestParam->reportNameXml());
    QString reportName;

    //Find the correct report for the selected drugId
    while (!reportElement.isNull()) {
        reportName = reportElement.attribute(flatRequestParam->fullDataNameXml());
        if (reportName == drugId) {
            break;
        }

        reportElement = reportElement.nextSiblingElement(flatRequestParam->reportNameXml());
    }

    QDomElement detailCollectionElement = reportElement.firstChildElement(flatRequestParam->detailsListNameXml());

    QDomElement detailElement = detailCollectionElement.firstChildElement(flatRequestParam->detailsNameXml());

    // Construct a filtred xml doc containing only the seleted patient, by using patienId as criteria
    QDomElement filtredRootElement = filtredDoc.createElement(flatRequestParam->reportNameXml());
    filtredRootElement.setAttribute(flatRequestParam->fullDataNameXml(), reportName);
    filtredDoc.appendChild(filtredRootElement);

    QDomElement filtredTabElement = filtredRootElement;

    QDomElement filtredDetailCollectionElement = filtredDoc.createElement(flatRequestParam->detailsListNameXml());
    filtredTabElement.appendChild(filtredDetailCollectionElement);

    // Take only details element with the selected encounterid (=patientId)
    while (!detailElement.isNull()) {
        if (detailElement.attribute(flatRequestParam->encounteridNameXml()) == patientId) {
            filtredDetailCollectionElement.appendChild(detailElement.cloneNode());
        }

        detailElement = detailElement.nextSiblingElement(flatRequestParam->detailsNameXml());
    }

    QTextStream informer(stdout);

    //Print the imported XML
    informer << filtredDoc.toString();
    informer << Qt::endl;
    informer.flush();

    analyzeRequest(filtredDoc.toString());
}
