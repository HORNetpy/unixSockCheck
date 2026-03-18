import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Item {
    id: root

    property var tabsModel
    property var historyModel
    property var historyProxyModel
    property int currentIndex: 0

    function safeCurrentIndex() {
        if (!tabsModel || tabsModel.count <= 0) {
            return 0
        }
        if (currentIndex < 0) {
            return 0
        }
        if (currentIndex >= tabsModel.count) {
            return tabsModel.count - 1
        }
        return currentIndex
    }

    function syncHistoryFilter() {
        if (!historyProxyModel || !tabsModel || tabsModel.count <= 0) {
            return
        }
        historyProxyModel.filterTabTitle = tabsModel.tabTitle(safeCurrentIndex())
    }

    Shortcut {
        sequence: "Ctrl+T"
        context: Qt.WindowShortcut
        enabled: root.visible
        onActivated: {
            if (!tabsModel) {
                return
            }
            const newIndex = tabsModel.addTab()
            currentIndex = newIndex
            tabList.currentIndex = newIndex
            syncHistoryFilter()
        }
    }

    Shortcut {
        sequence: "Ctrl+W"
        context: Qt.WindowShortcut
        enabled: root.visible
        onActivated: {
            if (!tabsModel) {
                return
            }
            tabsModel.removeTab(currentIndex)
            currentIndex = safeCurrentIndex()
            tabList.currentIndex = currentIndex
            syncHistoryFilter()
        }
    }

    onCurrentIndexChanged: syncHistoryFilter()

    Connections {
        target: tabsModel
        onCountChanged: {
            currentIndex = safeCurrentIndex()
            tabList.currentIndex = currentIndex
            syncHistoryFilter()
        }
        onDataChanged: syncHistoryFilter()
    }

    Component.onCompleted: syncHistoryFilter()

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            ListView {
                id: tabList
                Layout.fillWidth: true
                height: 36
                orientation: ListView.Horizontal
                clip: true
                spacing: 6
                model: tabsModel
                currentIndex: currentIndex

                delegate: Item {
                    id: tabDelegate
                    height: 32
                    width: 180
                    property bool editing: false

                    function commitRename() {
                        editing = false
                        if (tabsModel) {
                            tabsModel.renameTab(index, renameField.text)
                            root.syncHistoryFilter()
                        }
                    }

                    Rectangle {
                        anchors.fill: parent
                        radius: 6
                        border.color: ListView.isCurrentItem ? themeManager.accentColor : themeManager.borderColor
                        color: ListView.isCurrentItem
                            ? (themeManager.darkMode ? "#3B4754" : "#E3F2FD")
                            : themeManager.panelBackground

                        Label {
                            anchors.fill: parent
                            anchors.leftMargin: 10
                            anchors.rightMargin: 32
                            visible: !tabDelegate.editing
                            verticalAlignment: Text.AlignVCenter
                            text: model.title
                            elide: Text.ElideRight
                            color: themeManager.textPrimary
                        }

                        TextField {
                            id: renameField
                            anchors.fill: parent
                            anchors.leftMargin: 6
                            anchors.rightMargin: 32
                            visible: tabDelegate.editing
                            text: model.title
                            selectByMouse: true
                            onAccepted: tabDelegate.commitRename()
                            onEditingFinished: tabDelegate.commitRename()
                        }

                        ToolButton {
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            text: "x"
                            onClicked: {
                                if (tabsModel) {
                                    tabsModel.removeTab(index)
                                    currentIndex = safeCurrentIndex()
                                    tabList.currentIndex = currentIndex
                                    syncHistoryFilter()
                                }
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            anchors.rightMargin: 28
                            acceptedButtons: Qt.LeftButton
                            onClicked: {
                                tabList.currentIndex = index
                                currentIndex = index
                            }
                            onDoubleClicked: {
                                tabList.currentIndex = index
                                currentIndex = index
                                tabDelegate.editing = true
                                renameField.forceActiveFocus()
                                renameField.selectAll()
                            }
                        }
                    }
                }
            }

            Button {
                text: "+"
                onClicked: {
                    if (tabsModel) {
                        const newIndex = tabsModel.addTab()
                        currentIndex = newIndex
                        tabList.currentIndex = newIndex
                        syncHistoryFilter()
                    }
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 12

            StackLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                currentIndex: currentIndex

                Repeater {
                    model: tabsModel
                    delegate: ClientRequestView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        tab: model.tab
                    }
                }
            }

            GroupBox {
                title: "History"
                Layout.preferredWidth: 390
                Layout.fillHeight: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 8

                    Flow {
                        Layout.fillWidth: true
                        spacing: 8

                        CheckBox {
                            checked: historyProxyModel ? historyProxyModel.onlyCurrentTab : true
                            text: "Only active tab"
                            onToggled: {
                                if (historyProxyModel) {
                                    historyProxyModel.onlyCurrentTab = checked
                                    syncHistoryFilter()
                                }
                            }
                        }

                        CheckBox {
                            checked: historyProxyModel ? historyProxyModel.newestFirst : true
                            text: "Newest first"
                            onToggled: {
                                if (historyProxyModel) {
                                    historyProxyModel.newestFirst = checked
                                }
                            }
                        }

                        Label {
                            text: historyProxyModel && historyModel
                                ? ("Shown: " + historyProxyModel.count + " / Total: " + historyModel.count)
                                : "Shown: 0 / Total: 0"
                            color: themeManager.textSecondary
                            verticalAlignment: Text.AlignVCenter
                        }

                        Button {
                            text: "Clear"
                            onClicked: if (historyProxyModel) historyProxyModel.clear()
                        }
                    }

                    ListView {
                        id: historyList
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        clip: true
                        model: historyProxyModel
                        spacing: 6

                        delegate: Item {
                            width: historyList.width - 6
                            x: 3
                            height: historyCard.height + 2

                            Rectangle {
                                id: historyCard
                                anchors.left: parent.left
                                anchors.right: parent.right
                                anchors.top: parent.top
                                anchors.leftMargin: 2
                                anchors.rightMargin: 2
                                height: historyContent.height + 16
                                radius: 8
                                color: model.status === "ok"
                                    ? (themeManager.darkMode ? "#334236" : "#EDF8EE")
                                    : (model.status === "error"
                                        ? (themeManager.darkMode ? "#4A3434" : "#FDEEEE")
                                        : themeManager.cardBackground)
                                border.color: model.status === "ok"
                                    ? (themeManager.darkMode ? "#4C7052" : "#B9DFBD")
                                    : (model.status === "error"
                                        ? (themeManager.darkMode ? "#7D4C4C" : "#F3B5B5")
                                        : themeManager.borderColor)

                                Column {
                                    id: historyContent
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    anchors.top: parent.top
                                    anchors.margins: 8
                                    spacing: 4

                                    Row {
                                        width: parent.width
                                        Label {
                                            width: Math.max(0, parent.width - statusLabel.implicitWidth - 8)
                                            text: model.timestamp
                                            color: themeManager.textSecondary
                                            elide: Text.ElideRight
                                        }
                                        Label {
                                            id: statusLabel
                                            text: model.status
                                            color: model.status === "ok" ? themeManager.successColor : themeManager.errorColor
                                        }
                                    }

                                    Label {
                                        width: parent.width
                                        text: model.tabTitle + " | " + model.socketPath
                                        color: themeManager.textPrimary
                                        wrapMode: Text.Wrap
                                    }

                                    Label {
                                        width: parent.width
                                        text: "Req: " + model.request
                                        color: themeManager.textPrimary
                                        wrapMode: Text.Wrap
                                    }

                                    Label {
                                        width: parent.width
                                        text: "Res: " + model.response
                                        color: themeManager.textPrimary
                                        wrapMode: Text.Wrap
                                    }

                                    Label {
                                        text: "Duration: " + model.durationMs + " ms"
                                        color: themeManager.textSecondary
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
