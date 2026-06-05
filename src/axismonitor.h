#ifndef AXISMONITOR_H
#define AXISMONITOR_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>

#include "systemstatus.h"


struct MON_AXIS{
    QLabel* name;
    QLineEdit* data[3];
    QLabel* unit[3];
};

namespace Ui {
class AxisMonitor;
}

class AxisMonitor : public QWidget{
    Q_OBJECT
private:
    Ui::AxisMonitor *ui;

protected:
    SystemStatus* system;
    QList<MON_AXIS> axisList;

public:
    explicit AxisMonitor(QWidget *parent = 0);
    ~AxisMonitor();

protected:
    void add(QString name, QString unit);
    void align(int gap, int wName = 60, float perData = 70.0f);

public slots:
    virtual void initAxis(const bool &isRobotConf);
    virtual void updateData(const float *data);
    virtual void resetData();
};

#endif // AXISMONITOR_H
