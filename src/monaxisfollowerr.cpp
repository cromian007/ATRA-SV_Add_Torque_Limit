#include <QDebug>
#include <QTimer>

#include "monaxisfollowerr.h"
#include "systemstatus.h"

MonAxisFollowErr::MonAxisFollowErr(QWidget *parent) : AxisMonitor(parent){
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(onTimer()));

//    connect(SystemStatus::getInstance(), SIGNAL(servoChanged(bool)),
//                this, SLOT(monOnServo(bool)));
}

void MonAxisFollowErr::monOnServo(const bool &isServo){
    if(isServo){
        timer->start(100);
    }
    else{
        timer->stop();
    }
}

void MonAxisFollowErr::onTimer(){
    int numAxis = system->getNumAxis();
//    int args[2] = {0x60fc0020, 0x60630020};
    int iSlaveCnt = 0;
    int iDriverSlaveCnt = 0;
    QVector <CNR_SLAVE_TYPE> qvecValues;
    int args[3] = {0x60f40020, 0x60640020, 0x60630020};
    unsigned long values[3];
    float datas[numAxis];

    nrobo->getSlaveCount(iSlaveCnt);
    nrobo->getSlaveType(qvecValues);

    for(int i=0; i<iSlaveCnt; i++){
        if(qvecValues[i] == CNR_SLAVE_DRIVER)
        {
            nrobo->getSDO(i, args, 1, values);
            datas[iDriverSlaveCnt] = (__int32_t)values[0];
            iDriverSlaveCnt++;
        }
    }

    updateData(datas);
}

void MonAxisFollowErr::updateData(const float *data){
    int i = 0;
    QString str;

    foreach(MON_AXIS axis, axisList){
        str.sprintf("%d", (int)data[i]);

        axis.data[0]->setText(str);         // present

        if(axis.data[1]->text().toFloat() > data[i]){
            axis.data[1]->setText(str);     // min
        }

        if(axis.data[2]->text().toFloat() < data[i]){
            axis.data[2]->setText(str);     // max
        }

        i++;
    }
}

void MonAxisFollowErr::resetData(){
    QString str;

    foreach(MON_AXIS axis, axisList){
        str.sprintf("%d", 0);

        axis.data[0]->setText(str);     // present
        axis.data[1]->setText(str);     // min
        axis.data[2]->setText(str);     // max
    }
}

void MonAxisFollowErr::showEvent(QShowEvent *){
    timer->start(100);
}

void MonAxisFollowErr::hideEvent(QShowEvent *){
    timer->stop();
}

