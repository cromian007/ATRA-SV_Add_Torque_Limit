#ifndef MONITOR_AXIS_TORQUE_H
#define MONITOR_AXIS_TORQUE_H

#include <QTimer>
#include "axismonitor.h"

class monitor_axis_torque : public AxisMonitor{
    Q_OBJECT
private:
    QTimer* timer;
    float torque[DEF_MAX_NUM_AXIS];

private:
    float* getTorque();

public:
    explicit monitor_axis_torque(QWidget *parent = 0);

protected:
    void showEvent(QShowEvent *);
    void hideEvent(QShowEvent *);

private slots:
    void initAxis(const bool &isRobotConf);
    void updateData(const float *data);
    void resetData();
    void onTimer();
};

#endif // MONITOR_AXIS_TORQUE_H
