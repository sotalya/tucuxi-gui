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
    property string unitString: apo && apo.unit ? apo.unit : (apr && apr.unit ? apr.unit : (pop && pop.unit ? pop.unit : ""))

    function init(ipop, iapr, iapo) {
        pop = ipop;
        apr = iapr;
        apo = iapo;
        self = this;
    }

    function fmt(value) {
        return value.toFixed(2);
    }

    component GofMeasureList: ColumnLayout {
        property string sectionTitle: ""
        property var gofData: null

        EntityTitle {
            label.text: sectionTitle
            id: expandHeader
            tooltipText: ToolTips.measureTab.listTitle
        }

        EntityList {
            id: measureList
            visible: expandHeader.expanded

            columnlayout.children: [
                EntityListHeader {
                    EntityListHeaderItem {
                        Layout.preferredWidth: 100
                        label.text: "Sample"
                        tooltipText: ToolTips.measureTab.enable
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 130
                        label.text: "Observed" + (unitString ? " (" + unitString + ")" : "")
                        tooltipText: ToolTips.measureTab.id
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 130
                        label.text: "Predicted" + (unitString ? " (" + unitString + ")" : "")
                        tooltipText: ToolTips.measureTab.value
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 130
                        label.text: "Pred. error" + (unitString ? " (" + unitString + ")" : "")
                        tooltipText: ToolTips.measureTab.sampleDate
                    }
                    EntityListHeaderItem {
                        Layout.preferredWidth: 170
                        label.text: "Perc. abs. pred. err. (%)"
                        tooltipText: ToolTips.measureTab.arrivalDate
                    }
                    Text {
                        Layout.fillWidth: true
                    }
                },

                EntityHeaderEnd {
                    visible: true
                },

                EntityListView {
                    visible: true
                    Layout.fillWidth: true
                    Layout.preferredHeight: 150
                    Layout.preferredWidth: 300
                    model: gofData && gofData.measures ? gofData.measures.objlist : 0

                    delegate: EntityListDelegate {
                        rowlayout.children: [
                            EntityListDelegateItem {
                                Layout.preferredWidth: 100
                                Layout.preferredHeight: 50
                                color: measureList.rowBackgroundHover
                                label.text: modelData.sampleID
                                label.color: measureList.rowForeground
                            },
                            EntityListDelegateItem {
                                Layout.preferredWidth: 130
                                Layout.preferredHeight: 50
                                color: measureList.rowBackgroundHover
                                label.text: fmt(modelData.sampleValue)
                                label.color: measureList.rowForeground
                            },
                            EntityListDelegateItem {
                                Layout.preferredWidth: 130
                                Layout.preferredHeight: 50
                                color: measureList.rowBackgroundHover
                                label.text: fmt(modelData.value)
                                label.color: measureList.rowForeground
                            },
                            EntityListDelegateItem {
                                Layout.preferredWidth: 130
                                Layout.preferredHeight: 50
                                color: measureList.rowBackgroundHover
                                label.text: fmt(modelData.absError)
                                label.color: measureList.rowForeground
                            },
                            EntityListDelegateItem {
                                Layout.preferredWidth: 170
                                Layout.preferredHeight: 50
                                color: measureList.rowBackgroundHover
                                label.text: fmt(modelData.percentAbsoluteError)
                                label.color: measureList.rowForeground
                            },
                            Text {
                                Layout.fillWidth: true
                            }
                        ]
                    }
                }
            ]
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 5

        GofMeasureList {
            sectionTitle: "Typical patient"
            gofData: pop
        }

        GofMeasureList {
            sectionTitle: "A priori"
            gofData: apr
        }

        GofMeasureList {
            sectionTitle: "A posteriori"
            gofData: apo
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
