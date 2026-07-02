import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQml
//import QtQuick.Controls.Styles

import guiutils.qml.styles
import guiutils.qml.controls
import ezechiel

DialogBase {
    id: root
    title: qsTr("Dosage definition")
    width: 620
    height: dosageType.currentIndex === 0 ? 400 : 520

    property var self

    property var stdTreatment

    property var availableRoutes

    property bool multipleRoutes: false

    // Intercept Return to validate the dialog
    Shortcut {
        sequence: "Return"
        onActivated: {
            if (self.apply()) {
                self.exit(true);
            }
        }
    }

    function init(quantity, interval, route, tinf, appliedDate, endDate, hasEndDate, isAtSteadyState, routes, routeNames, disableAtSteadyState, standardTreatment, drugmodel, type, weekdays, doses) {
        self = this;
        stdTreatment = standardTreatment;
        availableRoutes = routes;

        // doses
        //        doseSpinBox.decimals = 3;
        doseSpinBox.setRealValue(quantity.dbvalue);
        doseSpinBox.suffix = " " + quantity.unitstring;
        doseSpinBox.valuesList = drugmodel.doses.dosesList;
        //doseSpinBox.from = drugmodel.doses.dosesList[0] * Math.pow(10, doseSpinBox.decimals);
        //doseSpinBox.to = drugmodel.doses.dosesList[(drugmodel.doses.dosesList.length - 1)] * Math.pow(10, doseSpinBox.decimals);
        doseSpinBox.doValidation = function () {
            return getQuantity() > 0;
        };

        // intervals
        //        intervalSpinBox.decimals = 2;
        intervalSpinBox.setRealValue(interval);
        intervalSpinBox.valuesList = drugmodel.intervals.intervalsList;
        //intervalSpinBox.from = drugmodel.intervals.intervalsList[0] * Math.pow(10, doseSpinBox.decimals);
        //intervalSpinBox.to = drugmodel.intervals.intervalsList[(drugmodel.intervals.intervalsList.length - 1)] * Math.pow(10, doseSpinBox.decimals);
        intervalSpinBox.doValidation = function () {
            return getInterval() >= 1;
        };
        multipleRoutes = (routes.objlist.length > 1);
        var rNames = [];
        for (var i = 0; i < routes.objlist.length; ++i) {
            rNames[i] = routes.objlist[i].description;
            if (routes.objlist[i].description === route.description) {
                routeComboBox.currentIndex = i;
            }
        }
        routeComboBox.model = rNames;
        //        routeComboBox.currentIndex = route.value;
        routeText.text = route.description;

        // infusions
        infusionRow.visible = route.hasInfusion;
        //        infusionSpinBox.decimals = 2;   // 2
        infusionSpinBox.setRealValue(tinf);
        infusionSpinBox.valuesList = drugmodel.infusions.infusionsList;
        //        infusionSpinBox.from = drugmodel.infusions.infusionsList[0] * Math.pow(10, doseSpinBox.decimals);
        //        infusionSpinBox.to = drugmodel.infusions.infusionsList[(drugmodel.infusions.infusionsList.length - 1)] * Math.pow(10, doseSpinBox.decimals);
        infusionSpinBox.doValidation = function () {
            return getInfusion() >= 1;
        };
        // TODO We have an issue with these units. To be refactored at some stage
        //infusionSpinBox.suffix = drugmodel.infusions.quantity.unitstring
        infusionSpinBox.suffix = "minutes";
        var validateDates = function () {
            return getAppliedDate() <= getEndDate();
        };
        appliedTimeInput.setDate(appliedDate);
        appliedTimeInput.doValidation = validateDates;
        appliedDateInput.setDate(appliedDate);
        appliedDateInput.doValidation = validateDates;
        stoppedTimeInput.setDate(endDate);
        stoppedTimeInput.doValidation = validateDates;
        stoppedDateInput.setDate(endDate);
        stoppedDateInput.doValidation = validateDates;
        if (disableAtSteadyState) {
            atSteadyState.checked = false;
            atSteadyState.enabled = false;
        } else {
            atSteadyState.checked = isAtSteadyState;
            atSteadyState.enabled = true;
        }
        showOverlappingMessage(false);

        //        noEndDateRadio.checked = !hasEndDate
        //        endDateRadio.checked = hasEndDate

        dosageType.currentIndex = type;

        monCheckBox.checked = weekdays[0];
        tueCheckBox.checked = weekdays[1];
        wedCheckBox.checked = weekdays[2];
        thuCheckBox.checked = weekdays[3];
        friCheckBox.checked = weekdays[4];
        satCheckBox.checked = weekdays[5];
        sunCheckBox.checked = weekdays[6];

        schedulesModel.clear();
        for (let key in doses) {
            schedulesModel.append({
                "initialTime": key,
                "time": key,
                "dose": doses[key].dbvalue
            });
        }
        

        validate();

    //        routeComboBox.dialog = this;
    //        refresh()
    }

    function getQuantity() {
        return doseSpinBox.getRealValue();
    }
    function getInterval() {
        return intervalSpinBox.getRealValue();
    }
    function getInfusion() {
        return infusionSpinBox.getRealValue();
    }
    function getRoute() {
        return routeComboBox.currentIndex;
    }
    function getAppliedDate() {
        return new Date(appliedDateInput.date.getFullYear(), appliedDateInput.date.getMonth(), appliedDateInput.date.getDate(), appliedTimeInput.date.getHours(), appliedTimeInput.date.getMinutes());
    }
    function getEndDate() {
        return new Date(stoppedDateInput.date.getFullYear(), stoppedDateInput.date.getMonth(), stoppedDateInput.date.getDate(), stoppedTimeInput.date.getHours(), stoppedTimeInput.date.getMinutes());
    }

    function calculateEndDate() {
        return dosageTabController.getNewEndTime(getAppliedDate());
    }

    function updateEndDate() {
        if (stdTreatment.isFixedDuration) {
            var newEndDate = calculateEndDate();
            stoppedDateInput.setDate(newEndDate);
            stoppedTimeInput.setDate(newEndDate);
        }
    }

    function isAtSteadyState() {
        return atSteadyState.checked;
    }
    function hasEndDate() {
        return true; /* !noEndDateRadio.checked */
    }

    function getType() {
        return dosageType.currentIndex;
    }

    function changeType() {
        schedulesModel.clear();
        dosageTypeStack.currentIndex = dosageType.currentIndex;
    }

    function getSchedules() {
        var schedules = [];
        for (var i = 0; i < schedulesModel.count; ++i) {
            schedules.push({
                    "time": schedulesModel.get(i).time,
                    "dose": schedulesModel.get(i).dose
                });
        }
        return schedules;
    }

    function getWeekdays() {
        return [{
                "day": Qt.Monday,
                "value": monCheckBox.checked
            }, {
                "day": Qt.Tuesday,
                "value": tueCheckBox.checked
            }, {
                "day": Qt.Wednesday,
                "value": wedCheckBox.checked
            }, {
                "day": Qt.Thursday,
                "value": thuCheckBox.checked
            }, {
                "day": Qt.Friday,
                "value": friCheckBox.checked
            }, {
                "day": Qt.Saturday,
                "value": satCheckBox.checked
            }, {
                "day": Qt.Sunday,
                "value": sunCheckBox.checked
            }];
    }

    function validate() {
        // Fix problem with TimePicker values not used...
        // ... force a change of focus to ensure TimePicker values are actually used
        appliedDateInput.focus = true;
        var bOk = doseSpinBox.validate();
        bOk = intervalSpinBox.validate() && bOk;
        if (routeText.text === "Intravenous drip")
            bOk = infusionSpinBox.validate() && bOk;     // if infusion time exists : make infusion value check active
        bOk = appliedDateInput.validate() && bOk;
        bOk = stoppedDateInput.validate() && bOk;
        bOk = appliedTimeInput.validate() && bOk;
        bOk = stoppedTimeInput.validate() && bOk;
        
        if (getType() === 1) {
            // Validate scheduled type fields

            if (getSchedules().length === 0) {
                bOk = false;
            }
            var atLeastOneDayChecked = false;
            var weekdays = getWeekdays();
            for (var i = 0; i < weekdays.length; ++i) {
                if (weekdays[i].value) {
                    atLeastOneDayChecked = true;
                    break;
                }
            }

            bOk = atLeastOneDayChecked && bOk;
        }

        return bOk;
    }

    function showOverlappingMessage(bShow) {
        overlappingLabel.visible = bShow;
    }

    function refresh() {
        var route = root.availableRoutes.objlist[routeComboBox.currentIndex];
        infusionRow.visible = route.hasInfusion;
    }

    Flickable {
        id: rootFlickable
        anchors.fill: parent
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        flickableDirection: Flickable.VerticalFlick
        contentWidth: width
        contentHeight: formContent.implicitHeight

        ScrollBar.vertical: ScrollBar {
            policy: ScrollBar.AsNeeded
        }
        ScrollBar.horizontal: ScrollBar {
            policy: ScrollBar.AlwaysOff
        }

        ColumnLayout {
            id: formContent
            width: rootFlickable.width

            // width: parent.parent.width - 100
            // height: parent.parent.height - 50

            RowLayout {
                spacing: 2
                EntityLabel {
                    text: qsTr("Type:")
                    Layout.preferredWidth: 100
                    tooltipText: ToolTips.dosageDialog.type
                }
                ComboBox {
                    id: dosageType
                    objectName: "dosageType" 
                    model: [{
                            "value": 0,
                            "text": qsTr("Interval")
                        }, {
                            "value": 1,
                            "text": qsTr("Scheduled")
                        }]
                    textRole: "text"
                    valueRole: "value"
                    onCurrentIndexChanged: {
                        changeType();
                    }
                }
            }

            StackLayout {
                id: dosageTypeStack
                currentIndex: 0

                // Interval dosage
                ColumnLayout {
                    RowLayout {
                        spacing: 2
                        EntityLabel {
                            text: qsTr("Dose:")
                            Layout.preferredWidth: 100
                            tooltipText: ToolTips.dosageDialog.dose
                        }
                        EntitySpinBoxList {
                            id: doseSpinBox
                            objectName: "doseSpinBox"                   // JRT 17.02.2022
                            Layout.preferredWidth: 250
                            horizontalAlignment: Text.AlignLeft
                            decimals: 2
                            onTextChangedSignal: {
                                validate();
                            }
                            onEditingFinished: {
                                doValidation();
                            }
                        }
                    }

                    RowLayout {
                        spacing: 2
                        EntityLabel {
                            text: qsTr("Interval:")
                            Layout.preferredWidth: 100
                            tooltipText: ToolTips.dosageDialog.interval
                        }
                        EntitySpinBoxList {
                            id: intervalSpinBox
                            objectName: "intervalSpinBox"                 // JRT 17.02.2022
                            Layout.preferredWidth: 250
                            horizontalAlignment: Text.AlignLeft
                            decimals: 0
                            suffix: " hours"
                            onTextChangedSignal: {
                                validate();
                            }
                            onEditingFinished: {
                                self.validate();
                            }
                        }
                    }
                }

                // Scheduled dosage
                ColumnLayout {
                    RowLayout {
                        spacing: 1
                        EntityLabel {
                            text: qsTr("Schedule:")
                            Layout.preferredWidth: 100
                            tooltipText: ToolTips.dosageDialog.dose
                        }
                        EntityListHeaderImage {
                            id: addScheduleButton
                            objectName: "addScheduleButton"
                            image.source: "qrc:/icons/buttons/add.png"
                            mousearea.onClicked: {
                                schedulesModel.append({
                                        "initialTime": "08:00",
                                        "time": "08:00",
                                        "dose": 100.00
                                    });
                            }
                        }
                    }

                    ListModel {
                        id: schedulesModel
                    }

                    ListView {
                        objectName: "schedulesListView"
                        Layout.fillWidth: true
                        Layout.preferredHeight: contentHeight
                        interactive: false

                        model: schedulesModel

                        delegate: RowLayout {
                            width: ListView.view.width

                            RowLayout {
                                spacing: 1
                                EntityLabel {
                                    text: qsTr("Time:")
                                    Layout.preferredWidth: 100
                                    tooltipText: ToolTips.dosageDialog.interval
                                }
                                TimePicker {
                                    objectName: "scheduleTime_" + index
                                    onTextChanged: {
                                        schedulesModel.setProperty(index, "time", text);
                                    }
                                    Component.onCompleted: {
                                        setDateFromString(model.initialTime);
                                    }
                                }
                            }

                            RowLayout {
                                spacing: 1
                                EntityLabel {
                                    text: qsTr("Dose:")
                                    Layout.preferredWidth: 100
                                    tooltipText: ToolTips.dosageDialog.interval
                                }
                                EntitySpinBoxList {
                                    objectName: "scheduleDose_" + index
                                    Layout.preferredWidth: 250
                                    horizontalAlignment: Text.AlignLeft
                                    decimals: 2
                                    suffix: doseSpinBox.suffix
                                    valuesList: doseSpinBox.valuesList
                                    value: model.dose * 100
                                    onTextChangedSignal: {
                                        schedulesModel.setProperty(index, "dose", getRealValue());
                                    }
                                }
                            }

                            EntityListImage {
                                objectName: "removeScheduleButton_" + index
                                image.source: "qrc:/icons/buttons/remove.png"
                                mousearea.onClicked: {
                                    schedulesModel.remove(index);
                                }
                            }
                        }
                    }

                    // Week days checkboxes
                    RowLayout {
                        spacing: 1
                        EntityLabel {
                            text: qsTr("Days:")
                            Layout.preferredWidth: 100
                        }

                        RowLayout {
                            spacing: 1
                            CheckBox {
                                id: monCheckBox
                                objectName: "dayCheckBox_0"
                                text: qsTr("Mon")
                            }
                            CheckBox {
                                id: tueCheckBox
                                objectName: "dayCheckBox_1"
                                text: qsTr("Tue")
                            }
                            CheckBox {
                                id: wedCheckBox
                                objectName: "dayCheckBox_2"
                                text: qsTr("Wed")
                            }
                            CheckBox {
                                id: thuCheckBox
                                objectName: "dayCheckBox_3"
                                text: qsTr("Thu")
                            }
                            CheckBox {
                                id: friCheckBox
                                objectName: "dayCheckBox_4"
                                text: qsTr("Fri")
                            }
                            CheckBox {
                                id: satCheckBox
                                objectName: "dayCheckBox_5"
                                text: qsTr("Sat")
                            }
                            CheckBox {
                                id: sunCheckBox
                                objectName: "dayCheckBox_6"
                                text: qsTr("Sun")
                            }
                        }
                    }
                }
            }

            RowLayout {
                spacing: 2
                EntityLabel {
                    text: qsTr("Route:")
                    Layout.preferredWidth: 100
                    tooltipText: ToolTips.dosageDialog.route
                }

                EntityComboBox {
                    id: routeComboBox
                    visible: root.multipleRoutes
                    Layout.preferredWidth: 300
                    model: [] // Empty at the beginning. It is filled when the drug model is defined
                    onCurrentIndexChanged: {
                        root.refresh();
                    }
                }

                EntityTextField {
                    id: routeText
                    objectName: "routeText"
                    visible: !root.multipleRoutes
                    readOnly: true
                    Layout.preferredWidth: 250
                }
            }

            RowLayout {
                id: infusionRow
                spacing: 2
                EntityLabel {
                    text: qsTr("Infusion:")
                    Layout.preferredWidth: 100
                    tooltipText: ToolTips.dosageDialog.infusion
                }
                EntitySpinBoxList {
                    id: infusionSpinBox
                    objectName: "infusionSpinBox"
                    //suffix: " minutes"
                    horizontalAlignment: Text.AlignLeft
                    Layout.preferredWidth: 250
                    decimals: 0
                    onTextChangedSignal: {
                        validate();
                    }
                    onEditingFinished: {
                        self.validate();
                    }
                }
            }

            RowLayout {
                CheckBox {
                    id: atSteadyState
                    objectName: "atSteadyState"
                    text: qsTr("At steady state?")
                    checked: true

                    // For testing
                    function setSteadyState(state) {
                        atSteadyState.checked = state;
                    }
                    function getSteadyState() {
                        return atSteadyState.checked;
                    }

                    ToolTip.visible: (show_tooltip) ? steadyStateMousearea.containsMouse : false
                    ToolTip.text: ToolTips.dosageDialog.steadyState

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

            RowLayout {
                spacing: 2
                EntityLabel {
                    Layout.preferredWidth: 100
                    text: atSteadyState.checked ? qsTr("Last dose:") : qsTr("From:")
                    tooltipText: atSteadyState.checked ? ToolTips.dosageDialog.date : ToolTips.dosageDialog.from
                }
                DatePicker {
                    id: appliedDateInput
                    objectName: "LastDoseOrFromDateInput"
                    onEditingFinished: {
                        self.validate();
                        updateEndDate();
                    }
                }
                EntityLabel {
                    text: qsTr("at:")
                    horizontalAlignment: Text.AlignRight
                    Layout.preferredWidth: 50
                }
                TimePicker {
                    id: appliedTimeInput
                    objectName: "LastDoseOrFromTimeInput"
                    onEditingFinished: {
                        self.validate();
                        updateEndDate();
                    }
                }
                EntityLabel {
                }
            }

            RowLayout {
                spacing: 2
                visible: atSteadyState.checked ? false : true

                EntityLabel {
                    Layout.preferredWidth: 100
                    text: qsTr("To:")
                    tooltipText: ToolTips.dosageDialog.to
                }
                /*
                ColumnLayout {
                    ExclusiveGroup { id: endDateGroup }
                    RadioButton {
                        id: noEndDateRadio
                        text: "No end"
                        checked: true
                        exclusiveGroup: endDateGroup
                    }
                    RowLayout {
                        RadioButton {
                            exclusiveGroup: endDateGroup
                        }
*/
                DatePicker {
                    id: stoppedDateInput
                    objectName: "stoppedDateInput"
                    onEditingFinished: {
                        self.validate();
                    }
                    //isEnabled: noEndDateRadio.checked === false
                }
                EntityLabel {
                    text: qsTr("at:")
                    horizontalAlignment: Text.AlignRight
                    Layout.preferredWidth: 50
                }
                TimePicker {
                    id: stoppedTimeInput
                    objectName: "stoppedTimeInput"
                    onEditingFinished: {
                        self.validate();
                    }
                    //isEnabled: noEndDateRadio.checked === false
                }
                EntityLabel {
                }
                /*
                    }
                }
*/
            }

            EntityLabel {
                id: overlappingLabel
                Layout.preferredWidth: 200
                text: qsTr("Dates overlapping an other dosages")
                visible: false
                color: "red"
            }

            RowLayout {
                spacing: 10
                Button {
                    id: acceptBtn
                    text: qsTr("Ok")
                    objectName: "okDosage"
                    Layout.preferredWidth: 125
                    onClicked: function () {
                        if (root.apply()) {
                            root.exit(true);
                        }
                    }
                }
                Button {
                    id: applyBtn
                    objectName: "applyDosage"
                    text: qsTr("Apply")
                    Layout.preferredWidth: 125
                    onClicked: function () {
                        root.apply();
                    }
                }
                Button {
                    id: cancelBtn
                    objectName: "cancelDosage"
                    text: qsTr("Cancel")
                    Layout.preferredWidth: 125
                    onClicked: function () {
                        root.exit(false);
                    }
                }
            }
        }
    }
}
