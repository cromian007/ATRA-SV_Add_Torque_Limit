#ifndef MONAXISFOLLOWERR_H
#define MONAXISFOLLOWERR_H

#include "axismonitor.h"

class MonAxisFollowErr : public AxisMonitor{
    Q_OBJECT
private:
    QTimer* timer;

protected:
    void showEvent(QShowEvent*);
    void hideEvent(QShowEvent*);

public:
    explicit MonAxisFollowErr(QWidget *parent = 0);

private slots:
    void onTimer();
    void monOnServo(const bool &isServo);
    void updateData(const float *data);
    void resetData();
};

#endif // MONAXISFOLLOWERR_H
