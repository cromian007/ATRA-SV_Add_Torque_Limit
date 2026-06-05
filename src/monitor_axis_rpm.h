#ifndef MONITOR_AXIS_RPM_H
#define MONITOR_AXIS_RPM_H

#include <QTimer>
#include <QStringList>
#include "axismonitor.h"

//2025_03_10_shha rpm
class monitor_axis_rpm : public AxisMonitor
{
    Q_OBJECT

private:
    void showEvent(QShowEvent *);
    void hideEvent(QShowEvent *);

    float* getSpeed();
    QTimer* timer;
    float ppr[DEF_MAX_NUM_AXIS];    //pulse per revolution
    float pps[DEF_MAX_NUM_AXIS];    //pulse per sec
    float rpm[DEF_MAX_NUM_AXIS];    //pulse per minute


public:
    explicit monitor_axis_rpm(QWidget *parent = 0);
    int axisNo;

private slots:
    void initAxis(const bool &isRobotConf) override;
    void resetData()override;
    void onTimer();

};

#endif // MONITOR_AXIS_RPM_H
