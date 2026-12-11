// ------------------------------------------------------------
// StockController —— 三个 Worker 的信号桥，QML 暴露给 UI
// 自身在主线程；Worker 全 moveToThread + QueuedConnection
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_APP_STOCK_CONTROLLER_H
#define GOLD_DIGGER_APP_STOCK_CONTROLLER_H

#include <QObject>
#include "../domain/StockQuote.h"

class StockWorker;
class ParseWorker;
class DbWorker;
class QThread;

class StockController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool dbReady READ isDbReady NOTIFY dbReadyChanged)
public:
    explicit StockController(QObject *parent = nullptr);
    ~StockController() override;

    void startAll();
    void stopAll();

    bool isDbReady() const { return m_dbReady; }

public slots:
    void startPolling(const QString &code, int intervalMs = 1888);
    void stopPolling();

signals:
    void quoteUpdated(const StockQuote &quote);
    void statusMessage(const QString &msg);
    void errorMessage(const QString &msg);
    void dbReadyChanged();

private:
    StockWorker *m_stock  = nullptr;
    ParseWorker *m_parse  = nullptr;
    DbWorker    *m_db     = nullptr;
    QThread     *m_tStock = nullptr;
    QThread     *m_tParse = nullptr;
    QThread     *m_tDb    = nullptr;
    bool         m_dbReady = false;
};

#endif
