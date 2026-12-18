#include "chatserver.h"
#include "clientworker.h"

#include <QThread>

ChatServer::ChatServer(QObject *parent)
    : QTcpServer(parent)
{
}

ChatServer::~ChatServer()
{
    stopServer();
}

// 有新客户端连接时被调用：为它开一个线程 + 一个 ClientWorker
void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    QThread *thread = new QThread();
    ClientWorker *worker = new ClientWorker();
    worker->moveToThread(thread);

    // 线程启动后，在子线程里创建 socket
    connect(thread, &QThread::started, worker, [worker, socketDescriptor]() {
        worker->start(socketDescriptor);
    });
    connect(thread, &QThread::finished, worker, &QObject::deleteLater);

    // 子线程 -> 界面线程（跨线程连接会自动走 QueuedConnection）
    connect(worker, &ClientWorker::textReceived, this, &ChatServer::onWorkerText);
    connect(worker, &ClientWorker::disconnected, this, &ChatServer::onWorkerDisconnected);
    connect(worker, &ClientWorker::logMessage,   this, &ChatServer::logMessage);

    m_threads.insert(worker, thread);
    thread->start();
}

void ChatServer::onWorkerText(const QString &text)
{
    // 下一步再按 JSON 解析
    emit logMessage(QString("收到原始数据: %1").arg(text));
}

void ChatServer::onWorkerDisconnected()
{
    ClientWorker *worker = qobject_cast<ClientWorker *>(sender());
    if (!worker)
        return;

    m_users.remove(worker);

    QThread *t = m_threads.take(worker);
    if (t) {
        t->quit();
        t->wait(2000);
        t->deleteLater();
    }
}

void ChatServer::stopServer()
{
    if (!isListening())
        return;

    close();   // 停止监听

    const QList<QThread *> threads = m_threads.values();
    for (QThread *t : threads) {
        t->quit();
        t->wait(2000);
        t->deleteLater();
    }

    m_threads.clear();
    m_users.clear();

    emit logMessage("服务器已停止");
}
