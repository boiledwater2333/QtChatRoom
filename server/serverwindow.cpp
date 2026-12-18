#include "serverwindow.h"
#include "ui_serverwindow.h"

#include <QScrollBar>

ServerWindow::ServerWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ServerWindow)
{
    ui->setupUi(this);

    connect(ui->btnStartStop, &QPushButton::clicked,
            this, &ServerWindow::onStartStopClicked);

    appendLog("服务器已就绪，点击【启动服务器】开始监听。");
}

ServerWindow::~ServerWindow()
{
    delete ui;
}

// 追加一行日志并自动滚动到底部
void ServerWindow::appendLog(const QString &line)
{
    ui->txtLog->append(line);
    ui->txtLog->verticalScrollBar()->setValue(ui->txtLog->verticalScrollBar()->maximum());
}

// 启动 / 停止 服务器的槽（网络部分在下一步接入）
void ServerWindow::onStartStopClicked()
{
    appendLog(QStringLiteral("【调试】点击了启动/停止按钮（当前 running=%1）")
                  .arg(m_running ? "true" : "false"));
}
