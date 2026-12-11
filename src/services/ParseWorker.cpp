#include "ParseWorker.h"
#include <QStringList>

ParseWorker::ParseWorker(QObject *parent)
    : QObject(parent) {}

void ParseWorker::parse(const QString &rawLine)
{
    // TODO: 参考原代码 mysqlstoragebase.cpp#L102-L158 的字段索引注释
    // QStringList parts = rawLine.split('~');
    // if (parts.size() < 50) emit parseError("...");
    // StockQuote q;
    // q.code = ?  // 原 stockInfo.py 只查了 sh + code，
    //              // 需要从接口返回的 index 0 判断是 sh 还是 sz，
    //              // 然后拼回完整 code
    // q.name = parts[1];
    // q.currPrice = parts[3].toDouble();
    // q.prevClose = parts[4].toDouble();
    // q.openPrice = parts[5].toDouble();
    // q.riseFallPrice = parts[31].toDouble();
    // q.riseFallPct = parts[32].toDouble();
    // q.highPrice = parts[33].toDouble();
    // q.lowPrice = parts[34].toDouble();
    // q.timestamp = QDateTime::fromString(parts[30], "yyyyMMddHHmmss");
    // emit parsed(q);
    emit parseError("ParseWorker::parse 还没填实现 —— 参考 src/services/ParseWorker.h 的 TODO");
}
