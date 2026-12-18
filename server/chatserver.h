#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QMap>
#include <QString>
#include <QJsonObject>

class QThread;
class ClientWorker;

// ------------------------------------------------------------
// 聊天室服务器：
//   QTcpServer 负责监听与接受连接；
//   每个连接交给一个 ClientWorker（活在自己的 QThread 里）处理；
//   本类在界面线程里维护用户表并处理 JSON 协议。
//
// 协议（每行一条 JSON）：
//   客户端 -> 服务器 : {"type":"login","text":"昵称"}
//                     {"type":"message","text":"你好"}
//   服务器 -> 客户端 : {"type":"newuser","username":"昵称"}
//                     {"type":"userlist","userlist":["a","b*"]}
//                     {"type":"message","sender":"a","text":"你好"}
// ------------------------------------------------------------
class ChatServer : public QTcpServer
{
    Q_OBJECT

public:
    explicit ChatServer(QObject *parent = nullptr);
    ~ChatServer();

    quint16 port() const { return m_port; }
    void stopServer();

signals:
    void logMessage(const QString &msg);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private slots:
    void onWorkerText(const QString &text);
    void onWorkerDisconnected();

private:
    QMap<ClientWorker *, QString>    m_users;    // worker -> 昵称
    QMap<ClientWorker *, QThread *>  m_threads;  // worker -> 所属线程
    quint16 m_port = 8888;

    static QString toJson(const QJsonObject &obj);
    void sendToWorker(ClientWorker *w, const QString &json);
    void broadcast(const QString &json, ClientWorker *except = nullptr);
    void sendUserList();
};

#endif // CHATSERVER_H
