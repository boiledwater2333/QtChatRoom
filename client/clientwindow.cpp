#include "clientwindow.h"
#include "ui_clientwindow.h"

#include <QScrollBar>

ClientWindow::ClientWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ClientWindow)
{
    ui->setupUi(this);

    connect(ui->btnLogin, &QPushButton::clicked, this, &ClientWindow::onLoginClicked);
    connect(ui->btnSend,  &QPushButton::clicked, this, &ClientWindow::onSendClicked);
    connect(ui->editMessage, &QLineEdit::returnPressed, this, &ClientWindow::onSendClicked);
    connect(ui->btnLeave, &QPushButton::clicked, this, &ClientWindow::onLeaveClicked);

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

// ---- 以下为槽函数原型（网络部分在后续步骤接入） ----
void ClientWindow::onLoginClicked()
{
    appendChat("【调试】点击了登录按钮");
}

void ClientWindow::onSendClicked()
{
    appendChat("【调试】点击了发送按钮");
}

void ClientWindow::onLeaveClicked()
{
    appendChat("【调试】点击了退出按钮");
}
