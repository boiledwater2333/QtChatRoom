#ifndef CLIENTWORKER_H
#define CLIENTWORKER_H

#include <QObject>
#include <QByteArray>
#include <QString>
#include <QtGlobal>

class QTcpSocket;

// ------------------------------------------------------------
// 每个客户端连接对应一个 ClientWorker。
// 它被 moveToThread() 到自己的 QThread 中，QTcpSocket 也在该线程里创建，
// 所以该连接的所有读写都在子线程里完成，不会阻塞界面线程。
// ------------------------------------------------------------
class ClientWorker : public QObject
{
    Q_OBJECT

public:
    explicit ClientWorker(QObject *parent = nullptr);
    ~ClientWorker();

    QString userName() const { return m_userName; }
    void setUserName(const QString &name) { m_userName = name; }

signals:
    void connected();
    void disconnected();
    void textReceived(const QString &text);   // 收到一帧完整的数据（按 \n 分帧）
    void logMessage(const QString &msg);

public slots:
    void start(qintptr socketDescriptor);     // 在子线程里创建 socket
    void sendText(const QString &text);       // 在子线程里向客户端发送
    void closeSocket();

private slots:
    void onReadyRead();
    void onDisconnected();

private:
    QTcpSocket *m_socket = nullptr;
    QByteArray  m_buffer;
    QString     m_userName;
};

#endif // CLIENTWORKER_H
