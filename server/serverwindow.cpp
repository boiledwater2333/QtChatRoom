#include "serverwindow.h"
#include "ui_serverwindow.h"
#include "chatserver.h"

#include <QScrollBar>
#include <QMessageBox>
#include <QHostAddress>

ServerWindow::ServerWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ServerWindow)
{
    ui->setupUi(this);

    m_server = new ChatServer(this);
    connect(m_server, &ChatServer::logMessage, this, &ServerWindow::appendLog);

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

// 启动 / 停止 服务器
void ServerWindow::onStartStopClicked()
{
    if (!m_running) {
        if (!m_server->listen(QHostAddress::Any, m_server->port())) {
            const QString err = m_server->errorString();
            appendLog(QString("启动失败：%1").arg(err));
            QMessageBox::warning(this, "启动失败", err);
            return;
        }

        m_running = true;
        ui->btnStartStop->setText("停止服务器");
        ui->labStatus->setText(QString("状态：服务器运行中，监听端口 %1").arg(m_server->port()));
        appendLog(QString("服务器已启动，监听端口 %1").arg(m_server->port()));
    } else {
        m_server->stopServer();

        m_running = false;
        ui->btnStartStop->setText("启动服务器");
        ui->labStatus->setText("状态：服务器已停止");
    }
}
