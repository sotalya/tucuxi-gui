import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import guiutils.qml.styles
import guiutils.qml.controls
import ezechiel

Rectangle {
    id: dosagePanel
    property int index: -1
    property int status: Status.invalid
    property bool enabled: false

    property var routes

    property var routeobjs: routes ? routes.objlist : 0

    property var routesName: []

    onRouteobjsChanged: {
        routesName = [];
        if (!routeobjs) {
            return;
        }
        for (var i = 0; i < routeobjs.length; ++i) {
            routesName[i] = routeobjs[i].label;
        }
    }

    signal currentIndexChanged(int index)
    signal reset

    function fullyValid(modelData) {
        if (modelData.uncastedValues.isEmpty()) {
            return true;
        }
        for (var i = 0; i < modelData.uncastedValues.size(); i++) {
            if (!modelData.uncastedValues.at(i).validated) {
                return false;
            }
        }
        return true;
    }

    function colorData(modelData) {
        for (var i = 0; i < modelData.uncastedValues.size(); i++) {
            if (!modelData.uncastedValues.at(i).ispartiallycasted) {
                return Style.table.background.uncasted;
            }
        }
        return Style.table.background.partiallyCasted;
    }

    onIndexChanged: {
        currentIndexChanged(index);
    }

    anchors.fill: parent
    color: Style.table.background.table

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 5

        EntityTitle {
            id: dosagesListExpandHeader
            label.text: qsTr("Dosages History")
            tooltipText: ToolTips.dosageTab.dosageHistoryTitle
        }

        //DosageList
        EntityList {
            id: dosageList

            visible: dosagesListExpandHeader.expanded

            columnlayout.children: [
                //DosageList header
                RowLayout {
                    spacing: 2

                    EntityListHeaderItem {
                        Layout.preferredWidth: 115
                        label.text: qsTr("From")
                        tooltipText: ToolTips.dosageTab.from
                    }
                    EntityListHeaderItem {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 85
                        label.text: qsTr("To")
                        tooltipText: ToolTips.dosageTab.to
                    }
                    EntityListHeaderItem {
                        label.text: qsTr("Dose")
                        tooltipText: ToolTips.dosageTab.dose
                    }
                    EntityListHeaderItem {
                        label.text: qsTr("Interval")
                        tooltipText: ToolTips.dosageTab.interval
                    }
                    EntityListHeaderItem {
                        label.text: qsTr("Infusion")
                        tooltipText: ToolTips.dosageTab.infusion
                    }
                    EntityListHeaderImage {
                        objectName: "addDosage"
                        image.source: dosageTabController.canHaveMoreDosages ? "qrc:/icons/buttons/add.png" : ""
                        mousearea.onClicked: {
                            dosageTabController.addDosage();
                            dosageListView.currentIndex = dosageListView.count - 1;
                            var model = interpretation.drugResponseAnalysis.treatment.dosages.objlist[dosageListView.currentIndex];
                            dosageDialog.exec(model, routes, routesName, true, false);
                        }

                        tooltipText: ToolTips.dosageTab.add
                    }
                },
                EntityHeaderEnd {
                    visible: true
                    objectName: "dosageTab"
                },

                //DosageList view
                EntityListView {
                    id: dosageListView

                    property var dosages: interpretation.drugResponseAnalysis.treatment.dosages
                    model: dosages.objlist

                    delegate: EntityListDelegate {
                        id: dosageListDelegate

                        property var selected_model: model

                        property color rowBg: fullyValid(modelData) ? (mousearea.hovered ? dosageList.rowBackgroundHover : (ListView.isCurrentItem ? dosageList.rowBackgroundSelected : dosageList.rowBackground)) : colorData(modelData)

                        property color rowFg: mousearea.hovered ? dosageList.rowForegroundHover : (ListView.isCurrentItem ? dosageList.rowForegroundSelected : dosageList.rowForeground)

                        mousearea.onClicked: {
                            dosageListDelegate.ListView.view.currentIndex = index;
                            currentIndexChanged(index);
                        }
                        rowlayout.children: [
                            EntityListDelegateItem {
                                Layout.preferredWidth: 115
                                color: dosageListDelegate.rowBg
                                label.text: modelData.isAtSteadyState ? qsTr("steady state") : Qt.formatDateTime(modelData.applied, "dd/MM/yyyy hh:mm")
                                label.color: dosageListDelegate.rowFg
                            },
                            EntityListDelegateItem {
                                Layout.preferredWidth: 115
                                color: dosageListDelegate.rowBg
                                label.text: modelData.isAtSteadyState ? qsTr("steady state") : Qt.formatDateTime(modelData.endtime, "dd/MM/yyyy hh:mm")
                                label.color: dosageListDelegate.rowFg
                            },
                            EntityListDelegateItem {
                                visible: modelData.dosageType === 0
                                Layout.fillWidth: true
                                color: dosageListDelegate.rowBg
                                label.text: modelData.quantity.dbvalue + " " + modelData.quantity.unitstring
                                label.color: dosageListDelegate.rowFg
                            },
                            EntityListDelegateItem {
                                visible: modelData.dosageType === 0
                                Layout.preferredWidth: 85
                                color: dosageListDelegate.rowBg
                                label.text: modelData.dbinterval + " " + qsTr("hours")
                                label.color: dosageListDelegate.rowFg
                            },
                            EntityListDelegateItem {
                                visible: modelData.dosageType === 1
                                Layout.fillWidth: true
                                color: dosageListDelegate.rowBg
                                label.text: "WIP: Scheduled dosage type"
                                label.color: dosageListDelegate.rowFg
                            },
                            EntityListDelegateItem {
                                Layout.preferredWidth: 85
                                color: dosageListDelegate.rowBg
                                label.text: modelData.route.hasInfusion ? modelData.dbtinf + " " + qsTr("min") : "-"
                                label.color: dosageListDelegate.rowFg
                            },
                            EntityListImage {
                                objectName: "editDosage_" + index
                                image.source: "qrc:/icons/buttons/edit.png"
                                mousearea.onClicked: {
                                    dosageListView.currentIndex = index;
                                    dosageDialog.exec(modelData, routes, routesName, false, index == 0);
                                }
                                tooltipText: ToolTips.dosageTab.edit
                            },
                            EntityListImage {
                                objectName: "removeDosage_" + index
                                image.source: "qrc:/icons/buttons/remove.png"
                                mousearea.onClicked: {
                                    dosageTabController.removeDosage(index);
                                }
                                tooltipText: ToolTips.dosageTab.remove
                            }
                        ]
                    }

                    onCurrentIndexChanged: index = currentIndex
                    Component.onCompleted: reset.connect(clearSelection)

                    function clearSelection() {
                        currentIndex = -1;
                    }
                },
                UncastedListView {

                    Layout.preferredHeight: 300
                    Layout.minimumHeight: 150

                    values: dosageListView.currentItem ? (dosageListView.currentItem.selected_model ? (dosageListView.currentItem.selected_model.modelData.uncastedValues.size() > 0 ? dosageListView.currentItem.selected_model.modelData.uncastedValues : 0) : 0) : 0
                }
            ]
        }
    }

    DosageDialog {
        id: dosageDialog
        objectName: "dosageDialog"

        function exec(model, routes, routesName, bCreatingNewItem, allowSteadyState) {
            if (model) {
                var enableAtSteadyState = allowSteadyState || (bCreatingNewItem && (dosageTabController.getNbDosages() === 1));
                var disableAtSteadyState = !enableAtSteadyState; //((!allowSteadyState) && bCreatingNewItem && dosageTabController.getNbDosages() > 1);
                this.init(
                    model.quantity,
                    model.dbinterval,
                    model.route,
                    model.dbtinf,
                    ((!disableAtSteadyState && model.isAtSteadyState) ? model.steadyStateLastDoseDate : model.applied),
                    model.endtime,
                    model.hasEndDate,
                    model.isAtSteadyState,
                    routes,
                    routesName,
                    disableAtSteadyState,
                    interpretation.drugResponseAnalysis.drugModel.standardTreatment,
                    interpretation.drugResponseAnalysis.drugModel,
                    model.dosageType,
                    model.days,
                    model.doses
                );
                this.open(bCreatingNewItem);
            }
        }

        function applyChanges() {
            var appliedDate = this.getAppliedDate();
            var endDate = this.getEndDate();
            var idx = dosageListView.currentIndex;
            if (dosageTabController.checkModifiedDates(idx, appliedDate, endDate)) {
                dosageTabController.setDbValue(idx, this.getQuantity());
                dosageTabController.setDbInterval(idx, this.getInterval());
                dosageTabController.setDbTinf(idx, this.getInfusion());
                dosageTabController.setRouteValue(idx, this.getRoute());
                dosageTabController.setAppliedTime(idx, appliedDate);
                dosageTabController.setEndTime(idx, endDate);
                dosageTabController.setHasEndDate(idx, !this.isAtSteadyState() && this.hasEndDate());
                dosageTabController.setAtSteadyState(idx, this.isAtSteadyState(), this.getAppliedDate());
                dosageTabController.setType(idx, this.getType());
                dosageTabController.setSchedules(idx, this.getSchedules());
                dosageTabController.setWeekDays(idx, this.getWeekdays());
                dosageTabController.forceRefresh();
                this.showOverlappingMessage(false);
                return true;
            }
            this.showOverlappingMessage(true);
            return false;
        }

        function onUpdated(bApplied, bCreatingNewItem) {
            if (bCreatingNewItem && !bApplied) {
                dosageTabController.removeDosage(dosageListView.currentIndex);
            }
        }
    }
}
