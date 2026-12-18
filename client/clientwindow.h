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

    // 往聊天显示区追加一行
    void appendChat(const QString &line);
    // 发送一行数据（自动在末尾补 '\n'）
    void sendLine(const QString &text);
};

#endif // CLIENTWINDOW_H
