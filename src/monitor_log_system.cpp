#include <QProcess>
#include <QDebug>

#include "monitor_log_system.h"
#include "ui_monitor_log_system.h"
#include "corerobotdefine.h"

monitor_log_system::monitor_log_system(QWidget *parent) : QWidget(parent),
        ui(new Ui::monitor_log_system){
    ui->setupUi(this);

    isError = false;

    connect(ui->pbSendSD, SIGNAL(clicked(bool)), this, SLOT(sendToSD()));
}

monitor_log_system::~monitor_log_system(){
    delete ui;
}

void monitor_log_system::updateLog(){

    QStringList loglist;

    ui->listWidget_monitor_log->clear();

    nrobo->getLogList(loglist);

    QStringList systemLogs;
    QStringList errorLogs;

    foreach(QString log, loglist){
        QStringList logElements = log.split(',');
        if(logElements[2].trimmed().toInt() >= 0){
            systemLogs.append(log);
        }
        else{
            errorLogs.append(log);
        }
    }

    if(isError){
        ui->listWidget_monitor_log->addItems(errorLogs);
    }
    else{
        ui->listWidget_monitor_log->addItems(systemLogs);
    }
}

void monitor_log_system::showEvent(QShowEvent *){
    updateLog();
}

void monitor_log_system::sendToSD(){
    msg = new dlg_messagebox(this);
    QProcess bash;
    QString dir = QApplication::applicationDirPath();

    connect(&bash, SIGNAL(finished(int)), this, SLOT(sendFinished()));
    bash.start(tr("cp %1/*.log /sdcard/logs").arg(dir));

    msg->setModal(true);
    msg->msgInfo(MSG_INFORM, "sending", "Wait for sending");
    msg->exec();

    bash.waitForFinished(-1);
    bash.start("sync");
    bash.waitForFinished(-1);
}

void monitor_log_system::sendFinished(){
    msg->msgInfo(MSG_INFORM, "complete", "Send Complete");
    msg->exec();
}

