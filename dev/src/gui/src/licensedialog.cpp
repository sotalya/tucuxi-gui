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


#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

#include "licensedialog.h"

std::array<char, 265> rfc3986 = {0};
std::array<char, 256> html5 = {0};
void url_encoder_rfc_tables_init()
{
    for (int i = 0; i < 256; i++) {
        rfc3986[i] = isalnum(i) || i == '~' || i == '-' || i == '.' || i == '_' ? i : 0;
        html5[i] = isalnum(i) || i == '*' || i == '-' || i == '.' || i == '_' ? i : (i == ' ') ? '+' : 0;
    }
}
char* url_encode(char* table, unsigned char* s, char* enc)
{
    for (; *s; s++) {
        if (table[*s])
            sprintf(enc, "%c", table[*s]);
        else
            sprintf(enc, "%%%02X", *s);
        while (*++enc)
            ;
    }
    return (enc);
}


LicenseDialog::LicenseDialog(const QString& _request)
{
    auto* requestTE = new QTextEdit(_request);
    requestTE->setReadOnly(true);
    requestTE->setMinimumSize(500, 50);
    requestTE->setMaximumSize(1000, 100);

    licenseTE = new QTextEdit();
    licenseTE->setMinimumSize(500, 50);
    licenseTE->setMaximumSize(1000, 100);

    auto* installButton = new QPushButton(tr("Install license"));
    auto* exitButton = new QPushButton(tr("Exit"));
    connect(installButton, &QAbstractButton::clicked, this, &LicenseDialog::handleInstallLicense);
    connect(exitButton, &QAbstractButton::clicked, this, &QWidget::close);

    //    QString encodedRequest = QUrl::toPercentEncoding(_request);
    QString url = QString("<a href='http://license.tucuxi.ch/license.html?request=%1'>Tucuxi License Server</a>")
                          .arg(_request);

    auto* introLbl1 =
            new QLabel("\nA license is needed to run Tucuxi but no license is installed yet on this machine.");
    //introLbl->setOpenExternalLinks(true);
    //introLbl->setWordWrap(true);
    auto* introLbl2 = new QLabel(
            QString("Please follow the process below to obtain right away a free license from the %1.").arg(url));
    introLbl2->setOpenExternalLinks(true);
    auto* requestLbl = new QLabel("1. Note the request data");
    requestLbl->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    auto* getLicenseLbl = new QLabel("2. Follow the link to get a free license ");
    getLicenseLbl->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    auto* getLicenseUrl = new QLabel(url);
    getLicenseUrl->setOpenExternalLinks(true);
    auto* licenseLbl = new QLabel("3. Install the license");
    licenseLbl->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    auto* gridLayout = new QGridLayout;
    gridLayout->addWidget(requestLbl, 1, 1);
    gridLayout->addWidget(requestTE, 1, 2);
    gridLayout->addWidget(getLicenseLbl, 2, 1);
    gridLayout->addWidget(getLicenseUrl, 2, 2);
    gridLayout->addWidget(licenseLbl, 3, 1);
    gridLayout->addWidget(licenseTE, 3, 2);

    auto* buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(installButton);
    buttonLayout->addWidget(exitButton);

    auto* mainLayout = new QVBoxLayout;
    mainLayout->addWidget(introLbl1);
    mainLayout->addWidget(introLbl2);
    mainLayout->addLayout(gridLayout);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
    setWindowTitle(tr("License Dialog"));
}

void LicenseDialog::handleInstallLicense()
{
    m_license = licenseTE->toPlainText();
    accept();
}
