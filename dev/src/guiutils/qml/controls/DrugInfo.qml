import QtQuick
import QtQuick.Controls

Flickable {
    id: flickable
    width: parent.width
    height: parent.height
    contentWidth: width
    contentHeight: drugInfoText.implicitHeight
    clip: true
    boundsMovement: Flickable.StopAtBounds

    Text {
        id: drugInfoText
        width: flickable.width
        wrapMode: Text.WordWrap
        textFormat: TextEdit.RichText
        font.family: "Helvetica"
        font.pointSize: 11
        color: "black"
        focus: true
        text: drugTabController.drugHtmlDescription;
    }

    ScrollBar.vertical: ScrollBar { }
}
