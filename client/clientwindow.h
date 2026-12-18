#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QMainWindow>
#include <QAbstractSocket>
#include <QByteArray>

class QTcpSocket;

QT_BEGIN_NAMESPACE
namespace Ui { class ClientWindow; }
QT_END_NAMESPACE

class ClientWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ClientWindow(QWidget *parent = nullptr);
    ~ClientWindow();

private slots:
    void onLoginClicked();
    void onSendClicked();
    void onLeaveClicked();

    void onConnected();
    void onReadyRead();
    void onDisconnected();
    void onSocketError(QAbstractSocket::SocketError error);

private:
    Ui::ClientWindow *ui;
    QTcpSocket *m_socket = nullptr;
    QString     m_nick;
    QByteArray  m_buffer;
    bool        m_inChat = false;     // 是否已进入聊天页

    void appendChat(const QString &line);
    void sendLine(const QString &text);
    void handleMessage(const QString &text);   // 处理服务器发来的一条 JSON
};

#endif // CLIENTWINDOW_H
