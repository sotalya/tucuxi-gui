import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

import ezechiel 1.0

DialogBase {
    title: "Goodness of Fit"
    width: 400
    height: 250
    property var self
    property var gofPop
    property var gofApr
    property var gofApo
    property string unitString: gofApo && gofApo.unit ? gofApo.unit : (gofApr && gofApr.unit ? gofApr.unit : (gofPop && gofPop.unit ? gofPop.unit : ""))

    function init(pop, apr, apo) {
        gofPop = pop;
        gofApr = apr;
        gofApo = apo;
        self = this
    }

    function fmt(value) {
        return value.toFixed(2);
    }

    component ValText: Text {
        font.family: "monospace"
        horizontalAlignment: Text.AlignRight
        Layout.preferredWidth: 80
    }

    ColumnLayout {

        GridLayout {
            columns: 4

            Text { text: "Stat" }

            Text { text: "Typ. patient"; horizontalAlignment: Text.AlignRight; Layout.preferredWidth: 80 }
            Text { text: "A priori"; horizontalAlignment: Text.AlignRight; Layout.preferredWidth: 80 }
            Text { text: "A posteriori"; horizontalAlignment: Text.AlignRight; Layout.preferredWidth: 80 }

            EntityLabel {
                text: "MAPE:"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            ValText { text: gofPop ? fmt(gofPop.MAPE) : "" }
            ValText { text: gofApr ? fmt(gofApr.MAPE) : "" }
            ValText { text: gofApo ? fmt(gofApo.MAPE) : "" }

            EntityLabel {
                text: "R2:"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            ValText { text: gofPop ? fmt(gofPop.r2) : "" }
            ValText { text: gofApr ? fmt(gofApr.r2) : "" }
            ValText { text: gofApo ? fmt(gofApo.r2) : "" }

            EntityLabel {
                text: "MSE" + (unitString ? " ((" + unitString + ")\u00B2)" : "") + ":"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            ValText { text: gofPop ? fmt(gofPop.MSE) : "" }
            ValText { text: gofApr ? fmt(gofApr.MSE) : "" }
            ValText { text: gofApo ? fmt(gofApo.MSE) : "" }

            EntityLabel {
                text: "RMSE" + (unitString ? " (" + unitString + ")" : "") + ":"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            ValText { text: gofPop ? fmt(gofPop.RMSE) : "" }
            ValText { text: gofApr ? fmt(gofApr.RMSE) : "" }
            ValText { text: gofApo ? fmt(gofApo.RMSE) : "" }

            EntityLabel {
                text: "MAE" + (unitString ? " (" + unitString + ")" : "") + ":"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            ValText { text: gofPop ? fmt(gofPop.MAE) : "" }
            ValText { text: gofApr ? fmt(gofApr.MAE) : "" }
            ValText { text: gofApo ? fmt(gofApo.MAE) : "" }

            EntityLabel {
                text: "RMSLE:"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            ValText { text: gofPop ? fmt(gofPop.RMSLE) : "" }
            ValText { text: gofApr ? fmt(gofApr.RMSLE) : "" }
            ValText { text: gofApo ? fmt(gofApo.RMSLE) : "" }

            EntityLabel {
                text: "RRMSE:"
                Layout.preferredWidth: 100
                tooltipText: ToolTips.covariateDialog.type
            }

            ValText { text: gofPop ? fmt(gofPop.RRMSE) : "" }
            ValText { text: gofApr ? fmt(gofApr.RRMSE) : "" }
            ValText { text: gofApo ? fmt(gofApo.RRMSE) : "" }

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
