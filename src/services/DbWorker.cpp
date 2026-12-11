#include "DbWorker.h"
#include "../domain/Schema.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

DbWorker::DbWorker(QObject *parent)
    : QObject(parent)
    , m_connectionName(QStringLiteral("DbWorker-%1").arg(quintptr(this)))
{}

DbWorker::~DbWorker()
{
    if (QSqlDatabase::contains(m_connectionName))
        QSqlDatabase::removeDatabase(m_connectionName);
}

void DbWorker::openDatabase(const QString &dbPath)
{
    auto db = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    db.setDatabaseName(dbPath);
    if (!db.open()) {
        emit dbError(db.lastError().text());
        return;
    }
    for (const auto &p : Schema::pragmas()) {
        QSqlQuery q(db);
        if (!q.exec(p)) { emit dbError(q.lastError().text()); return; }
    }
    QSqlQuery q(db);
    if (!q.exec(Schema::createQuoteTable())) {
        emit dbError(q.lastError().text());
        return;
    }
    m_ready = true;
    emit dbReady();
}

void DbWorker::upsertQuote(const StockQuote &quote)
{
    if (!m_ready) { emit dbError("DbWorker 还没 openDatabase"); return; }
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery q(db);
    q.prepare(R"(
        INSERT OR REPLACE INTO quote
          (code, name, market, curr_price, prev_close, open_price,
           rise_fall, rise_pct, high_price, low_price, limit_up, limit_down, timestamp)
        VALUES
          (:code, :name, :market, :curr_price, :prev_close, :open_price,
           :rise_fall, :rise_pct, :high_price, :low_price, :limit_up, :limit_down, :timestamp)
    )");
    q.bindValue(":code",       quote.code);
    q.bindValue(":name",       quote.name);
    q.bindValue(":market",     quote.market);
    q.bindValue(":curr_price", quote.currPrice);
    q.bindValue(":prev_close", quote.prevClose);
    q.bindValue(":open_price", quote.openPrice);
    q.bindValue(":rise_fall",  quote.riseFallPrice);
    q.bindValue(":rise_pct",   quote.riseFallPct);
    q.bindValue(":high_price", quote.highPrice);
    q.bindValue(":low_price",  quote.lowPrice);
    q.bindValue(":limit_up",   quote.limitUp);
    q.bindValue(":limit_down", quote.limitDown);
    q.bindValue(":timestamp",  quote.timestamp.toString("yyyy-MM-dd HH:mm:ss"));
    if (!q.exec()) { emit dbError(q.lastError().text()); return; }
    emit quoteUpserted(quote);
}
