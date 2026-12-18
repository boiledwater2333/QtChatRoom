#ifndef CHATSERVER_H
#define CHATSERVER_H

#include <QTcpServer>
#include <QMap>
#include <QString>

class QThread;
class ClientWorker;

// ------------------------------------------------------------
// 聊天室服务器：
//   QTcpServer 负责监听与接受连接；
//   每个连接交给一个 ClientWorker（活在自己的 QThread 里）处理。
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
};

#endif // CHATSERVER_H
