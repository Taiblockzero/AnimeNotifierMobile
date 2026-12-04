import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AnimeNotifierMobile

Window {
    id: root
    width: 380
    height: 680
    visible: true
    title: "Anime Notifier"
    color: "#121212"

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: AuthManager.isAuthenticated ? searchesPage : loginPage
    }

    Connections {
        target: AuthManager
        function onIsAuthenticatedChanged() {
            if (AuthManager.isAuthenticated) {
                stackView.replace(searchesPage)
            } else {
                stackView.replace(loginPage)
            }
        }
    }

    // --- LOGIN SCREEN ---
    Component {
        id: loginPage

        Item {
            ColumnLayout {
                anchors.centerIn: parent
                width: parent.width - 48
                spacing: 16

                Text {
                    text: "Anime Notifier"
                    font.pixelSize: 26
                    font.bold: true
                    color: "#FFFFFF"
                    Layout.alignment: Qt.AlignHCenter
                    Layout.bottomMargin: 8
                }

                TextField {
                    id: emailField
                    placeholderText: "Email"
                    placeholderTextColor: "#777777"
                    color: "#FFFFFF"
                    font.pixelSize: 16
                    inputMethodHints: Qt.ImhEmailCharactersOnly | Qt.ImhNoAutoUppercase
                    Layout.fillWidth: true

                    background: Rectangle {
                        color: "#1E1E1E"
                        radius: 8
                        border.color: emailField.activeFocus ? "#3B82F6" : "#333333"
                        border.width: 1
                    }
                }

                TextField {
                    id: passwordField
                    placeholderText: "Password"
                    placeholderTextColor: "#777777"
                    color: "#FFFFFF"
                    font.pixelSize: 16
                    echoMode: TextInput.Password
                    Layout.fillWidth: true

                    background: Rectangle {
                        color: "#1E1E1E"
                        radius: 8
                        border.color: passwordField.activeFocus ? "#3B82F6" : "#333333"
                        border.width: 1
                    }

                    onAccepted: loginButton.clicked()
                }

                Text {
                    text: AuthManager.errorMessage
                    color: "#EF4444"
                    font.pixelSize: 14
                    wrapMode: Text.WordWrap
                    visible: text !== ""
                    Layout.fillWidth: true
                }

                Button {
                    id: loginButton
                    text: AuthManager.isLoading ? "Signing in..." : "Sign In"
                    enabled: !AuthManager.isLoading && emailField.text.trim() !== "" && passwordField.text !== ""
                    Layout.fillWidth: true
                    Layout.preferredHeight: 48

                    background: Rectangle {
                        color: !parent.enabled ? "#1E3A8A" : (parent.down ? "#1D4ED8" : "#2563EB")
                        radius: 8
                    }

                    contentItem: Text {
                        text: parent.text
                        color: parent.enabled ? "#FFFFFF" : "#93C5FD"
                        font.bold: true
                        font.pixelSize: 16
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }

                    onClicked: AuthManager.login(emailField.text.trim(), passwordField.text)
                }
            }
        }
    }

    // --- ACTIVE SEARCHES SCREEN ---
    Component {
        id: searchesPage

        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 12

                RowLayout {
                    Layout.fillWidth: true

                    Text {
                        text: "Active Searches"
                        font.pixelSize: 22
                        font.bold: true
                        color: "#FFFFFF"
                        Layout.fillWidth: true
                    }

                    Button {
                        text: "Logout"
                        onClicked: AuthManager.logout()

                        background: Rectangle {
                            color: parent.down ? "#333333" : "#1E1E1E"
                            radius: 8
                            border.color: "#333333"
                            border.width: 1
                        }

                        contentItem: Text {
                            text: parent.text
                            color: "#A3A3A3"
                            font.pixelSize: 13
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    TextField {
                        id: inputField
                        placeholderText: "Type anime title..."
                        placeholderTextColor: "#777777"
                        color: "#FFFFFF"
                        Layout.fillWidth: true
                        font.pixelSize: 16

                        background: Rectangle {
                            color: "#1E1E1E"
                            radius: 8
                            border.color: inputField.activeFocus ? "#3B82F6" : "#333333"
                            border.width: 1
                        }

                        onAccepted: {
                            if (inputField.text !== "") {
                                SearchModel.addSearch(inputField.text)
                                inputField.text = ""
                            }
                        }
                    }

                    Button {
                        text: "Add"
                        Layout.preferredHeight: inputField.height

                        background: Rectangle {
                            color: parent.down ? "#1D4ED8" : "#2563EB"
                            radius: 8
                        }

                        contentItem: Text {
                            text: parent.text
                            color: "#FFFFFF"
                            font.bold: true
                            font.pixelSize: 15
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }

                        onClicked: {
                            if (inputField.text !== "") {
                                SearchModel.addSearch(inputField.text)
                                inputField.text = ""
                            }
                        }
                    }
                }

                ListView {
                    id: listView
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 8
                    model: SearchModel

                    delegate: Rectangle {
                        width: listView.width
                        height: 52
                        color: "#1E1E1E"
                        radius: 8

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 16
                            anchors.rightMargin: 12

                            Text {
                                text: model.title
                                color: "#E0E0E0"
                                font.pixelSize: 16
                                Layout.fillWidth: true
                                elide: Text.ElideRight
                            }

                            Button {
                                text: "✕"
                                Layout.preferredWidth: 32
                                Layout.preferredHeight: 32

                                background: Rectangle {
                                    color: parent.down ? "#7F1D1D" : "transparent"
                                    radius: 16
                                }

                                contentItem: Text {
                                    text: parent.text
                                    color: "#EF4444"
                                    font.pixelSize: 16
                                    font.bold: true
                                    horizontalAlignment: Text.AlignHCenter
                                    verticalAlignment: Text.AlignVCenter
                                }

                                onClicked: {
                                    SearchModel.removeSearch(index)
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}