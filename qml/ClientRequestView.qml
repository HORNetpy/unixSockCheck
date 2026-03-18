import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root

    property var tab

    function sendCurrentRequest() {
        if (!tab || !tab.client || !tab.client.connected) {
            return
        }
        tab.client.send(requestArea.text)
    }

    Shortcut {
        sequence: "Ctrl+Return"
        context: Qt.WindowShortcut
        enabled: root.visible
        onActivated: root.sendCurrentRequest()
    }

    Shortcut {
        sequence: "Ctrl+Enter"
        context: Qt.WindowShortcut
        enabled: root.visible
        onActivated: root.sendCurrentRequest()
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 12

        RowLayout {
            Layout.fillWidth: true

            Button {
                text: "Server"
                visible: typeof unixSocketServer !== "undefined" && unixSocketServer.running
                hoverEnabled: true
                ToolTip.visible: hovered
                ToolTip.text: "Добавляет путь к собственному серверу"
                onClicked: {
                    if (!tab || !tab.client || typeof unixSocketServer === "undefined") {
                        return
                    }

                    const serverPath = unixSocketServer.socketPath
                    tab.client.socketPath = serverPath
                    socketPathField.text = serverPath
                }
            }

            Item { Layout.fillWidth: true }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TextField {
                id: socketPathField
                Layout.fillWidth: true
                placeholderText: "/tmp/unix_socket_demo"
                text: tab && tab.client ? tab.client.socketPath : ""
                onEditingFinished: {
                    if (tab && tab.client) {
                        tab.client.socketPath = text
                    }
                }
            }

            Button {
                text: "Connect"
                enabled: tab && tab.client && !tab.client.connected
                onClicked: {
                    tab.client.socketPath = socketPathField.text
                    tab.client.connectToServer()
                }
            }

            Button {
                text: "Disconnect"
                enabled: tab && tab.client && tab.client.connected
                onClicked: tab.client.disconnectFromServer()
            }
        }

        Label {
            Layout.fillWidth: true
            text: tab && tab.client && tab.client.connected ? "Status: connected" : "Status: disconnected"
            color: tab && tab.client && tab.client.connected ? themeManager.successColor : themeManager.errorColor
        }

        Label {
            Layout.fillWidth: true
            visible: tab && tab.client && tab.client.lastError.length > 0
            text: tab && tab.client ? ("Error: " + tab.client.lastError) : ""
            color: themeManager.errorColor
            wrapMode: Text.Wrap
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 12

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Label { text: "Request" }
                TextArea {
                    id: requestArea
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    wrapMode: TextEdit.Wrap
                    placeholderText: "Type request payload"
                    text: tab ? tab.requestDraft : ""
                    color: themeManager.textPrimary
                    placeholderTextColor: themeManager.textSecondary
                    background: Rectangle {
                        color: themeManager.panelBackground
                        border.color: themeManager.borderColor
                        radius: 6
                    }
                    onTextChanged: {
                        if (tab && tab.requestDraft !== text) {
                            tab.requestDraft = text
                        }
                    }
                }

                Button {
                    text: "Send"
                    enabled: tab && tab.client && tab.client.connected
                    onClicked: root.sendCurrentRequest()
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Label { text: "Response" }
                TextArea {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    readOnly: true
                    wrapMode: TextEdit.Wrap
                    text: tab && tab.client ? tab.client.lastResponse : ""
                    placeholderText: "Response will appear here"
                    color: themeManager.textPrimary
                    placeholderTextColor: themeManager.textSecondary
                    background: Rectangle {
                        color: themeManager.panelBackground
                        border.color: themeManager.borderColor
                        radius: 6
                    }
                }
            }
        }
    }
}
