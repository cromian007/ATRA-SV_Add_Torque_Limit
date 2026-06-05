#ifndef SETUP_DEVICE_TIME_H
#define SETUP_DEVICE_TIME_H

#include <QWidget>
#include <QTime>
#include <QDate>
#include "systemstatus.h"

namespace Ui {
class setup_device_time;
}

class setup_device_time : public QWidget{
    Q_OBJECT
public:
    ~setup_device_time();

    static setup_device_time* getInstance();

private slots:
    void handdleButton();

    void on_btn_setTime_clicked();

protected:
    virtual void showEvent(QShowEvent *);

private:
    Ui::setup_device_time *ui;

    explicit setup_device_time(QWidget *parent = 0);

    static setup_device_time* m_pInstance;

    QString strTime_year, strTime_month, strTime_day;
    QString strTime_hour, strTime_min, strTime_sec;

    int curTime_year, curTime_month, curTime_day;
    int curTime_hour, curTime_min, curTime_sec;

    SystemStatus* system;
};

#endif // SETUP_DEVICE_TIME_H
