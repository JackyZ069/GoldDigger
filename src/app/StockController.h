// ------------------------------------------------------------
// StockController —— 把三个 Worker 串起来
// 自身跑在主线程；Worker 全部 moveToThread 进各自线程
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_APP_STOCK_CONTROLLER_H
#define GOLD_DIGGER_APP_STOCK_CONTROLLER_H

#include <QObject>
#include "../domain/StockQuote.h"

class StockWorker;
class ParseWorker;
class DbWorker;
class QThread;

class StockController : public QObject
{
    Q_OBJECT
public:
    explicit StockController(QObject *parent = nullptr);
    ~StockController() override;

    /// 让三个 Worker 线程都 start 并打开数据库（应用启动时调一次）
    void startAll();
    /// 停止所有线程（应用退出时）
    void stopAll();

public slots:
    /// 用户在 UI 里点 "开始抓取"
    void startPolling(const QString &code, int intervalMs = 1888);
    /// 用户点 "停止"
    void stopPolling();

signals:
    /// 最终解析入库后发出，QML 界面监听
    void quoteUpdated(const StockQuote &quote);
    void statusMessage(const QString &msg);
    void errorMessage(const QString &msg);

private:
    StockWorker *m_stock  = nullptr;
    ParseWorker *m_parse  = nullptr;
    DbWorker    *m_db     = nullptr;
    QThread     *m_tStock = nullptr;
    QThread     *m_tParse = nullptr;
    QThread     *m_tDb    = nullptr;
};

#endif // GOLD_DIGGER_APP_STOCK_CONTROLLER_H
