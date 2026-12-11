// ------------------------------------------------------------
// ParseWorker —— qt.gtimg.cn 一行 ~ 分隔文本 -> StockQuote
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
};

#endif
