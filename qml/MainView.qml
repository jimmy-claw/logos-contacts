import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root
    width: 800
    height: 600

    property var selectedContact: null

    RowLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 10

        // Left panel: Contacts list
        ColumnLayout {
            Layout.preferredWidth: 300
            Layout.fillHeight: true
            spacing: 10

            Text {
                text: "Contacts"
                font.pixelSize: 18
                font.bold: true
                color: "#212121"
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#fafafa"
                border.color: "#e0e0e0"
                border.width: 1
                radius: 4

                ListView {
                    id: contactList
                    anchors.fill: parent
                    anchors.margins: 5
                    clip: true
                    model: contactModule ? contactModule.getContacts().length : 0

                    delegate: Rectangle {
                        width: contactList.width - 10
                        height: 60
                        color: selectedContact && selectedContact.id === contactModule.getContacts()[index].id ? "#e3f2fd" : "#ffffff"
                        border.color: "#e0e0e0"
                        border.width: 1
                        radius: 4

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 10
                            spacing: 10

                            ColumnLayout {
                                Layout.fillWidth: true
                                Layout.fillHeight: true

                                Text {
                                    text: contactModule.getContacts()[index].name
                                    font.pixelSize: 14
                                    font.bold: true
                                    color: "#212121"
                                }

                                Text {
                                    text: contactModule.getContacts()[index].logosKey
                                    font.pixelSize: 11
                                    color: "#757575"
                                    elide: Text.ElideRight
                                }
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            onClicked: selectedContact = contactModule.getContacts()[index]
                        }
                    }
                }
            }
        }

        // Right panel: Add/View contact form
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 15

            Text {
                text: selectedContact ? "Edit Contact" : "Add New Contact"
                font.pixelSize: 18
                font.bold: true
                color: "#212121"
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: "#f5f5f5"
                border.color: "#e0e0e0"
                border.width: 1
                radius: 8

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 15

                    Text {
                        text: "Name"
                        font.pixelSize: 14
                        color: "#424242"
                    }

                    TextField {
                        id: nameInput
                        Layout.fillWidth: true
                        placeholderText: "Enter contact name"
                        text: selectedContact ? selectedContact.name : ""
                        readOnly: selectedContact !== null
                    }

                    Text {
                        text: "Logos Key"
                        font.pixelSize: 14
                        color: "#424242"
                    }

                    TextField {
                        id: keyInput
                        Layout.fillWidth: true
                        placeholderText: "Enter logos key"
                        text: selectedContact ? selectedContact.logosKey : ""
                        readOnly: selectedContact !== null
                    }

                    Item { Layout.fillHeight: true }

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 10

                        Button {
                            text: selectedContact ? "Delete" : "Add Contact"
                            Layout.preferredWidth: 150
                            onClicked: {
                                if (selectedContact) {
                                    contactModule.deleteContact(selectedContact.id)
                                    selectedContact = null
                                    nameInput.text = ""
                                    keyInput.text = ""
                                } else {
                                    if (nameInput.text && keyInput.text) {
                                        contactModule.addContact(nameInput.text, keyInput.text)
                                        nameInput.text = ""
                                        keyInput.text = ""
                                    }
                                }
                            }
                        }

                        Button {
                            text: "Clear"
                            Layout.preferredWidth: 100
                            visible: !selectedContact
                            onClicked: {
                                nameInput.text = ""
                                keyInput.text = ""
                            }
                        }

                        Item { Layout.fillWidth: true }
                    }
                }
            }
        }
    }
}
