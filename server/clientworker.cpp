#include "clientworker.h"

#include <QTcpSocket>
#include <QHostAddress>

ClientWorker::ClientWorker(QObject *parent)
    : QObject(parent)
{
}

ClientWorker::~ClientWorker()
{
}

// 在子线程中调用：创建 socket 并绑定描述符
void ClientWorker::start(qintptr socketDescriptor)
{
    m_socket = new QTcpSocket(this);

    if (!m_socket->setSocketDescriptor(socketDescriptor)) {
        emit logMessage(QString("setSocketDescriptor 失败：%1").arg(m_socket->errorString()));
        emit disconnected();
        return;
    }

    connect(m_socket, &QTcpSocket::readyRead,    this, &ClientWorker::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected, this, &ClientWorker::onDisconnected);

    emit logMessage(QString("新的用户连上了（%1:%2）")
                        .arg(m_socket->peerAddress().toString())
                        .arg(m_socket->peerPort()));
    emit connected();
}

// 发送一条数据（在子线程中执行）
void ClientWorker::sendText(const QString &text)
{
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState)
        return;

    m_socket->write(text.toUtf8());
    m_socket->flush();
}

void ClientWorker::onReadyRead()
{
    m_buffer += m_socket->readAll();

    // 按 '\n' 分帧，一帧就是一条完整消息
    while (m_buffer.contains('\n')) {
        const int idx = m_buffer.indexOf('\n');
        const QByteArray line = m_buffer.left(idx).trimmed();
        m_buffer.remove(0, idx + 1);

        if (!line.isEmpty())
            emit textReceived(QString::fromUtf8(line));
    }
}

void ClientWorker::onDisconnected()
{
    emit logMessage("客户端断开连接");
    emit disconnected();
}

void ClientWorker::closeSocket()
{
    if (m_socket)
        m_socket->disconnectFromHost();
}
