// Main.qml — GoldDigger V2 根页面
// 先跑起来，再往里拆 pages 和 components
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
            text: qsTr("下一步：在 src/services/ 里实现 StockWorker、ParseWorker、DbWorker；" +
                       "在 src/app/ 里实现 StockController；" +
                       "然后在这里把 UI 拆成 pages/ 和 components/。")
            wrapMode: Text.WordWrap
            color: "#666"
        }
    }
}
