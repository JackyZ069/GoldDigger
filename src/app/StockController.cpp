#include "StockController.h"
#include "../services/StockWorker.h"
#include "../services/ParseWorker.h"
#include "../services/DbWorker.h"
#include "../domain/Schema.h"
#include <QStandardPaths>
#include <QDir>
#include <QThread>
#include <QMetaObject>

StockController::StockController(QObject *parent)
    : QObject(parent)
{
    m_stock = new StockWorker();
    m_parse = new ParseWorker();
    m_db    = new DbWorker();
    m_tStock = new QThread(this);
    m_tParse = new QThread(this);
    m_tDb    = new QThread(this);

    m_stock->moveToThread(m_tStock);
    m_parse->moveToThread(m_tParse);
    m_db->moveToThread(m_tDb);

    // 全链路 QueuedConnection
    connect(m_stock, &StockWorker::rawQuoteReceived,
            m_parse, &ParseWorker::parse, Qt::QueuedConnection);
    connect(m_parse, &ParseWorker::parsed,
            m_db, &DbWorker::upsertQuote, Qt::QueuedConnection);
    connect(m_db, &DbWorker::quoteUpserted,
            this, &StockController::quoteUpdated, Qt::QueuedConnection);

    // 错误统一汇聚（跨线程）
    connect(m_stock, &StockWorker::networkError,
            this, &StockController::errorMessage, Qt::QueuedConnection);
    connect(m_parse, &ParseWorker::parseError,
            this, &StockController::errorMessage, Qt::QueuedConnection);
    connect(m_db,    &DbWorker::dbError,
            this, &StockController::errorMessage, Qt::QueuedConnection);

    // dbReady
    connect(m_db, &DbWorker::dbReady, this, [this] {
        m_dbReady = true;
        emit dbReadyChanged();
        emit statusMessage(tr("数据库就绪"));
    }, Qt::QueuedConnection);
}

StockController::~StockController() { stopAll(); }

void StockController::startAll()
{
    m_tDb->start();
    m_tParse->start();
    m_tStock->start();

    QString dbDir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    QDir().mkpath(dbDir);
    QString dbPath = dbDir + "/" + Schema::dbFileName();
    QMetaObject::invokeMethod(m_db, "openDatabase",
                              Qt::QueuedConnection,
                              Q_ARG(QString, dbPath));
}

void StockController::stopAll()
{
    stopPolling();
    for (auto *t : {m_tStock, m_tParse, m_tDb}) {
        if (t && t->isRunning()) {
            t->quit();
            t->wait(3000);
            if (t->isRunning()) t->terminate();
        }
    }
}

void StockController::startPolling(const QString &code, int intervalMs)
{
    QMetaObject::invokeMethod(m_stock, "startPolling",
                              Qt::QueuedConnection,
                              Q_ARG(QString, code),
                              Q_ARG(int, intervalMs));
    emit statusMessage(tr("开始抓取 %1").arg(code));
}

void StockController::stopPolling()
{
    QMetaObject::invokeMethod(m_stock, "stopPolling", Qt::QueuedConnection);
    emit statusMessage(tr("已停止"));
}
