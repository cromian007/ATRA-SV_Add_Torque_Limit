#include "monitor_axis_torque.h"


monitor_axis_torque::monitor_axis_torque(QWidget *parent) : AxisMonitor(parent){
//    connect(system, SIGNAL(torqueChanged(const float*)),
//                this, SLOT(updateData(const float*)));

    timer = new QTimer(this);

    connect(timer, SIGNAL(timeout()), this, SLOT(onTimer()));
}

void monitor_axis_torque::initAxis(const bool &isRobotConf){
    AxisMonitor::initAxis(isRobotConf);

    foreach(MON_AXIS axis, axisList){
        for(int i=0; i<3; i++){
            axis.unit[i]->setText("%");
        }
    }
}

void monitor_axis_torque::resetData(){
    QString str;
    int i = 0;
    getTorque();

    foreach(MON_AXIS axis, axisList)
    {
        str.sprintf("%.1f", torque[i++]);

        axis.data[0]->setText(str);     // present
        axis.data[1]->setText(str);     // min
        axis.data[2]->setText(str);     // max
    }
//    nrobo->resetMinMaxTorqueData();
}

void monitor_axis_torque::updateData(const float *data){
    int i = 0;
    QString str;

    foreach(MON_AXIS axis, axisList)
    {
        str.sprintf("%.1f", data[i]);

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

void monitor_axis_torque::showEvent(QShowEvent *){
    timer->start(100);
//    nrobo->startTorqueDataLogging(true);
}

void monitor_axis_torque::hideEvent(QShowEvent *){
    timer->stop();
//    delete timer;
//    nrobo->startTorqueDataLogging(false);
}

void monitor_axis_torque::onTimer(){
#if 0
    int* cur = nrobo->getMotorActualTorque();
    QString str;
    int i = 0;
    short tData;

    foreach(MON_AXIS axis, axisList){
        str.sprintf("%.1f", (__int16_t)cur[i] / 10.0f);
        axis.data[0]->setText(str);

        nrobo->getMinTorqueLogData(i, tData);
        str.sprintf("%.1f", tData / 10.0f);
        axis.data[1]->setText(str);

        nrobo->getMaxTorqueLogData(i, tData);
        str.sprintf("%.1f", tData / 10.0f);
        axis.data[2]->setText(str);

        i++;
    }
#else
    updateData(getTorque());
#endif
}

float* monitor_axis_torque::getTorque(){
//    int* cur = nrobo->getMotorActualTorque();
    short* cur = nrobo->getPDOT_Torque();
    int size = axisList.size();

    for(int i=0; i<size; i++){
        torque[i] = (__int16_t)cur[i] / 10.0f;
    }

    return torque;
}

