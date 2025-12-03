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


#ifndef COVARIATEIDTRANSLATOR_H
#define COVARIATEIDTRANSLATOR_H


#include <QMap>
#include <QSettings>
#include <QString>

namespace Tucuxi {
namespace Gui {
namespace Rest {


class CovariateIdTranslator
{
public:
    CovariateIdTranslator() = default;

    virtual QString restToInternalId(QString restId) = 0;
};

class DummyCovariateIdTranslator : public CovariateIdTranslator
{
public:
    DummyCovariateIdTranslator() = default;

    QString restToInternalId(QString restId) override;
};

class ChuvCovariateIdTranslator : public CovariateIdTranslator
{
public:
    ChuvCovariateIdTranslator();

    QString restToInternalId(QString restId) override;

private:
    QMap<QString, QString> map;
};

class ExternalCovariateIdTranslator : public CovariateIdTranslator
{
public:
    ExternalCovariateIdTranslator() = default;

    void setFileName(const QString& fileName);

    QString restToInternalId(QString restId) override;

private:
    QString m_fileName;
};

} // namespace Rest
} // namespace Gui
} // namespace Tucuxi

#endif // COVARIATEIDTRANSLATOR_H
