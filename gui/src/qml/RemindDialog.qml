import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material
import "controls" as C

import org.streetpea.chiaking

Dialog {
    id: dialog
    property alias text: label.text
    property var remotePlay
    property var callback
    property bool newDialogOpen: false
    property Item restoreFocusItem
    parent: Overlay.overlay
    x: Math.round((root.width - width) / 2)
    y: Math.round((root.height - height) / 2)
    modal: true
    Material.roundedScale: Material.MediumScale
    function focusAnswer() {
        yesButton.forceActiveFocus(Qt.TabFocusReason);
    }
    onOpened: focusAnswer()
    onAccepted: {
        newDialogOpen = true;
        restoreFocus();
        callback();
    }
    onRejected: {
        if(dialog.remotePlay)
            Chiaki.settings.remotePlayAsk = false;
        else
            Chiaki.settings.addSteamShortcutAsk = false;
    }
    onClosed: {
        if(newDialogOpen)
            return;
        restoreFocus();
        if(!remotePlay && Chiaki.settings.remotePlayAsk)
        {
            if(!Chiaki.settings.psnRefreshToken || !Chiaki.settings.psnAuthToken || !Chiaki.settings.psnAuthTokenExpiry || !Chiaki.settings.psnAccountId)
                root.showRemindDialog(qsTr("Remote Play via PSN"), qsTr("Would you like to connect to PSN?\nThis enables:\n- Automatic registration\n- Playing outside of your home network without port forwarding?") + "\n\n" + qsTr("(Note: If you select no now and want to do this later, go to the Config section of the settings.)"), true, () => root.showPSNTokenDialog(false));
            else
                Chiaki.settings.remotePlayAsk = false;
        }
    }

    function restoreFocus() {
        if (restoreFocusItem)
            restoreFocusItem.forceActiveFocus(Qt.TabFocusReason);
        restoreFocusItem = null;
    }

    Component.onCompleted: {
        header.horizontalAlignment = Text.AlignHCenter;
        // Qt 6.6: Workaround dialog background becoming immediately transparent during close animation
        header.background = null;
    }

    component AnswerFocus: Rectangle {
        anchors.fill: parent
        radius: 10
        color: "transparent"
        border.width: 2
        border.color: "white"
        visible: parent.activeFocus
    }

    ColumnLayout {
        spacing: 20

        Label {
            id: label
        }

        RowLayout {
            Layout.alignment: Qt.AlignCenter
            Keys.onEscapePressed: dialog.reject()
            Keys.onYesPressed: dialog.close()
            Keys.onPressed: (event) => {
                const choices = [yesButton, noButton, laterButton];
                const index = choices.findIndex(button => button.activeFocus);
                if (index < 0)
                    return;
                let step = 0;
                switch (event.key) {
                case Qt.Key_Up:
                case Qt.Key_Left: step = -1; break;
                case Qt.Key_Down:
                case Qt.Key_Right: step = 1; break;
                case Qt.Key_Return:
                case Qt.Key_Enter:
                    event.accepted = true;
                    choices[index].click();
                    return;
                default: return;
                }
                event.accepted = true;
                choices[(index + step + choices.length) % choices.length].forceActiveFocus(Qt.TabFocusReason);
            }
            spacing: 20

            Button {
                id: yesButton
                AnswerFocus {}
                text: qsTr("Yes")
                Material.background: Material.accent
                flat: true
                leftPadding: 50
                onClicked: dialog.accept()
                Material.roundedScale: Material.SmallScale

                Image {
                    anchors {
                        left: parent.left
                        verticalCenter: parent.verticalCenter
                        leftMargin: 12
                    }
                    width: 28
                    height: 28
                    sourceSize: Qt.size(width, height)
                    source: root.controllerButton("cross")
                }
            }

            Button {
                id: noButton
                AnswerFocus {}
                Material.background: Material.accent
                text: qsTr("No")
                flat: true
                leftPadding: 50
                onClicked: dialog.reject()
                Material.roundedScale: Material.SmallScale

                Image {
                    anchors {
                        left: parent.left
                        verticalCenter: parent.verticalCenter
                        leftMargin: 12
                    }
                    width: 28
                    height: 28
                    sourceSize: Qt.size(width, height)
                    source: root.controllerButton("moon")
                }
            }

            Button {
                id: laterButton
                AnswerFocus {}
                Material.background: Material.accent
                text: qsTr("Remind Me Later")
                flat: true
                leftPadding: 50
                onClicked: dialog.close()
                Material.roundedScale: Material.SmallScale

                Image {
                    anchors {
                        left: parent.left
                        verticalCenter: parent.verticalCenter
                        leftMargin: 12
                    }
                    width: 28
                    height: 28
                    sourceSize: Qt.size(width, height)
                    source: root.controllerButton("pyramid")
                }
            }
        }
    }
}