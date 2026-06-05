#ifndef MONITOR_AXIS_SPEED_H
#define MONITOR_AXIS_SPEED_H

#include <QTimer>
#include <QStringList>
#include "axismonitor.h"
#include "monitor_sdo_data.h"


class monitor_axis_speed : public AxisMonitor{
    Q_OBJECT
private:
    SDOreadThread* sdoMonitor;
    QTimer* timer;
    QStringList axisType;

    float ppr[DEF_MAX_NUM_AXIS];
    float gear[DEF_MAX_NUM_AXIS];
    float speed[DEF_MAX_NUM_AXIS];

private:
    float* getSpeed();

protected:
    void showEvent(QShowEvent*);
    void hideEvent(QShowEvent*);

public:
    explicit monitor_axis_speed(QWidget *parent = 0);
    int axisNo;

private slots:
    void initAxis(const bool &isRobotConf);
    void resetData();
    void onTimer();
};

#endif // MONITOR_AXIS_SPEED_H
