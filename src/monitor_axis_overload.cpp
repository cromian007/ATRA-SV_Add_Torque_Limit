#include "monitor_axis_overload.h"

monitor_axis_overload::monitor_axis_overload(QWidget *parent) :
    AxisMonitor(parent),
    sdoMonitor(SDOreadThread::getInstance()){

    timer = new QTimer(this);

    connect(timer, SIGNAL(timeout()), this, SLOT(onTimer()));
}

void monitor_axis_overload::initAxis(const bool &isRobotConf){

    if(isRobotConf){

        QMap<QString, QStringList> robotConf = system->getRobotConf();
        axisType = robotConf[DEF_CONF_AXISTYPE];
        axisNo = system->getNumAxis();
        QStringList axisNames;

        for(int i=1; i<=axisNo; i++){
            axisNames.append(tr("M_%1").arg(i));
        }

        for(int i=0; i<axisNo; i++){
            add(axisNames[i], "%");
        }

        align(3);

        resetData();
    }
}

void monitor_axis_overload::resetData(){

    QString str = NULL;
    int i = 0;

    getOverLoad();

    foreach(MON_AXIS axis, axisList){
        str.sprintf("%.3f", overLoad[i]);

        axis.data[0]->setText(str);     // present
        axis.data[1]->setText(str);     // min
        axis.data[2]->setText(str);     // max

        i++;
    }
}

void monitor_axis_overload::onTimer(){
    updateData(getOverLoad());
}

void monitor_axis_overload::showEvent(QShowEvent *){
    timer->start(100);
}

void monitor_axis_overload::hideEvent(QShowEvent *){
    timer->stop();
}

float* monitor_axis_overload::getOverLoad(){

    for(int i=0; i<axisNo; i++){
        overLoad[i] = sdoMonitor->g_saLoad[i]*0.1;
    }

    return overLoad;
}
