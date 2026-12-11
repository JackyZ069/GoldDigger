// ------------------------------------------------------------
// StockQuote — 行情数据对象（跨线程传递的值类型）
// 字段参考 qt.gtimg.cn 返回的 ~ 分隔行注释；先抽常用的。
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_DOMAIN_STOCK_QUOTE_H
#define GOLD_DIGGER_DOMAIN_STOCK_QUOTE_H

#include <QMetaType>
#include <QString>
#include <QDateTime>

struct StockQuote
{
    Q_GADGET
public:
    QString code;
    QString name;
    int     market = 0;
    double  currPrice     = 0.0;
    double  prevClose     = 0.0;
    double  openPrice     = 0.0;
    double  riseFallPrice = 0.0;
    double  riseFallPct   = 0.0;
    double  highPrice     = 0.0;
    double  lowPrice      = 0.0;
    double  limitUp       = 0.0;
    double  limitDown     = 0.0;
    QDateTime timestamp;

    Q_PROPERTY(QString code        MEMBER code)
    Q_PROPERTY(QString name        MEMBER name)
    Q_PROPERTY(double  currPrice   MEMBER currPrice)
    Q_PROPERTY(double  riseFallPct MEMBER riseFallPct)
    Q_PROPERTY(double  highPrice   MEMBER highPrice)
    Q_PROPERTY(double  lowPrice    MEMBER lowPrice)
    Q_PROPERTY(QDateTime timestamp MEMBER timestamp)
};

Q_DECLARE_METATYPE(StockQuote)

#endif
