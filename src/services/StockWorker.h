// ------------------------------------------------------------
// StockWorker —— 行情网络抓取（QNetworkAccessManager + QTimer）
// 在自己的线程里 run，通过 moveToThread 进入，不重写 run()
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_SERVICES_STOCK_WORKER_H
#define GOLD_DIGGER_SERVICES_STOCK_WORKER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>
#include <QString>
#include <atomic>

class StockWorker : public QObject
{
    Q_OBJECT
public:
    explicit StockWorker(QObject *parent = nullptr);

public slots:
    /// 开始轮询；code 形如 "sh600036" 或 "sz000001"
    /// intervalMs = 每轮间隔毫秒（默认 1888）
    void startPolling(const QString &code, int intervalMs = 1888);
    void stopPolling();

signals:
    /// 抓到一行 raw 文本（StockController 转发给 ParseWorker）
    void rawQuoteReceived(const QString &raw);
    /// 网络层出错
    void networkError(const QString &msg);
    /// 内部 QTimer 停了
    void pollingStopped();

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *m_manager = nullptr;
    QTimer                *m_timer   = nullptr;
    QString                m_code;
    std::atomic<bool>      m_running{false};

    // TODO: 构造函数里 new m_manager 和 m_timer，并 connect
    // startPolling() 里 m_timer->start(intervalMs)，
    //   每次 timer timeout 调一次 GET https://qt.gtimg.cn/q=<m_code>
    // onReplyFinished 里读 reply->readAll()，emit rawQuoteReceived(text)
    //   同时 reply->deleteLater()
};

#endif // GOLD_DIGGER_SERVICES_STOCK_WORKER_H
