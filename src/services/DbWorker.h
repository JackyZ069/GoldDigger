// ------------------------------------------------------------
// DbWorker —— SQLite 读写
// 一个连接只属于一个线程（DbWorker 自己的线程）
// WAL 模式让其他 Worker 可以并发读
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_SERVICES_DB_WORKER_H
#define GOLD_DIGGER_SERVICES_DB_WORKER_H

#include <QObject>
#include "../domain/StockQuote.h"

class QSqlDatabase;

class DbWorker : public QObject
{
    Q_OBJECT
public:
    explicit DbWorker(QObject *parent = nullptr);
    ~DbWorker() override;

public slots:
    /// Worker 进线程后第一条消息：打开 / 建好库
    void openDatabase(const QString &dbPath);

    /// 存一条行情快照（code + timestamp 唯一；冲突就 REPLACE）
    void upsertQuote(const StockQuote &quote);

signals:
    void dbReady();
    void dbError(const QString &msg);
    void quoteUpserted(const StockQuote &quote);  // 存完再发回去给 Controller

private:
    QString m_connectionName;   // 每个线程唯一，比如 "DbWorker"
    bool    m_ready = false;

    // TODO: openDatabase() 里
    //   QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    //   设置 DatabaseName(dbPath)，open()
    //   执行 Schema::pragmas() 里的 PRAGMA
    //   执行 Schema::createQuoteTable()
    // upsertQuote() 用 QSqlQuery::prepare + bindValue，
    //   INSERT OR REPLACE INTO quote (code, name, ..., timestamp) VALUES (...)
};

#endif // GOLD_DIGGER_SERVICES_DB_WORKER_H
