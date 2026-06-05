#include "monitor_axis_speed.h"


monitor_axis_speed::monitor_axis_speed(QWidget *parent) :
    AxisMonitor(parent),
    sdoMonitor(SDOreadThread::getInstance()){
//    connect(system, SIGNAL(speedChanged(const float*)),
//                this, SLOT(updateData(const float*)));
    timer = new QTimer(this);

    connect(timer, SIGNAL(timeout()), this, SLOT(onTimer()));
}

void monitor_axis_speed::initAxis(const bool &isRobotConf)
{
    if(isRobotConf)
    {
        QMap<QString, QStringList> robotConf = system->getRobotConf();
        axisType = robotConf[DEF_CONF_AXISTYPE];
        axisNo = system->getNumAxis();
        QStringList axisNames;
        QStringList confPPR = robotConf[DEF_CONF_AXISPPR];
        QStringList confGear = robotConf[DEF_CONF_AXIS_GEAR];

        for(int i=1; i<=axisNo; i++){
            axisNames.append(tr("M_%1").arg(i));
        }

        for(int i=0; i<axisNo; i++){
            if(axisType[i] == "T"){
                add(axisNames[i], "mm/s");
            }
            else{
                add(axisNames[i], "deg/s");
            }

            ppr[i] = confPPR[i].toFloat();
            gear[i] = confGear[i].toFloat();
        }

        align(3);

        resetData();
    }
}

void monitor_axis_speed::resetData(){
    QString str = NULL;
    int i = 0;

    getSpeed();

    foreach(MON_AXIS axis, axisList){
        str.sprintf("%.3f", speed[i]);

        axis.data[0]->setText(str);     // present
        axis.data[1]->setText(str);     // min
        axis.data[2]->setText(str);     // max

        i++;
    }
}

void monitor_axis_speed::onTimer(){
    updateData(getSpeed());
}

void monitor_axis_speed::showEvent(QShowEvent *){
    timer->start(100);
}

void monitor_axis_speed::hideEvent(QShowEvent *){
    timer->stop();
}

float* monitor_axis_speed::getSpeed()
{

    //240502 jylee Modify getSpeed
    long* cur = nrobo->getPDOT_Velocity();    

    for(int i=0; i<axisNo; i++)
    {
        if(axisType[i] == "T")
        {
            speed[i] = (cur[i] / ppr[i]) / gear[i];
        }
        else{
            speed[i] = (cur[i] / ppr[i]) * (360.0f / gear[i]);
        }
    }

    return speed;
}
