#include "ParseWorker.h"
#include <QStringList>
#include <QDateTime>

ParseWorker::ParseWorker(QObject *parent) : QObject(parent) {}

void ParseWorker::parse(const QString &rawLine)
{
    QStringList parts = rawLine.split('~');
    if (parts.size() < 49) {
        emit parseError("字段数不够，期望 >= 49，实际 " + QString::number(parts.size()));
        return;
    }

    StockQuote q;

    // index 0 是完整代码前缀 (sh/sz)，1 是 name, 2 是代码数字本身
    q.code  = parts.value(0);          // 例如 "sh600036" 或 "sz000001"
    // gtimg.cn 返回的 index 0 格式是 "sh600036" 或 "sz000001"
    q.market = q.code.startsWith('s') && q.code.mid(1, 2) == "h" ? 1 : 0;
    q.name = parts.value(1).trimmed();
    q.currPrice     = parts.value(3).toDouble();
    q.prevClose     = parts.value(4).toDouble();
    q.openPrice     = parts.value(5).toDouble();
    q.riseFallPrice = parts.value(31).toDouble();
    q.riseFallPct   = parts.value(32).toDouble();
    q.highPrice     = parts.value(33).toDouble();
    q.lowPrice      = parts.value(34).toDouble();
    q.limitUp       = parts.value(47).toDouble();
    q.limitDown     = parts.value(48).toDouble();

    // index 30: 最后成交日期时间，形如 "20261211150000"
    q.timestamp = QDateTime::fromString(parts.value(30), "yyyyMMddHHmmss");

    if (q.currPrice <= 0.0) {
        emit parseError("当前价异常（<=0）：" + rawLine.left(80));
        return;
    }

    emit parsed(q);
}
