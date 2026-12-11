// ------------------------------------------------------------
// DbWorker —— SQLite 读写
// 每个连接只属于自己的线程；WAL 模式让其他 Worker 可并发读
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_SERVICES_DB_WORKER_H
#define GOLD_DIGGER_SERVICES_DB_WORKER_H

#include <QObject>
#include "../domain/StockQuote.h"

class DbWorker : public QObject
{
    Q_OBJECT
public:
    explicit DbWorker(QObject *parent = nullptr);
    ~DbWorker() override;

public slots:
    void openDatabase(const QString &dbPath);
    void upsertQuote(const StockQuote &quote);

signals:
    void dbReady();
    void dbError(const QString &msg);
    void quoteUpserted(const StockQuote &quote);

private:
    QString m_connectionName;
    bool    m_ready = false;
};

#endif
