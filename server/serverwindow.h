#ifndef SERVERWINDOW_H
#define SERVERWINDOW_H

#include <QMainWindow>

class ChatServer;

QT_BEGIN_NAMESPACE
namespace Ui { class ServerWindow; }
QT_END_NAMESPACE

class ServerWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ServerWindow(QWidget *parent = nullptr);
    ~ServerWindow();

private slots:
    void onStartStopClicked();

private:
    Ui::ServerWindow *ui;
    ChatServer *m_server = nullptr;
    bool m_running = false;

    // 往日志框追加一行并滚动到底部
    void appendLog(const QString &line);
};

#endif // SERVERWINDOW_H
