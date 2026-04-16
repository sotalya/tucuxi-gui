import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
//import QtQuick.Controls.Styles
import QtQuick.Dialogs

import Qt.labs.platform

import guiutils.qml.styles
import guiutils.qml.controls

import ezechiel

DialogBase {
    id: root
    title: qsTr("Application settings")
    width: 600
    height: 440

    property var self

    property var stdTreatment

    property var pathChanged
    property var cdssPathChanged

    function applyToAnalyst(analyst) {
        analyst.person.firstname = analystFirstname.text
        analyst.person.name = analystLastname.text
        analyst.role = analystRole.text
        analyst.person.location.address = analystAddress.text
        analyst.person.location.city = analystCity.text
        analyst.person.location.postcode = analystPostcode.text
        analyst.person.location.state = analystState.text
        analyst.person.location.country = analystCountry.text
        analyst.title = analystTitle.text
        analyst.institute.name = analystAffiliation.text
        analyst.person.setPrimaryPhone(analystPhone.text)
    }

    function onUpdated(bApplied, bCreatingNewItem) {
        if (bApplied) {
            applyToAnalyst(interpretation.analyst)

            applyToAnalyst(appGlobals.getAnalyst())
            appGlobals.saveAnalystSettings()

            sentencesPalettes.filename = xmlPathETF.text
            sentencesPalettes.exportToXml();
            sentencesPalettes.saveXMLPath();

            appGlobals.updateTemplateReportPath(templateReportPath.text)
            appGlobals.saveTemplateReportPath()

            appGlobals.updateCDSSReportPath(cdssReportPath.text)
            appGlobals.saveCDSSReportPath()

            if (showProcessingTime.checkState == Qt.Checked)
                appGlobals.setShowProcessingTime(true);
            else
                appGlobals.setShowProcessingTime(false);

            if (autoCalculation.checkState == Qt.Checked) {
                appGlobals.setAutoCalculation(true);
                interpretationController.setRefreshButtonVisible(false)
            } else {
               appGlobals.setAutoCalculation(false);
               interpretationController.setRefreshButtonVisible(true)
            }

            if (percentileCalculation.checkState == Qt.Checked) {
                appGlobals.setPercentileCalculation(true);
                interpretationController.dosageUpdated(false);
            } else {
               appGlobals.setPercentileCalculation(false);
            }

            if (cdssOnly.checkState == Qt.Checked) {
                appGlobals.cdssOnly = true;
            }
            else {
                appGlobals.cdssOnly = false;
            }

            appGlobals.setLanguage(language.currentValue);
        }
    }

    function applyChanges()
    {
        if (pathChanged){
            if (sentencesPalettes.isPathExisting(xmlPathETF.text)){
                messageDialog.open()
            }
        }

        return true;
    }

    function init()
    {
        self = this
        loadAnalyst()
        if (appGlobals.showProcessingTime())
            showProcessingTime.checkState = Qt.Checked
        else
            showProcessingTime.checkState = Qt.Unchecked

        if (appGlobals.autoCalculation())
            autoCalculation.checkState = Qt.Checked;
        else
            autoCalculation.checkState = Qt.Unchecked;

        if (appGlobals.percentileCalculation())
            percentileCalculation.checkState = Qt.Checked;
        else
            percentileCalculation.checkState = Qt.Unchecked;

        if (appGlobals.cdssOnly)
            cdssOnly.checkState = Qt.Checked;
        else
            cdssOnly.checkState = Qt.Unchecked;

        pathChanged = false
        cdssPathChanged = false

        language.currentIndex = language.indexOfValue(appGlobals.getLanguage());
    }

    function loadAnalyst()
    {
        var analyst = interpretation.analyst
        analystLastname.text = analyst.person.name
        analystFirstname.text = analyst.person.firstname

        analystAddress.text = analyst.person.location.address
        analystCity.text = analyst.person.location.city
        analystPostcode.text = analyst.person.location.postcode
        analystState.text = analyst.person.location.state
        analystCountry.text = analyst.person.location.country
        analystTitle.text = analyst.title
        analystRole.text = analyst.role
        if (analyst.person.phones.size() > 0)
            analystPhone.text = analyst.person.phones.at(0).number
        if (analyst.institute)
            analystAffiliation.text = analyst.institute.name

        xmlPathETF.text = sentencesPalettes.loadXMLPath()
        templateReportPath.text = appGlobals.loadTemplateReportPath()
        cdssReportPath.text = appGlobals.loadCDSSReportPath()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        TabBar {
            id: bar
            width: parent.width
            TabButton {
                text: qsTr("Analyst")
                width: implicitWidth
            }

            TabButton {
                 text: qsTr("General")
                 width: implicitWidth
             }

           TabButton {
                text: qsTr("Sentences")
                width: implicitWidth
            }

            //TabButton {
            //    text: qsTr("Connectivity")
            //    width: implicitWidth
            //}
            /*
            TabButton {
                text: qsTr("Activity")
            }
 */
        }

        StackLayout {
            width: parent.width
            currentIndex: bar.currentIndex
            Item {
                id: analystTab
                width: parent.width

                GridLayout {
                    anchors.fill: parent
                    rows: 3
                    columns: 3

                    Rectangle {
                        Layout.fillWidth:  true
                        Layout.fillHeight:  true
                    }
                    ColumnLayout {
                        Layout.row: 1
                        Layout.column:1
                        width: analystTab.width - 100
                        height: analystTab.height - 50

                        RowLayout {
                            //Layout.preferredHeight: analyst.rowHeight
                            //Layout.minimumHeight:   analyst.rowHeight
                            Layout.minimumWidth: 400
                            spacing: 2

                            EntityLabel {
                                text: qsTr("Title:")
                            }
                            EntityTextField {
                                id: analystTitle
                                objectName: "analystTitle"
                                placeholderText: qsTr("title")
                                Layout.maximumWidth: 40
                                onTextChanged: interpretation.analyst.title = text
                            }

                            Item{
                                Layout.fillWidth:  true
                            }
                        }

                        RowLayout {
                            //Layout.preferredHeight: analyst.rowHeight
                            //Layout.minimumHeight:   analyst.rowHeight
                            Layout.minimumWidth: 400
                            Layout.preferredWidth: parent.width
                            spacing: 2

                            EntityLabel {
                                text: qsTr("First name:")
                            }

                            EntityTextField {
                                id: analystFirstname
                                objectName: "analystFirstname"
                                Layout.fillWidth:  true
                                placeholderText: qsTr("first name")
                            }
                            EntityLabel {
                                text: qsTr("Last name:")
                                Layout.preferredWidth: 100
                            }
                            EntityTextField {
                                id: analystLastname
                                objectName: "analystLastname"
                                placeholderText: qsTr("last name")
                                Layout.fillWidth:  true
                            }
                        }

                        RowLayout {
                            //Layout.preferredHeight: physicianInCharge.rowHeight
                            //Layout.minimumHeight:   physicianInCharge.rowHeight
                            Layout.minimumWidth: 400
                            spacing: 2

                            EntityLabel {
                                text: qsTr("Role:")
                            }
                            EntityTextField {
                                id: analystRole
                                objectName: "analystRole"
                                Layout.fillWidth:  true
                                placeholderText: qsTr("role")
                            }

                            EntityLabel {
                                text: qsTr("Phone number:")
                                Layout.preferredWidth: 100
                            }
                            EntityTextField {
                                id: analystPhone
                                objectName: "analystPhone"
                                Layout.fillWidth:  true
                                placeholderText: qsTr("phone")
                            }
                        }

                        RowLayout {
                            //Layout.preferredHeight: physicianInCharge.rowHeight
                            //Layout.minimumHeight:   physicianInCharge.rowHeight
                            Layout.minimumWidth: 400
                            spacing: 2

                            EntityLabel {
                                Layout.preferredWidth: 75
                                text: qsTr("Affiliation:")
                            }
                            EntityTextField {
                                id: analystAffiliation
                                objectName: "analystAffiliation"
                                Layout.fillWidth:  true
                                placeholderText: "affiliation"

                            }
                        }

                        RowLayout {
                            //Layout.preferredHeight: physicianInCharge.rowHeight
                            //Layout.minimumHeight:   physicianInCharge.rowHeight
                            Layout.minimumWidth: 400
                            spacing: 2

                            EntityLabel {
                                Layout.preferredWidth: 75
                                text: qsTr("Address:")
                            }
                            EntityTextField {
                                id: analystAddress
                                objectName: "analystAddress"
                                Layout.fillWidth:  true
                                placeholderText: "address"

                            }
                        }

                        RowLayout {
                            //Layout.preferredHeight: physicianInCharge.rowHeight
                            //Layout.minimumHeight:   physicianInCharge.rowHeight
                            Layout.minimumWidth: 400
                            spacing: 2

                            EntityLabel {
                                text: qsTr("City:")
                            }
                            EntityTextField {
                                id: analystCity
                                objectName: "analystCity"
                                Layout.fillWidth:  true
                                placeholderText: "city"
                            }

                            EntityLabel {
                                text: qsTr("Postcode:")
                                Layout.preferredWidth: 100
                            }
                            EntityTextField {
                                id: analystPostcode
                                objectName: "analystPostcode"
                                Layout.fillWidth:  true
                                placeholderText: qsTr("postcode")
                            }
                        }

                        RowLayout {
                            //Layout.preferredHeight: physicianInCharge.rowHeight
                            //Layout.minimumHeight:   physicianInCharge.rowHeight
                            spacing: 2

                            EntityLabel {
                                text: qsTr("State:")
                            }
                            EntityTextField {
                                id: analystState
                                objectName: "analystState"
                                Layout.fillWidth:  true
                                placeholderText: qsTr("state")
                            }

                            EntityLabel {
                                text: qsTr("Country:")
                                Layout.preferredWidth: 100
                            }
                            EntityTextField {
                                id: analystCountry
                                objectName: "analystCountry"
                                Layout.fillWidth:  true
                                placeholderText: qsTr("country")
                            }
                        }
                    }
                    Rectangle {
                        Layout.fillWidth:  true
                        Layout.fillHeight:  true
                    }
                }

            }

            Item {
                id: generalTab
                width: parent.width

                GridLayout {
                    anchors.fill: parent
                    rows: 3
                    columns: 3

                    Rectangle {
                        Layout.fillWidth:  true
                        Layout.fillHeight:  true
                    }
                    ColumnLayout{
                        Layout.row: 2
                        Layout.column:1
                        width: parent.width
                        height: parent.height
            
                        RowLayout {
                            CheckBox {
                                id: showProcessingTime
                                text: qsTr("Show interpretation processing time when you validate?")
                                checked: false // true
                                enabled: !appMode.isDemo()

                                //ToolTip.visible: (show_tooltip) ? steadyStateMousearea.containsMouse : false
                                //ToolTip.text: ToolTips.dosageDialog.steadyState

                                MouseArea {
                                    id: steadyStateMousearea
                                    anchors.top: parent.top
                                    anchors.bottom: parent.bottom
                                    anchors.right: parent.right
                                    width: parent.width - 30
                                    hoverEnabled: true
                                }
                            }
                        }

                        CheckBox {
                            id: autoCalculation
                            text: qsTr("Enable automatic computation?")
                            checked: false // true
                            enabled: !appMode.isDemo()
                        }

                        CheckBox {
                            id: percentileCalculation
                            text: qsTr("Enable percentile computation?")
                            checked: false // true
                            enabled: !appMode.isDemo()
                        }

                        CheckBox {
                            id: cdssOnly
                            text: qsTr("Cdss-only interface")
                            checked: false // true
                            enabled: !appMode.isDemo()
                        }

                        RowLayout {
                            width: parent.width
                            spacing: 2

                            EntityLabel {
                                Layout.preferredWidth: 180
                                text: qsTr("Template Report File Path")
                            }
                            EntityTextField {
                                id: templateReportPath
                                Layout.fillWidth:  true
                            }

                            Button {
                                text: qsTr("Browse...")
                                onClicked: {
                                    tFileDialog.currentFile = "file://" + templateReportPath.text;
                                    tFileDialog.open()
                                }
                            }

                            FileDialog {
                                id: tFileDialog
                                onAccepted: templateReportPath.text = currentFile.toString().substring(7)
                            }
                        }

                        RowLayout {
                            width: parent.width
                            spacing: 2

                            EntityLabel {
                                Layout.preferredWidth: 180
                                text: qsTr("CDSS Reports Path")
                            }
                            EntityTextField {
                                id: cdssReportPath
                                Layout.fillWidth:  true
                            }

                            Button {
                                text: qsTr("Browse...")
                                onClicked: {
                                    folderDialog.currentFolder = "file://" + cdssReportPath.text;
                                    folderDialog.open()
                                }
                            }

                            FolderDialog {
                                id: folderDialog
                                onAccepted: cdssReportPath.text = currentFolder.toString().substring(7)
                            }
                        }

                        RowLayout {
                            width: parent.width
                            spacing: 2

                            EntityLabel {
                                Layout.preferredWidth: 180
                                text: qsTr("Application Language")
                            }

                            ComboBox {
                                id: language
                                model: [
                                    { value: "en", text: qsTr("English") },
                                    { value: "fr", text: qsTr("French") }
                                ]
                                textRole: "text"
                                valueRole: "value"
                            }

                            EntityLabel {
                                Layout.preferredWidth: 250
                                text: qsTr("(Restart application to apply)")
                                wrapMode: Text.WordWrap
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth:  true
                        Layout.fillHeight:  true
                    }
                }
            }

            Item {
                id: sentencesPalettesTab
                width: parent.width

                GridLayout {
                    anchors.fill: parent
                    rows: 3
                    columns: 3

                    Rectangle {
                        Layout.fillWidth:  true
                        Layout.fillHeight:  true
                    }
                    ColumnLayout{
                        Layout.row: 1
                        Layout.column:1
                        width: parent.width
                        height: parent.height

                        RowLayout {
                            width: parent.width
                            spacing: 2

                            EntityLabel {
                                Layout.preferredWidth: 180
                                text: qsTr("Sentences XML file saving path")
                            }
                            EntityTextField {
                                id: xmlPathETF
                                Layout.fillWidth:  true
                                onTextChanged: {
                                    pathChanged = true
                                }
                            }
                        }

                        Button{
                            Layout.alignment: Qt.AlignHCenter
                            text: qsTr("Import sentences")
                            onClicked: {
                                fileDialog.open();
                            }
                        }
                    }

                    Rectangle {
                        Layout.fillWidth:  true
                        Layout.fillHeight:  true
                    }
                }
            }

            // Item {
            //    id: connectivityTab
            //    width: parent.width
            //                    }
            /*
            Item {
                id: activityTab
            }
            */
        }

        // Intercept Return to validate the dialog
        Shortcut {
            sequence: "Return"
            onActivated: {
                if (self.apply()) {
                    sentencesPalettes.filename = xmlPathETF.text
                    sentencesPalettes.exportToXml();
                    self.exit(true);
                }
            }
        }

        Rectangle{
            height: 20
        }


        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 10

            Item{
                Layout.fillWidth:  true
            }
            Button {
                id: acceptBtn
                text: qsTr("Ok")
                objectName: "okSettings"
                onClicked: {
                    if (pathChanged){
                        if (sentencesPalettes.isPathExisting(xmlPathETF.text)){
                            messageDialog.open()
                        }
                    }
                    else{
                        self.exit(true);
                    }
                }
            }

            Button {
                id: applyBtn
                objectName: "applySettings"
                text: qsTr("Apply")
                onClicked: function() {
                    if (pathChanged){
                        if (sentencesPalettes.isPathExisting(xmlPathETF.text)){
                            messageDialog.open()
                        }
                    }
                }
            }

            Button {
                id: cancelBtn
                text: qsTr("Cancel")
                onClicked: function() {
                    self.exit(false);
                }
            }

            Item{
                Layout.fillWidth:  true
            }

            MessageDialog {
                id: messageDialog
                title: qsTr("Warning")
                text: qsTr("The path you want to use is already used. If you continue, the older file will be overwritten.")
                buttons: MessageDialog.Abort| MessageDialog.Yes

                onAccepted: {
                    messageDialog.close()
                    sentencesPalettes.filename = xmlPathETF.text
                    sentencesPalettes.exportToXml();
                    pathChanged = false;
                }

                onRejected: {
                    messageDialog.close()
                }

                Component.onCompleted: visible = false
            }
        }

        Rectangle{
            height: 20
        }
    }

    FileDialog {
        id: fileDialog
        title: qsTr("Import")
        folder: StandardPaths.writableLocation(StandardPaths.HomeLocation)
        modality: Qt.WindowModal
        nameFilters: "*.xml"
        //selectExisting: true
        //selectMultiple: false
        onAccepted: {
            sentencesPalettes.manualImport(fileDialog.fileUrls.toString().replace(/^(file:\/{2})/,""))
            fileDialog.close();
        }
        onRejected: {
            fileDialog.close();
        }
        Component.onCompleted: visible = false
    }

}
