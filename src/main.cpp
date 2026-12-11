// ------------------------------------------------------------
// GoldDigger V2 入口
// 只做一件事：加载 Main.qml，其他全交给 StockController
// ------------------------------------------------------------
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QIcon>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("GoldDigger");
    app.setApplicationVersion(QT_STRINGIFY(PROJECT_VERSION));
    app.setOrganizationName("GoldDigger");

    // 选一个 Qt Quick Controls 风格；Default 即可
    QQuickStyle::setStyle("Basic");

    QQmlApplicationEngine engine;

    // 加载 qt_add_qml_module 打包的 Main.qml
    const QUrl url(QStringLiteral("qrc:/GoldDigger/Main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
