// ------------------------------------------------------------
// StockQuote — 行情数据对象（跨线程传递的值类型）
// 字段参考 qt.gtimg.cn 返回的 ~ 分隔行注释；先抽常用的。
// 所有字段 Q_GADGET，信号槽跨线程 QueuedConnection 自动序列化。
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
    // ---- 基础 ----
    QString code;          // "sh600036" / "sz000001" 完整代码
    QString name;          // 股票名称
    int     market = 0;    // 1=沪A, 0=深A （来自 gtimg 注释 index 0）

    // ---- 价格 ----
    double  currPrice     = 0.0;   // 当前价   index 3
    double  prevClose     = 0.0;   // 昨收     index 4
    double  openPrice     = 0.0;   // 今开     index 5
    double  riseFallPrice = 0.0;   // 涨跌额   index 31
    double  riseFallPct   = 0.0;   // 涨跌幅%  index 32
    double  highPrice     = 0.0;   // 最高     index 33
    double  lowPrice      = 0.0;   // 最低     index 34
    double  limitUp       = 0.0;   // 涨停     index 47
    double  limitDown     = 0.0;   // 跌停     index 48

    // ---- 时间 ----
    QDateTime timestamp;           // 服务器返回的最后逐笔时间，index 29 或 30 任一可用

    // ---- 可选（以后再填）----
    // qint64 volumeHand;    // 成交量(手) index 6
    // double turnover;      // 成交额(万) index 37

    Q_PROPERTY(QString code        MEMBER code)
    Q_PROPERTY(QString name        MEMBER name)
    Q_PROPERTY(double  currPrice   MEMBER currPrice)
    Q_PROPERTY(double  riseFallPct MEMBER riseFallPct)
    Q_PROPERTY(double  highPrice   MEMBER highPrice)
    Q_PROPERTY(double  lowPrice    MEMBER lowPrice)
    Q_PROPERTY(QDateTime timestamp MEMBER timestamp)
};

// 让 StockQuote 可以作为 QVariant 在跨线程 QueuedConnection 里传递
// 在 main.cpp 里 qRegisterMetaType<StockQuote>();
Q_DECLARE_METATYPE(StockQuote)

#endif // GOLD_DIGGER_DOMAIN_STOCK_QUOTE_H
