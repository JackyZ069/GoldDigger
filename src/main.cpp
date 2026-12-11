// ------------------------------------------------------------
// GoldDigger V2 入口
// ------------------------------------------------------------
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QIcon>
#include <QStandardPaths>
#include <QQmlContext>

#include "app/StockController.h"
#include "domain/StockQuote.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("GoldDigger");
    app.setApplicationVersion(QT_STRINGIFY(PROJECT_VERSION));
    app.setOrganizationName("GoldDigger");

    QQuickStyle::setStyle("Basic");

    // 注册跨线程传递的类型
    qRegisterMetaType<StockQuote>("StockQuote");

    QQmlApplicationEngine engine;

    // 实例化 Controller，暴露给 QML（以后再拆）
    StockController controller;
    controller.startAll();
    engine.rootContext()->setContextProperty("controller", &controller);

    const QUrl url(QStringLiteral("qrc:/GoldDigger/Main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
