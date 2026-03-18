import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import "qml"

ApplicationWindow {
    width: 1200
    height: 820
    visible: true
    title: qsTr("unixSockApp")
    color: themeManager.windowBackground

    palette.window: themeManager.windowBackground
    palette.base: themeManager.panelBackground
    palette.button: themeManager.panelBackground
    palette.windowText: themeManager.textPrimary
    palette.text: themeManager.textPrimary
    palette.buttonText: themeManager.textPrimary
    palette.highlight: themeManager.accentColor
    palette.highlightedText: "#FFFFFF"

    ColumnLayout {
        anchors.fill: parent

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            TabBar {
                id: rootTabs
                Layout.fillWidth: true

                TabButton { text: "Client" }
                TabButton { text: "Server" }
            }

            ToolButton {
                text: themeManager.darkMode ? "\u2600" : "\u263E"
                font.pixelSize: 18
                hoverEnabled: true
                ToolTip.visible: hovered
                ToolTip.text: themeManager.darkMode ? "Переключить на светлую тему" : "Переключить на тёмную тему"
                onClicked: themeManager.toggleTheme()
            }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: rootTabs.currentIndex

            ClientTab {
                Layout.fillWidth: true
                Layout.fillHeight: true
                tabsModel: clientTabsModel
                historyModel: requestHistoryModel
                historyProxyModel: requestHistoryProxyModel
            }

            ServerTab {
                Layout.fillWidth: true
                Layout.fillHeight: true
                socketServer: unixSocketServer
            }
        }
    }
}
