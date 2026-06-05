#include "monitor_axis_rpm.h"

//2025_03_10_shha rpm
monitor_axis_rpm::monitor_axis_rpm(QWidget* parent):AxisMonitor(parent)
{
    timer = new QTimer(this);
    connect( timer, SIGNAL(timeout()), this, SLOT(onTimer()) );
}

void monitor_axis_rpm :: showEvent(QShowEvent *)
{
    timer->start(100);
}

void monitor_axis_rpm :: hideEvent(QShowEvent *)
{
    timer->stop();
}

void monitor_axis_rpm :: onTimer()
{
    updateData(getSpeed());
}

void monitor_axis_rpm::initAxis(const bool &isRobotConf)
{

    if(isRobotConf)
    {
        QMap<QString, QStringList>robotConf = system->getRobotConf();
        QStringList confPPR = robotConf[DEF_CONF_AXISPPR];
        QStringList axisNames;

        axisNo = system->getNumAxis();
        for(int i=1; i<=axisNo; i++)
        {
            axisNames.append(tr("M_%1").arg(i));
        }
        for(int i=0; i<axisNo; i++)
        {
            add(axisNames[i], "rpm");
            ppr[i] = confPPR[i].toFloat();
        }

        align(3);

        resetData();
    }

}

void monitor_axis_rpm::resetData()
{

    QString str = NULL;
    int i = 0;

    getSpeed();

    foreach(MON_AXIS axis, axisList){
        str.sprintf("%.3f", 0.0);

        axis.data[0]->setText(str);     // present
        axis.data[1]->setText(str);     // min
        axis.data[2]->setText(str);     // max

        i++;
    }

}

float* monitor_axis_rpm :: getSpeed()
{
    int i=0;
    long *cur = nrobo->getPDOT_Velocity();
    for(i=0; i < axisNo; i++)
    {
        rpm[i] = cur[i] / ppr[i] * 60.0;
    }

    return rpm;
}
