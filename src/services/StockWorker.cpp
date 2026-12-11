#include "StockWorker.h"
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>
#include <QNetworkRequest>
#include <QUrl>
#include <QDebug>

StockWorker::StockWorker(QObject *parent)
    : QObject(parent)
{
}

void StockWorker::startPolling(const QString &code, int intervalMs)
{
    if (m_running.load()) {
        emit networkError("已经在轮询中");
        return;
    }

    m_code = code;
    if (m_code.isEmpty()) {
        emit networkError("股票代码不能为空");
        return;
    }

    // 注意：这两个对象必须在这个槽函数里 new
    // （槽在 StockWorker 自己的线程执行，moveToThread 已生效）
    if (!m_manager) m_manager = new QNetworkAccessManager(this);
    if (!m_timer)   m_timer   = new QTimer(this);
    if (!m_timer->isActive()) {
        connect(m_timer, &QTimer::timeout, this, &StockWorker::onTick);
    }

    m_running.store(true);
    m_timer->start(intervalMs);

    // 立刻抓一次，不等第一个 interval
    onTick();
}

void StockWorker::stopPolling()
{
    m_running.store(false);
    if (m_timer) m_timer->stop();
    emit pollingStopped();
}

void StockWorker::onTick()
{
    if (!m_running.load()) return;

    // qt.gtimg.cn 行情格式: https://qt.gtimg.cn/q=sh600036
    // 返回 ~ 分隔的一行文本，index 0 是代码前缀 (sh/sz), 1 是名称, 3 是当前价...
    QUrl url(QStringLiteral("https://qt.gtimg.cn/q=%1").arg(m_code));
    QNetworkReply *reply = m_manager->get(QNetworkRequest(url));
    connect(reply, &QNetworkReply::finished,
            this, [this, reply] {
        reply->deleteLater();
        if (!reply->error()) {
            // 返回格式 v_sh600036="...";，前导 v_<code>=" 要去掉
            QByteArray body = reply->readAll();
            QString text = QString::fromUtf8(body);
            int eq = text.indexOf('=');
            int semi = text.lastIndexOf(';');
            if (eq > 0 && semi > eq) {
                text = text.mid(eq + 1, semi - eq - 1);
                text.remove('"');
                emit rawQuoteReceived(text);
            } else {
                emit networkError("接口返回格式异常: " + text.left(60));
            }
        } else {
            emit networkError("网络错误: " + reply->errorString());
        }
    });
}

void StockWorker::onReplyFinished()
{
    // 用 lambda 版 connect 已经在 onTick() 里处理 reply 生命周期
}
