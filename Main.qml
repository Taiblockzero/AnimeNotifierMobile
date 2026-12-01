import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    id: root
    width: 380
    height: 680
    visible: true
    title: "Anime Notifier"
    color: "#121212" // Dark mode background

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        // Header Title
        Text {
            text: "Active Searches"
            font.pixelSize: 22
            font.bold: true
            color: "#FFFFFF"
            Layout.alignment: Qt.AlignLeft
        }

        // Search Input Bar (TextField + Add Button)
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

                // Pressing Enter/Return adds the title
                onAccepted: {
                    if (inputField.text !== "") {
                        searchModel.addSearch(inputField.text)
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
                        searchModel.addSearch(inputField.text)
                        inputField.text = ""
                    }
                }
            }
        }

        // Active Anime List View
        ListView {
            id: listView
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 8

            // Bind directly to the C++ SearchListModel
            model: searchModel

            delegate: Rectangle {
                width: listView.width
                height: 52
                color: "#1E1E1E"
                radius: 8

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 16
                    anchors.rightMargin: 12

                    // Title bound to C++ TitleRole ('title')
                    Text {
                        text: model.title
                        color: "#E0E0E0"
                        font.pixelSize: 16
                        Layout.fillWidth: true
                        elide: Text.ElideRight
                    }

                    // Delete Button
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
                            searchModel.removeSearch(index)
                        }
                    }
                }
            }
        }
    }
}