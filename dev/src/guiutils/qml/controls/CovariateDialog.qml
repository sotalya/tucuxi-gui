import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
//import QtQuick.Controls.Styles

import guiutils.qml.styles
import guiutils.qml.controls

import ezechiel 1.0

DialogBase {
    id: covariateDialog
    title: qsTr("Covariate parameters")
    width: 500
    height: 230

    property var dataType

    // Intercept Return to validate the dialog
    Shortcut {
        sequence: "Return"
        onActivated: {
            if (covariateDialog.apply()) {
                covariateDialog.exit(true);
            }
        }
    }

    function init(name, type, value, date, description)
    {
        dataType = type

        // Hide all value controls
        valueBoolControl.visible = false
//        valueDoubleControl.visible = false
        valueGenderControl.visible = false
//        textInputFrame.visible = false
        textEntry.visible = false
//        textSuffix.visible = false

//        valueDoubleControl.doValidation = function() { return !valueDoubleControl.visible || (valueDoubleControl.visible && getValue() >= 0) }
        valueGenderControl.doValidation = function() { return !valueGenderControl.visible || (valueGenderControl.visible && getValue() < 2) }

        // Set basic info
        nameText.text = name
        dateInput.setDate(date)
        timeInput.setDate(date)
        descriptionText.text = description === "" ? "N/A" : description

        // Handle different types of values
        if (name === "Sex" || name === "sex" || name === "Gender" || name === "gender") {
            valueGenderControl.visible = true
            valueGenderControl.currentIndex = value.dbvalue === 0.5 ? 2 : value.dbvalue;
        }
        else if (type === "bool") {
            valueBoolControl.visible = true;
            valueBoolControl.currentIndex = value.dbvalue === 0.5 ? 2 : value.dbvalue;
        }
        else {
//            valueDoubleControl.visible = true
//            valueDoubleControl.decimals = 2
//            if (type === "int") {
//                valueDoubleControl.decimals = 0
//            }
//            valueDoubleControl.setRealValue(value.dbvalue)
//            valueDoubleControl.minimumValue = 0
//            valueDoubleControl.maximumValue = 1000000 // Number.POSITIVE_INFINITY
//            valueDoubleControl.suffix = " " + value.unitstring

//            textInputFrame.visible = true
//            placeHolderText.text = "Insert new value"
            textEntry.visible = true
            textEntry.maxLength = 7
//            textSuffix.visible = true
            textEntry.text = value.dbvalue
            textEntry.suffix = value.unitstring
        }

        validate()
    }    

    function getValue() {
        var name = nameText.text
        if (name === "Sex" || name === "sex" || name === "Gender" || name === "gender") {
            return valueGenderControl.currentIndex === 2 ? 0.5 : valueGenderControl.currentIndex
        }
        if (dataType === "bool") {
            return valueBoolControl.currentIndex === 2 ? 0.5 : valueBoolControl.currentIndex
        }
//        return  valueDoubleControl.getRealValue();
        return Number.fromLocaleString(textEntry.text).toFixed(2)
    }

    function getDate() {
        return new Date(dateInput.date.getFullYear(),
                        dateInput.date.getMonth(),
                        dateInput.date.getDate(),
                        timeInput.date.getHours(),
                        timeInput.date.getMinutes())
    }

    function validate()
    {
        // Fix problem with TimePicker values not used...
        // ... force a change of focus to ensure TimePicker values are actually used
        dateInput.focus = true

//        var bOk = valueDoubleControl.validate()

        //var bOk = textEntry.textIsOk
        var bOk

        if (dataType === "bool") {
            bOk = valueBoolControl.validate()
        } else {
            bOk = textEntry.textIsOk
        }

        bOk = dateInput.validate() && bOk
        bOk = timeInput.validate() && bOk
        bOk = valueGenderControl.validate() && bOk

        // console.log(bOk)

        return bOk;
    }

    function setCovariateValue(i) {
//        valueGenderControl.currentIndex(i);
//        valueDoubleControl.setRealValue(i);
        setCovariateValue(i);
    }

    /*
    function textInputControl() {
        var minValue = 0
        var maxValue = 1000000

        if (isNaN(textInput.text) || textInput.text > maxValue || textInput.text < minValue || textInput.text === "")
        {
            console.log("NaN");
//            textInputFrame.border.color = 'red';
            textInput.color = 'red';

            if (textInput.text === "")
                textInput.color = 'black';

            textIsOk = false;
        }
        else
        {
            console.log(textInput.text);
            // textInputFrame.border.color = 'lightGray';
            textInput.color = 'black';
            console.log(parseFloat(textInput.text));
            textIsOk = true;
        }
    }
    */

    GridLayout {
        anchors.fill: parent
        rows: 3
        columns: 3

        Rectangle {
            Layout.row: 0
            Layout.column: 0
            Layout.fillWidth:  true
            Layout.fillHeight:  true
        }
        Rectangle {
            Layout.row: 2
            Layout.column: 2
            Layout.fillWidth:  true
            Layout.fillHeight:  true
        }

        ColumnLayout {
            Layout.row: 1
            Layout.column:1
            width: parent.parent.width - 100
            height: parent.parent.width - 50

            RowLayout {
                spacing: 2
                EntityLabel {
                    text: qsTr("Type:")
                    Layout.preferredWidth: 100
                    tooltipText: ToolTips.covariateDialog.type
                }
                EntityLabel {
                    id: nameText
                    Layout.preferredWidth: 200
                    tooltipText: ToolTips.covariateDialog.type
                }
            }

            RowLayout {
                spacing: 2
                EntityLabel {
                    text: qsTr("Value:")
                    Layout.preferredWidth: 100
                    tooltipText: ToolTips.covariateDialog.value
                }
                /*
                Rectangle {
                 id: textInputFrame
                 Layout.preferredWidth: 200
                 height: 30
                 border.color: 'lightGray'
                 border.width: 1

                 TextInput {
                     id: textInput
                     objectName: "textInput"
                     onTextChanged: {
//                         placeHolderText.visible = false
                         textInputControl()
                     }
                     validator: DoubleValidator {       // allow only 2 decimals
                         decimals: 2
                     }
                     font.family: Style.form.font.input
                     font.pixelSize: Style.form.size.input
                     anchors.fill: parent
                     anchors.margins: 4
                     verticalAlignment: TextInput.AlignVCenter
                     onEditingFinished: {
                         if (textInput.text < 1)        // convert ".56" to "0.56" when closing dialog
                             textInput.text = parseFloat(textInput.text);
                         covariateDialog.validate() }
                 }

                 Text {
                     id: textSuffix
                     font: textInput.font
                     color: 'black'
                     anchors.fill: parent
                     anchors.rightMargin: 4
                     horizontalAlignment: Qt.AlignRight
                     verticalAlignment: Text.AlignVCenter

                 }
                }
                */

                EntityTextValueEntry {
                    id: textEntry
                    objectName: "covarValueEntry"   // if changed -> change in EntityValueTextEntry too
                    Layout.preferredWidth: 200
                    onEditingFinished: { covariateDialog.validate() }
                }
                // Spinbox not used anymore
//                EntitySpinBoxList {
//                    id: valueDoubleControl
//                    objectName: "valueDoubleControl"
//                    Layout.preferredWidth: 200
//                    onEditingFinished: { covariateDialog.validate() }
//                }
                EntityComboBox {
                    id: valueBoolControl
                    Layout.preferredWidth: 200
                    model: [ "False", "True", "Undefined" ]
                    onCurrentIndexChanged: { covariateDialog.validate() }
                }
                EntityComboBox {
                    id: valueGenderControl
                    objectName: "valueGenderControl"
                    Layout.preferredWidth: 200
                    model: [ "Female", "Male", "Unknown" ]
                    onCurrentIndexChanged: { covariateDialog.validate() }
                }
            }


            RowLayout {
                spacing: 2
                EntityLabel {
                    text: qsTr("Date:")
                    Layout.preferredWidth: 100
                    tooltipText: ToolTips.covariateDialog.date
                }
                DatePicker {
                    id: dateInput
                    objectName: "dateInputCovar"
                    onEditingFinished: { covariateDialog.validate() }
                }
                EntityLabel {
                    text: qsTr("at:")
                    horizontalAlignment: Text.AlignRight
                    Layout.preferredWidth: 50
                }
                TimePicker {
                    id: timeInput
                    objectName: "timeInputCovar"
                    onEditingFinished: { covariateDialog.validate() }
                }
            }

            RowLayout {
                spacing: 2
                EntityLabel {
                    text: qsTr("Description:")
                    Layout.preferredWidth: 100
                }
                EntityLabel {
                    id: descriptionText
                    Layout.preferredWidth: 200
                }
            }

            RowLayout {
                Button {
                    id: acceptBtn
                    objectName: "okCovariate"
                    text: qsTr("Ok")
                    Layout.preferredWidth: 145
                    onClicked: function() {
                        if (covariateDialog.apply()) {
                            covariateDialog.exit(true);
                        }
                    }
                }
                Button {
                    id: cancelBtn
                    objectName: "cancelCovariate"
                    text: qsTr("Cancel")
                    Layout.preferredWidth: 145
                    onClicked: function() {
                        covariateDialog.exit(false);
                    }
                }
            }
        }
    }
}
