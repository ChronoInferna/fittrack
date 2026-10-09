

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
    width: 1024
    height: 768
    color: "#a6a6a6"

    Rectangle {
        id: header
        width: 1024
        height: 77
        color: "#ffffff"
        anchors.top: parent.top
        anchors.topMargin: 0
        anchors.horizontalCenter: parent.horizontalCenter

        RowLayout {
            id: signedOutButtons
            width: 363
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.leftMargin: 20
            anchors.topMargin: 8
            anchors.bottomMargin: 14
            uniformCellSizes: false
            spacing: 30
        }

        RowLayout {
            id: rowLayout
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.leftMargin: 20
            anchors.topMargin: 12
            spacing: 15
            Button {
                id: signUpButton
                text: qsTr("Sign Up")
                scale: 1
                highlighted: false
                font.pointSize: 12
                flat: false
                Layout.preferredWidth: 100
                Layout.preferredHeight: 50
            }

            Button {
                id: logInButton
                text: qsTr("Log In")
                font.pointSize: 12
                Layout.preferredWidth: 100
                Layout.preferredHeight: 50
            }
        }
    }

    Image {
        id: image
        height: 200
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.leftMargin: 300
        anchors.rightMargin: 300
        anchors.bottomMargin: 300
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
