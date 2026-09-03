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
#include <QFile>
#include <QProcess>
#include <QSettings>
#include <qmessagebox.h>

#include "flatrequestfileclient.h"

#include "flatrequestxmlnames.h"

#ifdef TUCU_LOGINGDIALOG
#include "LoginDialog.h"
#endif // TUCU_LOGINGDIALOG

namespace Tucuxi {
namespace Gui {
namespace FlatRequest {

FlatRequestFileClient::FlatRequestFileClient(QObject* parent) : FlatRequestsClientProcessing(parent) {}

FlatRequestFileClient::~FlatRequestFileClient() = default;

void FlatRequestFileClient::constructFileFromDB()
{
    QProcess process;
    QString username;
    QString password;

    // Currently deactivated, can be use if we need a login
#ifdef TUCU_LOGINGDIALOG
    LoginDialog dialog;
    if (dialog.exec() == QDialog::Accepted) {
        username = dialog.getUsername();
        password = dialog.getPassword();
    }
#endif // TUCU_LOGINGDIALOG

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

    QStringList arguments;
    arguments << "-o" << "import.xml"
              << "-d" << drugsParameter;
    if (!username.isEmpty() && !password.isEmpty()) {
        arguments
              << "-u" << username
              << "-p" << password;
    }
    QString pythonCommand = "dbConnect.exe";
    
    // QString pythonCommand = "dbConnect.exe -o import.xml -d " + drugsParameter + " -u " + username + " -p " + password;
    // QString pythonCommand = "python main.py -r -o import.xml -d cefepime -u " + username + " -p " + password;

    process.start(pythonCommand, arguments);
    process.waitForFinished();

    if ((process.exitStatus() == QProcess::CrashExit) || (process.exitCode() != 0)) {
        QTextStream informer(stdout);

        informer << "Process exit code: " << process.exitCode() << Qt::endl;
        informer << "Python script output: " << process.readAllStandardOutput();
        informer << Qt::endl;
        informer.flush();

        QMessageBox::warning(nullptr, "Error with the execution of dbConnect", informer.readAll());
    }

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
    // If no file is already set then construct a file from a DB request
    if (m_listFileName.isEmpty() && m_listString.isEmpty()) {
        constructFileFromDB();
    }

    QString list;

    // We go through a real file
    if (!m_listFileName.isEmpty()) {

        QFile source(m_listFileName);
        if (!source.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::warning(nullptr, "Error while loading file", "The xml file could not be loaded");
            return;
        }
        list = QString(source.readAll());
    }
    else if (!m_listString.isEmpty()) {
        list = m_listString;
    }
    else {
        // Something strange here
    }
    analyzeList(list);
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

    QDomElement reportElement = doc.documentElement().firstChildElement(FlatRequestXmlNames::TagReport);
    QString reportName;

    //Find the correct report for the selected drugId
    while (!reportElement.isNull()) {
        reportName = reportElement.attribute(FlatRequestXmlNames::TagFullData);
        if (reportName == drugId) {
            break;
        }

        reportElement = reportElement.nextSiblingElement(FlatRequestXmlNames::TagReport);
    }

    QDomElement detailCollectionElement = reportElement.firstChildElement(FlatRequestXmlNames::TagDetailsList);

    QDomElement detailElement = detailCollectionElement.firstChildElement(FlatRequestXmlNames::TagDetails);

    // Construct a filtered xml doc containing only the selected patient, by using patienId as criteria
    QDomElement filtredRootElement = filtredDoc.createElement(FlatRequestXmlNames::TagReport);
    filtredRootElement.setAttribute(FlatRequestXmlNames::TagFullData, reportName);
    filtredDoc.appendChild(filtredRootElement);

    QDomElement filtredTabElement = filtredRootElement;

    QDomElement filtredDetailCollectionElement = filtredDoc.createElement(FlatRequestXmlNames::TagDetailsList);
    filtredTabElement.appendChild(filtredDetailCollectionElement);

    // Take only details element with the selected encounterid (=patientId)
    while (!detailElement.isNull()) {
        if (detailElement.attribute(FlatRequestXmlNames::AttrEncounterId) == patientId) {
            filtredDetailCollectionElement.appendChild(detailElement.cloneNode());
        }

        detailElement = detailElement.nextSiblingElement(FlatRequestXmlNames::TagDetails);
    }

    QTextStream informer(stdout);

    //Print the imported XML
    informer << filtredDoc.toString();
    informer << Qt::endl;
    informer.flush();

    analyzeRequest(filtredDoc.toString());
}

} // namespace FlatRequest
} // namespace Gui
} // namespace Tucuxi
