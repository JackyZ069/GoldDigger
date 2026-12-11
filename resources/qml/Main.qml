// Main.qml — GoldDigger V2 根页面
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: root
    visible: true
    width: 960
    height: 640
    title: qsTr("GoldDigger")

    ColumnLayout {
        anchors.fill: parent
        spacing: 16
        padding: 24

        Label {
            text: qsTr("GoldDigger V2 — Qt6 + QML 脚手架已就绪")
            font.pixelSize: 20
            font.bold: true
        }

        Label {
            text: qsTr("下一步：在 src/services/StockWorker.cpp 和 src/services/ParseWorker.cpp 里填实现。")
            wrapMode: Text.WordWrap
            color: "#666"
        }

        RowLayout {
            Label { text: qsTr("股票代码 (sh/sz + 6位数字)：") }
            TextField { id: codeInput; text: "sh600036"; Layout.minimumWidth: 160 }
            Button {
                text: qsTr("开始抓取")
                onClicked: {
                    if (codeInput.text.trim() !== "")
                        controller.startPolling(codeInput.text.trim())
                }
            }
            Button {
                text: qsTr("停止")
                onClicked: controller.stopPolling()
            }
        }

        Label {
            id: statusLabel
            text: qsTr("(等 Worker 实现好之后会显示 statusMessage / errorMessage)")
            color: "#888"
            wrapMode: Text.WordWrap
        }

        Connections {
            target: controller
            function onStatusMessage(msg) { statusLabel.text = msg; statusLabel.color = "#1a7"; }
            function onErrorMessage(msg) { statusLabel.text = msg; statusLabel.color = "#c22"; }
            function onQuoteUpdated(q) {
                statusLabel.text = qsTr("%1  %.2f  %3%").arg(q.name).arg(q.currPrice).arg(q.riseFallPct, 0, 'f', 2);
                statusLabel.color = q.riseFallPct >= 0 ? "#c22" : "#1a7";
            }
        }
    }
}
