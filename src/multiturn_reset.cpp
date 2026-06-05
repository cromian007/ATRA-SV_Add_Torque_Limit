#include "multiturn_reset.h"
#include "ui_multiturn_reset.h"

#include "dlg_number.h"
#include "mainwindow.h"
#include "systemstatus.h"
#include "dlg_messagebox.h"

#include <QDebug>

multiturn_reset::multiturn_reset(QWidget *parent) : QWidget(parent),
        ui(new Ui::multiturn_reset),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    ui->btn_all_reset->setText("All Motor\nEncoder Reset");

    connect(system,SIGNAL(robotConfigLoaded(bool)),
            this, SLOT(initAxis(bool)));
}

multiturn_reset::~multiturn_reset(){
    delete ui;
}

void multiturn_reset::initAxis(const bool &isloaded){
    if(isloaded){
        axisCount = system->getNumAxis();

        for(int i=0; i<axisCount; i++){
            add(tr("M_%1 Encoder").arg(i + 1));
        }

        align(3);
    }
}

void multiturn_reset::encoderReset(){
    dlg_messagebox msg;
    dlg_messagebox msgq;
    int id = -1;
    int arg;
    unsigned long data;

    int iSlaveCnt = 0;
    int iDriveSlaveStartCnt = 0;
    QVector<CNR_SLAVE_TYPE> qvecValues;

    nrobo->getSlaveCount(iSlaveCnt);
    nrobo->getSlaveType(qvecValues);

    for(int i = 0; i<iSlaveCnt; i++)
    {
        if(qvecValues[i] == CNR_SLAVE_DRIVER)
        {
            iDriveSlaveStartCnt = i;
            break;
        }
    }

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Manual Mode");
        msg.exec();
        return;
    }
    if(system->isServo()){
        msg.msgInfo(MSG_FORBID, "critical", "Servo is ON!\nTurn off the servo!");
        msg.exec();
        return;
    }

    msgq.msgInfo(MSG_QUESTION, "Multi-turn Reset", "Are you sure??");

    if(msgq.exec() == dlg_messagebox::Accepted)
    {

        //msg question
        if(sender() == Lstbtn[0])
        {
            id = iDriveSlaveStartCnt;
        }
        else if(sender() == Lstbtn[1])
        {
            id = iDriveSlaveStartCnt+1;
        }
        else if(sender() == Lstbtn[2])
        {
            id = iDriveSlaveStartCnt+2;
        }
        else if(sender() == Lstbtn[3])
        {
            id = iDriveSlaveStartCnt+3;
        }
        else if(sender() == Lstbtn[4])
        {
            id = iDriveSlaveStartCnt+4;
        }
        else if(sender() == Lstbtn[5])
        {
            id = iDriveSlaveStartCnt+5;
        }
        else if(sender() == Lstbtn[6])
        {
            id = iDriveSlaveStartCnt+6;
        }
        else if(sender() == Lstbtn[7])
        {
            id = iDriveSlaveStartCnt+7;
        }
        else if(sender() == Lstbtn[8])
        {
            id = iDriveSlaveStartCnt+8;
        }

        arg = 0x4d010010;
        data = 0x0031;

        if(nrobo->setSDO(id,&arg,1,&data) != 0){
            msg.msgInfo(MSG_FORBID, "failed", "Multi-turn Reset\nFailed..");
            msg.exec();
            return;
        }

        arg = 0x4d000120;
        data = 0x00000200;

        if(nrobo->setSDO(id,&arg,1,&data) != 0){
            msg.msgInfo(MSG_FORBID, "failed", "Multi-turn Reset\nFailed..");
            msg.exec();
            return;
        }

        data = 0x00000000;
        nrobo->setSDO(id,&arg,1,&data);

        msg.msgInfo(MSG_INFORM, "complete", "Multi-turn Reset\nComplete!");
        msg.exec();
    }
    else{
        return;
    }
}

void multiturn_reset::on_btn_all_reset_clicked(){
    dlg_messagebox msg;
    dlg_messagebox msgq;
    int arg;
    unsigned long data;
    int iSlaveCnt = 0;
    QVector<CNR_SLAVE_TYPE> qvecValues;

    nrobo->getSlaveCount(iSlaveCnt);
    nrobo->getSlaveType(qvecValues);


    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Manual Mode");
        msg.exec();
        return;
    }

    if(system->isServo()){
        msg.msgInfo(MSG_FORBID, "critical", "Servo is ON!\nTurn off the servo!");
        msg.exec();
        return;
    }

    msgq.msgInfo(MSG_QUESTION, "Multi-turn Reset", "Are you sure??");

    if(msgq.exec() == dlg_messagebox::Accepted){
        if(iSlaveCnt > 0){
            for(int i=0; i<iSlaveCnt; i++)
            {
                if(qvecValues[i] == CNR_SLAVE_DRIVER)
                {
                    arg = 0x4d010010;
                    data = 0x0031;
                    if(nrobo->setSDO(i,&arg,1,&data) != 0){
                        msg.msgInfo(MSG_FORBID, "failed", "Multi-turn Reset\nFailed..");
                        msg.exec();
                        return;
                    }
                    arg = 0x4d000120;
                    data = 0x00000200;
                    if(nrobo->setSDO(i,&arg,1,&data) != 0){
                        msg.msgInfo(MSG_FORBID, "failed", "Multi-turn Reset\nFailed..");
                        msg.exec();
                        return;
                    }
                    data = 0x00000000;
                    nrobo->setSDO(i,&arg,1,&data);
                }
            }
            msg.msgInfo(MSG_INFORM, "complete", "Multi-turn Reset\nComplete!");
            msg.exec();
        }
    }
    else{
        return;
    }
}

void multiturn_reset::add(QString name){
    QPushButton* btn = new QPushButton(tr("%1 Reset").arg(name), ui->frame_btn);

    connect(btn, SIGNAL(clicked()), this, SLOT(encoderReset()));

    Lstbtn.append(btn);
}

void multiturn_reset::align(int gap){
    int size = Lstbtn.size();
    int height;
    int width;

    if(size > 0){
        height = (ui->frame_btn->geometry().height()
                        - (gap * (size - 1))) / size;
        width = ui->frame_btn->geometry().width()
                        - (gap * 2);
        for(int i=0; i<size; i++){
            Lstbtn[i]->setGeometry(gap, (height + gap) * i,
                                  width, height);
        }
    }
}
