// ------------------------------------------------------------
// StockWorker —— qt.gtimg.cn 网络抓取
// 在自己的线程里 run，QNetworkAccessManager / QTimer 必须在槽函数里创建
// ------------------------------------------------------------
#ifndef GOLD_DIGGER_SERVICES_STOCK_WORKER_H
#define GOLD_DIGGER_SERVICES_STOCK_WORKER_H

#include <QObject>
#include <QString>
#include <atomic>

class QNetworkAccessManager;
class QTimer;

class StockWorker : public QObject
{
    Q_OBJECT
public:
    explicit StockWorker(QObject *parent = nullptr);

public slots:
    void startPolling(const QString &code, int intervalMs = 1888);
    void stopPolling();

signals:
    void rawQuoteReceived(const QString &raw);
    void networkError(const QString &msg);
    void pollingStopped();

private slots:
    void onReplyFinished();
    void onTick();

private:
    // 这些成员不在头文件里提前构造，留到 startPolling() 槽里
    QNetworkAccessManager *m_manager = nullptr;
    QTimer                *m_timer   = nullptr;
    QString                m_code;
    std::atomic<bool>      m_running{false};
};

#endif
