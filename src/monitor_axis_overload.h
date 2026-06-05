#ifndef MONITOR_AXIS_OVERLOAD_H
#define MONITOR_AXIS_OVERLOAD_H

#include <QTimer>
#include <QStringList>
#include "axismonitor.h"
#include "monitor_sdo_data.h"
#include "systemstatus.h"

namespace Ui {
class monitor_axis_overload;
}

class monitor_axis_overload : public AxisMonitor
{
    Q_OBJECT

private:
    SDOreadThread* sdoMonitor;
    QTimer* timer;
    QStringList axisType;
    int axisNo;
    float* getOverLoad();
    float overLoad[DEF_MAX_NUM_AXIS];

protected:
    void showEvent(QShowEvent*);
    void hideEvent(QShowEvent*);

public:
    explicit monitor_axis_overload(QWidget *parent = 0);

private slots:
    void initAxis(const bool &isRobotConf);
    void resetData();
    void onTimer();
};

#endif // MONITOR_AXIS_OVERLOAD_H
