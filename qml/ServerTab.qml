import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    property var socketServer

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: directoryField
                Layout.fillWidth: true
                placeholderText: "Socket directory, e.g. /tmp"
                text: socketServer ? socketServer.socketDirectory : ""
            }

            TextField {
                id: nameField
                Layout.fillWidth: true
                placeholderText: "Socket name, e.g. unix_socket_demo"
                text: socketServer ? socketServer.socketName : ""
            }

            Button {
                text: "Start"
                enabled: socketServer && !socketServer.running
                onClicked: {
                    socketServer.socketDirectory = directoryField.text
                    socketServer.socketName = nameField.text
                    socketServer.start()
                }
            }

            Button {
                text: "Stop"
                enabled: socketServer && socketServer.running
                onClicked: socketServer.stop()
            }
        }

        Label {
            Layout.fillWidth: true
            text: socketServer && socketServer.running ? "Status: running" : "Status: stopped"
            color: socketServer && socketServer.running ? themeManager.successColor : themeManager.errorColor
        }

        Label {
            Layout.fillWidth: true
            text: socketServer ? ("Socket path: " + socketServer.socketPath) : "Socket path:"
            color: themeManager.textPrimary
            wrapMode: Text.Wrap
        }

        Label {
            Layout.fillWidth: true
            visible: socketServer && socketServer.lastError.length > 0
            text: socketServer ? ("Error: " + socketServer.lastError) : ""
            color: themeManager.errorColor
            wrapMode: Text.Wrap
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            Label { text: "Default response:" }
            TextField {
                Layout.fillWidth: true
                placeholderText: "Used when no rule matched"
                text: socketServer ? socketServer.defaultResponse : ""
                onEditingFinished: {
                    if (socketServer) {
                        socketServer.defaultResponse = text
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 12

            GroupBox {
                title: "Rules: request contains -> response"
                Layout.fillWidth: true
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    RowLayout {
                        Layout.fillWidth: true

                        Button {
                            text: "+"
                            onClicked: {
                                if (socketServer && socketServer.rulesModel) {
                                    socketServer.rulesModel.addRule("", "")
                                }
                            }
                        }

                        Label {
                            text: socketServer && socketServer.rulesModel
                                ? ("Rules: " + socketServer.rulesModel.count)
                                : "Rules: 0"
                            color: themeManager.textSecondary
                        }
                    }

                    ListView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        spacing: 6
                        model: socketServer ? socketServer.rulesModel : null

                        delegate: RowLayout {
                            width: ListView.view.width
                            spacing: 6

                            TextField {
                                Layout.fillWidth: true
                                placeholderText: "Match text"
                                text: model.matchText
                                onEditingFinished: {
                                    if (socketServer && socketServer.rulesModel) {
                                        socketServer.rulesModel.setMatchText(index, text)
                                    }
                                }
                            }

                            TextField {
                                Layout.fillWidth: true
                                placeholderText: "Response text"
                                text: model.responseText
                                onEditingFinished: {
                                    if (socketServer && socketServer.rulesModel) {
                                        socketServer.rulesModel.setResponseText(index, text)
                                    }
                                }
                            }

                            Button {
                                text: "-"
                                onClicked: {
                                    if (socketServer && socketServer.rulesModel) {
                                        socketServer.rulesModel.removeRule(index)
                                    }
                                }
                            }
                        }
                    }
                }
            }

            GroupBox {
                title: "Server log"
                Layout.fillWidth: true
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    RowLayout {
                        Layout.fillWidth: true
                        Button {
                            text: "Clear"
                            onClicked: if (socketServer) socketServer.clearLog()
                        }
                    }

                    ListView {
                        id: logView
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: socketServer ? socketServer.serverLog : []

                        delegate: Label {
                            width: logView.width
                            text: modelData
                            wrapMode: Text.Wrap
                            color: themeManager.textPrimary
                        }
                    }
                }
            }
        }
    }
}
