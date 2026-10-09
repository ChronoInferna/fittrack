

/*
This is a UI file (.ui.qml) that is intended to be edited in Qt Design Studio only.
It is supposed to be strictly declarative and only uses a subset of QML. If you edit
this file manually, you might introduce QML code that is not supported by Qt Design Studio.
Check out https://doc.qt.io/qtcreator/creator-quick-ui-forms.html for details on .ui.qml files.
*/
import QtQuick
import QtQuick.Controls
import FitTrack
import QtQuick.Studio.DesignEffects
import QtQuick.Layouts

Rectangle {
    id: rectangle
    width: Constants.width
    height: Constants.height
    color: "#a6a6a6"

    Rectangle {
        id: header
        width: 1920
        height: 106
        color: "#ffffff"
        anchors.top: parent.top
        anchors.topMargin: 0
        anchors.horizontalCenter: parent.horizontalCenter

        RowLayout {
            id: signedOutButtons
            width: 548
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.leftMargin: 20
            anchors.topMargin: 20
            anchors.bottomMargin: 20
            uniformCellSizes: false
            spacing: 30
            Button {
                id: signUpButton
                text: qsTr("Sign Up")
                highlighted: false
                font.pointSize: 24
                flat: false
                Layout.preferredWidth: 261
                Layout.preferredHeight: 60
            }

            Button {
                id: logInButton
                text: qsTr("Log In")
                font.pointSize: 24
                Layout.preferredWidth: 261
                Layout.preferredHeight: 60
            }
        }
    }

    Image {
        id: image
        height: 313
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.leftMargin: 600
        anchors.rightMargin: 600
        anchors.bottomMargin: 519
        source: "images/TempLogo.png"
        sourceSize.height: 720
        sourceSize.width: 1152
        fillMode: Image.Stretch
    }
    states: [
        State {
            name: "clicked"
        }
    ]
}
