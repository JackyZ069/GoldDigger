// ------------------------------------------------------------
// ParseWorker —— 把 qt.gtimg.cn 的一行 ~ 分隔文本解析成 StockQuote
// 纯计算，不碰网络和数据库
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_SERVICES_PARSE_WORKER_H
#define GOLD_DIGGER_SERVICES_PARSE_WORKER_H

#include <QObject>
#include "../domain/StockQuote.h"

class ParseWorker : public QObject
{
    Q_OBJECT
public:
    explicit ParseWorker(QObject *parent = nullptr);

public slots:
    void parse(const QString &rawLine);

signals:
    void parsed(const StockQuote &quote);
    void parseError(const QString &msg);

private:
    // TODO: parse() 里用 QString::split('~') 分割，
    // 字段索引对照 mysqlstoragebase.cpp#L102-L158 的注释，
    // 填进 StockQuote 结构体，emit parsed(quote)
    // 异常（字段数不够、price=0 之类） emit parseError
};

#endif // GOLD_DIGGER_SERVICES_PARSE_WORKER_H
