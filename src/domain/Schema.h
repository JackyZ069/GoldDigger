// ------------------------------------------------------------
// Schema —— SQLite schema，WAL 模式让多连接并发不阻塞
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_DOMAIN_SCHEMA_H
#define GOLD_DIGGER_DOMAIN_SCHEMA_H

#include <QString>

namespace Schema {

inline QString dbFileName() { return QStringLiteral("GoldDigger.db"); }

inline QStringList pragmas()
{
    return {
        QStringLiteral("PRAGMA journal_mode = WAL"),
        QStringLiteral("PRAGMA synchronous = NORMAL"),
        QStringLiteral("PRAGMA foreign_keys = ON")
    };
}

inline QString createQuoteTable()
{
    return QStringLiteral(R"(
        CREATE TABLE IF NOT EXISTS quote (
            id             INTEGER PRIMARY KEY AUTOINCREMENT,
            code           TEXT    NOT NULL,
            name           TEXT    NOT NULL,
            market         INTEGER NOT NULL,
            curr_price     REAL    NOT NULL,
            prev_close     REAL    NOT NULL,
            open_price     REAL    NOT NULL,
            rise_fall      REAL    NOT NULL,
            rise_pct       REAL    NOT NULL,
            high_price     REAL    NOT NULL,
            low_price      REAL    NOT NULL,
            limit_up       REAL    NOT NULL,
            limit_down     REAL    NOT NULL,
            timestamp      TEXT    NOT NULL,
            UNIQUE(code, timestamp)
        );
        CREATE INDEX IF NOT EXISTS idx_quote_code_time ON quote(code, timestamp DESC);
    )");
}

} // namespace Schema

#endif
