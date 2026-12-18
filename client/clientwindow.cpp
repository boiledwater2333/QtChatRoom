#include "clientwindow.h"
#include "ui_clientwindow.h"

#include <QTcpSocket>
#include <QJsonDocument>
#include <QJsonObject>
#include <QScrollBar>

static const quint16 CHAT_PORT = 8888;

ClientWindow::ClientWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ClientWindow)
{
    ui->setupUi(this);

    m_socket = new QTcpSocket(this);

    connect(ui->btnLogin,    &QPushButton::clicked, this, &ClientWindow::onLoginClicked);
    connect(ui->btnSend,     &QPushButton::clicked, this, &ClientWindow::onSendClicked);
    connect(ui->editMessage, &QLineEdit::returnPressed, this, &ClientWindow::onSendClicked);
    connect(ui->btnLeave,    &QPushButton::clicked, this, &ClientWindow::onLeaveClicked);

    connect(m_socket, &QTcpSocket::connected,     this, &ClientWindow::onConnected);
    connect(m_socket, &QTcpSocket::readyRead,     this, &ClientWindow::onReadyRead);
    connect(m_socket, &QTcpSocket::disconnected,  this, &ClientWindow::onDisconnected);
    connect(m_socket, &QAbstractSocket::errorOccurred, this, &ClientWindow::onSocketError);

    ui->stack->setCurrentWidget(ui->pageLogin);
}

ClientWindow::~ClientWindow()
{
    delete ui;
}

void ClientWindow::appendChat(const QString &line)
{
    ui->txtChat->append(line);
    ui->txtChat->verticalScrollBar()->setValue(ui->txtChat->verticalScrollBar()->maximum());
}

void ClientWindow::sendLine(const QString &text)
{
    if (m_socket->state() != QAbstractSocket::ConnectedState)
        return;

    m_socket->write((text + "\n").toUtf8());
    m_socket->flush();
}

// ------------------------------------------------------------
// 登录：校验输入后连接服务器
// ------------------------------------------------------------
void ClientWindow::onLoginClicked()
{
    const QString ip   = ui->editIp->text().trimmed();
    const QString nick = ui->editNick->text().trimmed();

    if (ip.isEmpty()) {
        ui->labLoginMsg->setText("请输入服务器 IP 地址。");
        return;
    }
    if (nick.isEmpty()) {
        ui->labLoginMsg->setText("请输入昵称。");
        return;
    }

    m_nick = nick;
    ui->labLoginMsg->setText("正在连接服务器…");

    m_socket->abort();
    m_socket->connectToHost(ip, CHAT_PORT);
}

// 连接成功：发送登录 JSON，切换到聊天页
void ClientWindow::onConnected()
{
    ui->labLoginMsg->clear();

    QJsonObject obj;
    obj["type"] = "login";
    obj["text"] = m_nick;
    sendLine(QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact)));

    ui->stack->setCurrentWidget(ui->pageChat);
    ui->editMessage->setFocus();
}

// 收到数据：先按行分帧，下一步再解析 JSON
void ClientWindow::onReadyRead()
{
    m_buffer += m_socket->readAll();

    while (m_buffer.contains('\n')) {
        const int idx = m_buffer.indexOf('\n');
        const QByteArray line = m_buffer.left(idx).trimmed();
        m_buffer.remove(0, idx + 1);

        if (!line.isEmpty())
            appendChat(QString("【收到】%1").arg(QString::fromUtf8(line)));
    }
}

void ClientWindow::onDisconnected()
{
    appendChat("与服务器的连接已断开。");
    ui->stack->setCurrentWidget(ui->pageLogin);
}

void ClientWindow::onSocketError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error);
    const QString msg = QString("连接失败：%1").arg(m_socket->errorString());
    ui->labLoginMsg->setText(msg);
    appendChat(msg);
}

// ------------------------------------------------------------
// 发送消息
// ------------------------------------------------------------
void ClientWindow::onSendClicked()
{
    const QString text = ui->editMessage->text().trimmed();
    if (text.isEmpty())
        return;

    QJsonObject obj;
    obj["type"] = "message";
    obj["text"] = text;
    sendLine(QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact)));

    ui->editMessage->clear();
    ui->editMessage->setFocus();
}

void ClientWindow::onLeaveClicked()
{
    m_socket->disconnectFromHost();
}
