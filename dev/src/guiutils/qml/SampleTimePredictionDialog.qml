import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

DialogBase {
    title: "Sample time prediction"
    width: 800
    height: 600

    property var self
    property var pop
    property var apr
    property var apo

    function init(ipop, iapr, iapo) {
        pop = ipop;
        apr = iapr;
        apo = iapo;
        //measureListView1.measures = measureTabController.measures;

        measureListView1.measures = iapo.measures;
        //measureListView1.model = iapo.measures.objlist;
        self = this;
    }

    function round(value, precision) {
        var multiplier = Math.pow(10, precision || 0);
        return Math.round(value * multiplier) / multiplier;
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 5
        /*
        GridLayout {
            columns: 5

            Text { text: "Sample" }
            Text { text: "Observed" }
            Text { text: "Predicted" }
            Text { text: "Prediction error" }
            Text { text: "Percent absolute prediction error" }

            EntityLabel {
                text: "M1:"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            Text { text: apo ? (apo.measures.objat(0) ? round(apo.measures.objat(0).sampleValue,2) : "") : ""}
            Text { text: apo ? (apo.measures.objat(0) ? round(apo.measures.objat(0).value,2) : "") : ""}
            Text { text: apo ? (apo.measures.objat(0) ? round(apo.measures.objat(0).absError,2) : "") : ""}
            Text { text: apo ? (apo.measures.objat(0) ? round(apo.measures.objat(0).percentAbsoluteError,2) : "") : ""}
        }
*/


        EntityTitle {
            label.text: "Measures List"
            id: measuresListExpandHeader1
            tooltipText: ToolTips.measureTab.listTitle
        }

        //MeasureList
        EntityList {
            id: measureList1

            visible : measuresListExpandHeader1.expanded



            columnlayout.children: [
                //MeasureList header
                EntityListHeader {
                    EntityListHeaderItem {
                        Layout.preferredWidth: 100
                        label.text: "Sample"
                        tooltipText : ToolTips.measureTab.enable
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 130
                        label.text: "Observed" + (apo && apo.unit ? " (" + apo.unit + ")" : "")
                        tooltipText : ToolTips.measureTab.id
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 130
                        label.text: "Predicted" + (apo && apo.unit ? " (" + apo.unit + ")" : "")
                        tooltipText : ToolTips.measureTab.value
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 130
                        label.text: "Pred. error" + (apo && apo.unit ? " (" + apo.unit + ")" : "")
                        tooltipText : ToolTips.measureTab.sampleDate
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 170
                        label.text: "Perc. abs. pred. err. (%)"
                        tooltipText : ToolTips.measureTab.arrivalDate
                    }
                    Text {
                        Layout.fillWidth: true
                    }

                },

                EntityHeaderEnd {
                    visible: true
                },


                //MeasureList view
                EntityListView {
                    id: measureListView1
                    visible: true
                    Layout.fillWidth:  true
                    Layout.preferredHeight: 300
                    Layout.preferredWidth: 300
                    property var measures: []; //measureTabController.measures; // : [];//: apo? apo.measures : 0;
                    onMeasuresChanged: {
                        //console.log("onMeasuresChanged: # measures: " + measures.size());
                        measureListView1.model = measures ? measures.objlist : 0;
                    }
                    model: measures ? measures.objlist : 0 //measureListModel
                    onModelChanged: {
                        //if (model)
                        //    console.log("onModelChanged: # measures: " + model.size());
                        //for (var i = 0; i < measures.size(); ++i) {
                        //                    console.log("measure " + i + ": " + measures.at(i).concentration.dbvalue);
                        //                    console.log("measure " + i + ": " + measures.at(i).concentration.unitstring);
                        //                    console.log("measure " + i + ": " + measures.at(i).sampleID);
                        //                    console.log("measure " + i + ": " + measures.at(i).moment);
                        //                    console.log("measure " + i + ": " + measures.at(i).arrivalDate);
                        //}
                    }
                    //MeasureList delegate
                    delegate: EntityListDelegate {
                        id: root

                        rowlayout.children: [

                            EntityListDelegateItem {
                                Layout.preferredWidth: 100
                                Layout.preferredHeight: 50
                                color: measureList1.rowBackgroundHover;
                                label.text: modelData.sampleID;
                                label.color: measureList1.rowForeground;
                            },
                            EntityListDelegateItem {
                                Layout.preferredWidth: 130
                                Layout.preferredHeight: 50
                                color: measureList1.rowBackgroundHover;
                                //color: root.mousearea.hovered ? measureList.rowBackgroundHover : (root.ListView.isCurrentItem ? measureList.rowBackgroundSelected : measureList.rowBackground)
                                label.text: round(modelData.sampleValue, 2);
                                label.color: measureList1.rowForeground;
                                //label.color: root.mousearea.hovered ? measureList.rowForegroundHover : (root.ListView.isCurrentItem ? measureList.rowForegroundSelected : measureList.rowForeground)
                            },

                            EntityListDelegateItem {
                                Layout.preferredWidth: 130
                                Layout.preferredHeight: 50
                                color: measureList1.rowBackgroundHover;
                                label.text:  round(modelData.value, 2);
                                label.color: measureList1.rowForeground;
                            },

                            EntityListDelegateItem {
                                Layout.preferredWidth: 130
                                Layout.preferredHeight: 50
                                color: measureList1.rowBackgroundHover;
                                label.text:  round(modelData.absError, 2);
                                label.color: measureList1.rowForeground;
                            },

                            EntityListDelegateItem {
                                Layout.preferredWidth: 170
                                Layout.preferredHeight: 50
                                color: measureList1.rowBackgroundHover;
                                label.text:  round(modelData.percentAbsoluteError, 2);
                                label.color: measureList1.rowForeground;
                            },

                            Text {
                                Layout.fillWidth: true
                            }
                            /*
                    EntityListDelegateItem {
                        Layout.preferredWidth: 115
                        color: root.mousearea.hovered ? measureList.rowBackgroundHover : (root.ListView.isCurrentItem ? measureList.rowBackgroundSelected : measureList.rowBackground)
                        label.text: Qt.formatDateTime(modelData.moment, "dd/MM/yyyy hh:mm")
                        label.color: root.mousearea.hovered ? measureList.rowForegroundHover : (root.ListView.isCurrentItem ? measureList.rowForegroundSelected : measureList.rowForeground)
                    },*/
                        ]
                    }

                }
            ]
        }

        Button {
            id: cancelBtn
            text: "OK"
            Layout.preferredWidth: 125
            onClicked: function() {
                self.exit(false);
            }
        }

    }
}
