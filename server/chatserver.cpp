#include "chatserver.h"
#include "clientworker.h"

#include <QThread>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>

ChatServer::ChatServer(QObject *parent)
    : QTcpServer(parent)
{
}

ChatServer::~ChatServer()
{
    stopServer();
}

// ============================================================
//   线程管理：每个客户端连接一个 QThread + ClientWorker
// ============================================================
void ChatServer::incomingConnection(qintptr socketDescriptor)
{
    QThread *thread = new QThread();
    ClientWorker *worker = new ClientWorker();
    worker->moveToThread(thread);

    connect(thread, &QThread::started, worker, [worker, socketDescriptor]() {
        worker->start(socketDescriptor);
    });
    connect(thread, &QThread::finished, worker, &QObject::deleteLater);

    // 子线程 -> 界面线程（跨线程自动 QueuedConnection）
    connect(worker, &ClientWorker::textReceived, this, &ChatServer::onWorkerText);
    connect(worker, &ClientWorker::disconnected, this, &ChatServer::onWorkerDisconnected);
    connect(worker, &ClientWorker::logMessage,   this, &ChatServer::logMessage);

    m_threads.insert(worker, thread);
    thread->start();
}

// ============================================================
//   工具
// ============================================================
QString ChatServer::toJson(const QJsonObject &obj)
{
    return QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));
}

// 跨线程：把发送动作排队到 worker 所属线程执行
// 注意每条 JSON 后面要补 '\n'，客户端才能按行分帧
void ChatServer::sendToWorker(ClientWorker *w, const QString &json)
{
    QMetaObject::invokeMethod(w, "sendText", Qt::QueuedConnection, Q_ARG(QString, json + "\n"));
}

// 广播给所有已登录用户
void ChatServer::broadcast(const QString &json, ClientWorker *except)
{
    emit logMessage("broadcast received");

    for (auto it = m_users.begin(); it != m_users.end(); ++it) {
        if (it.key() == except)
            continue;

        emit logMessage(QString("Sending to %1 - %2").arg(it.value(), json));
        sendToWorker(it.key(), json);
    }
}

// 给每个在线用户下发最新用户列表（自己的名字后加 *）
void ChatServer::sendUserList()
{
    QStringList names = m_users.values();
    names.sort();

    for (auto it = m_users.begin(); it != m_users.end(); ++it) {
        QJsonArray arr;
        for (const QString &n : names)
            arr.append(n == it.value() ? n + "*" : n);

        QJsonObject obj;
        obj["type"] = "userlist";
        obj["userlist"] = arr;

        const QString json = toJson(obj);
        emit logMessage(QString("Sending to %1 - %2").arg(it.value(), json));
        sendToWorker(it.key(), json);
    }
}

// ============================================================
//   收到一帧数据：解析 JSON 并处理
// ============================================================
void ChatServer::onWorkerText(const QString &text)
{
    ClientWorker *worker = qobject_cast<ClientWorker *>(sender());
    if (!worker)
        return;

    emit logMessage(QString("JSON received %1").arg(text));

    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(text.toUtf8(), &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        emit logMessage(QString("JSON 解析失败：%1").arg(err.errorString()));
        return;
    }

    const QJsonObject obj = doc.object();
    const QString type = obj.value("type").toString();

    // ---- 登录 ----
    if (type == "login") {
        const QString name = obj.value("text").toString().trimmed();
        if (name.isEmpty())
            return;

        // 昵称不能重复
        if (m_users.values().contains(name)) {
            QJsonObject e;
            e["type"] = "error";
            e["text"] = QString("昵称「%1」已被占用，请换一个。").arg(name);
            sendToWorker(worker, toJson(e));
            return;
        }

        m_users.insert(worker, name);
        emit logMessage(QString("用户 %1 登录成功").arg(name));

        // 通知所有人：有新用户加入
        QJsonObject nu;
        nu["type"] = "newuser";
        nu["username"] = name;
        broadcast(toJson(nu));

        // 下发最新用户列表
        sendUserList();
    }
    // ---- 聊天消息 ----
    else if (type == "message") {
        const QString name = m_users.value(worker);
        if (name.isEmpty())
            return;      // 未登录不发消息

        QJsonObject m;
        m["type"] = "message";
        m["sender"] = name;
        m["text"] = obj.value("text").toString();

        broadcast(toJson(m));
    }
}

// ============================================================
//   客户端断开
// ============================================================
void ChatServer::onWorkerDisconnected()
{
    ClientWorker *worker = qobject_cast<ClientWorker *>(sender());
    if (!worker)
        return;

    // 先从用户表移除，再广播，保证列表里不再包含已退出的用户
    const QString name = m_users.take(worker);

    if (!name.isEmpty()) {
        emit logMessage(QString("用户 %1 已退出").arg(name));

        QJsonObject ul;
        ul["type"] = "userleft";
        ul["username"] = name;
        broadcast(toJson(ul));

        sendUserList();     // 通知剩下的人刷新用户列表
    }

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
