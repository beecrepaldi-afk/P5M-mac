import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Material

import org.streetpea.chiaking

import "controls" as C

DialogView {

    buttonText: {
        if(deleteBox.visible && deleteBox.checked)
            qsTr("Delete Profile")
        else if(profileName.visible)
            qsTr("Create Profile")
        else
            qsTr("Switch Profile")
    }
    buttonEnabled: {
        if(deleteBox.visible && deleteBox.checked)
            true
        else if(profileName.visible)
            profileName.text.trim();
        else
            !(profileComboBox.selectedProfile == "default" && Chiaki.settings.currentProfile == "") && profileComboBox.selectedProfile != Chiaki.settings.currentProfile
    }
    onAccepted: {
        if(deleteBox.visible && deleteBox.checked)
            Chiaki.settings.deleteProfile(profileComboBox.selectedProfile)
        else if(profileName.visible)
            Chiaki.settings.currentProfile = profileName.text.trim()
        else
            Chiaki.settings.currentProfile = profileComboBox.selectedProfile == "default" ? "" : profileComboBox.selectedProfile
        stack.pop()
        
    }

    Item {
        GridLayout {
            anchors {
                top: parent.top
                horizontalCenter: parent.horizontalCenter
                topMargin: 50
            }
            columns: 2
            rowSpacing: 10
            columnSpacing: 20

            Label {
                Layout.alignment: Qt.AlignRight
                text: qsTr("User Profile:")
            }

            C.ComboBox {
                id: profileComboBox
                Layout.preferredWidth: 400
                firstInFocusChain: true
                readonly property var profiles: Chiaki.settings.profiles
                readonly property string selectedProfile: profiles[currentIndex] ?? ""
                readonly property bool creating: currentIndex >= 0 && currentIndex === profiles.length - 1
                model: profiles.map((name, index) => index === 0 ? qsTr("Default")
                    : index === profiles.length - 1 ? qsTr("Create Profile") : name)
                currentIndex: Math.max(0, profiles.indexOf(Chiaki.settings.currentProfile))
                lastInFocusChain: currentIndex === 0 || selectedProfile == Chiaki.settings.currentProfile
            }

            Label {
                text: qsTr("New Profile Name")
                visible: profileComboBox.creating
            }

            C.TextField {
                id: profileName
                visible: profileComboBox.creating
                Layout.preferredWidth: 400
                lastInFocusChain: true
            }

            Label {
                text: qsTr("Delete selected profile")
                visible: profileComboBox.currentIndex > 0 && !profileComboBox.creating && profileComboBox.selectedProfile != Chiaki.settings.currentProfile
            }

            C.CheckBox {
                id: deleteBox
                visible: profileComboBox.currentIndex > 0 && !profileComboBox.creating && profileComboBox.selectedProfile != Chiaki.settings.currentProfile
                lastInFocusChain: true
            }
        }
    }
}