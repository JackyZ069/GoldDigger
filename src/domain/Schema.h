// ------------------------------------------------------------
// Schema —— 所有建表语句 / SQL 常量集中管理
// SQLite，WAL 模式让多连接并发读写不互相阻塞
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_DOMAIN_SCHEMA_H
#define GOLD_DIGGER_DOMAIN_SCHEMA_H

#include <QString>

namespace Schema {

// 数据库文件名（放到 QStandardPaths::AppLocalDataLocation 下）
inline QString dbFileName() { return QStringLiteral("GoldDigger.db"); }

// 每次打开数据库连接时必须执行的 PRAGMA
inline QStringList pragmas()
{
    return {
        QStringLiteral("PRAGMA journal_mode = WAL"),      // 写前日志，多连接不阻塞
        QStringLiteral("PRAGMA synchronous = NORMAL"),    // 安全且较快
        QStringLiteral("PRAGMA foreign_keys = ON")
    };
}

// 主表：每只股票的逐笔快照，按 (code, timestamp) 索引
// 不再拆基础表 / 历史表，一个表够用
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

#endif // GOLD_DIGGER_DOMAIN_SCHEMA_H
