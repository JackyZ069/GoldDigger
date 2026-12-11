#include "StockController.h"
#include "../services/StockWorker.h"
#include "../services/ParseWorker.h"
#include "../services/DbWorker.h"
#include "../domain/Schema.h"

#include <QStandardPaths>
#include <QDir>
#include <QDebug>

StockController::StockController(QObject *parent)
    : QObject(parent)
{
    // TODO 提醒：
    // QNetworkAccessManager / QTimer / QSqlDatabase 必须在 Worker 槽函数里创建，
    // 不能在 Worker 构造函数里——因为构造函数在主线程，moveToThread 还没生效。
    // 现在 StockWorker 和 ParseWorker 就是空壳，等你把它们实现好。

    m_stock = new StockWorker();
    m_parse = new ParseWorker();
    m_db    = new DbWorker();

    m_tStock = new QThread(this);
    m_tParse = new QThread(this);
    m_tDb    = new QThread(this);

    m_stock->moveToThread(m_tStock);
    m_parse->moveToThread(m_tParse);
    m_db->moveToThread(m_tDb);

    // --- 链路：StockWorker.rawQuoteReceived -> ParseWorker.parse ---
    connect(m_stock, &StockWorker::rawQuoteReceived,
            m_parse, &ParseWorker::parse,
            Qt::QueuedConnection);

    // --- 链路：ParseWorker.parsed -> DbWorker.upsertQuote ---
    connect(m_parse, &ParseWorker::parsed,
            m_db, &DbWorker::upsertQuote,
            Qt::QueuedConnection);

    // --- 链路：DbWorker 存完回发 -> StockController -> QML ---
    connect(m_db, &DbWorker::quoteUpserted,
            this, &StockController::quoteUpdated,
            Qt::QueuedConnection);

    // --- 错误统一汇聚 ---
    connect(m_stock, &StockWorker::networkError,
            this, &StockController::errorMessage, Qt::QueuedConnection);
    connect(m_parse, &ParseWorker::parseError,
            this, &StockController::errorMessage, Qt::QueuedConnection);
    connect(m_db, &DbWorker::dbError,
            this, &StockController::errorMessage, Qt::QueuedConnection);

    // --- dbReady 之后 StockWorker 才允许 startPolling（可选：更严格可以串信号）---
    connect(m_db, &DbWorker::dbReady,
            this, [this]{ emit statusMessage("数据库就绪"); },
            Qt::QueuedConnection);
}

StockController::~StockController()
{
    stopAll();
}

void StockController::startAll()
{
    m_tDb->start();
    m_tParse->start();
    m_tStock->start();

    // 等三个线程都进入事件循环后，把数据库打开
    // 使用 invokeMethod + QueuedConnection：保证在 DbWorker 线程里执行 openDatabase
    QString dbDir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir().mkpath(dbDir);
    QString dbPath = dbDir + "/" + Schema::dbFileName();
    QMetaObject::invokeMethod(m_db, "openDatabase",
                              Qt::QueuedConnection,
                              Q_ARG(QString, dbPath));
}

void StockController::stopAll()
{
    // 先停轮询
    stopPolling();

    // 再退线程事件循环
    for (auto *t : {m_tStock, m_tParse, m_tDb}) {
        if (t && t->isRunning()) {
            t->quit();
            t->wait(3000);   // 给 worker 时间把已排队的活干完
            if (t->isRunning()) t->terminate();
        }
    }
}

void StockController::startPolling(const QString &code, int intervalMs)
{
    // invokeMethod：保证在 StockWorker 线程里跑槽函数
    QMetaObject::invokeMethod(m_stock, "startPolling",
                              Qt::QueuedConnection,
                              Q_ARG(QString, code),
                              Q_ARG(int, intervalMs));
}

void StockController::stopPolling()
{
    QMetaObject::invokeMethod(m_stock, "stopPolling",
                              Qt::QueuedConnection);
}
