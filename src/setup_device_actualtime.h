#ifndef SETUP_DEVICE_ACTUALTIME_H
#define SETUP_DEVICE_ACTUALTIME_H

#include <QWidget>
#include "define_variable.h"
#include "mainwindow.h"

namespace Ui {
class setup_device_actualtime;
}

class setup_device_actualtime : public QWidget
{
    Q_OBJECT

public:
    explicit setup_device_actualtime(QWidget *parent = 0);
    static setup_device_actualtime* getInstance();
    ~setup_device_actualtime();
    void timerStop();

private :
    float curOptime_m;
    float curOptime_h;
    float curOptime_d;

    //2024_11_01_shha
    float totalOptime_m;
    float totalOptime_h;
    float totalOptime_d;
    //end 2024_11_01_shha

private:
    Ui::setup_device_actualtime *ui;
    QTimer* opTime;
    MainWindow* main;
    static setup_device_actualtime* m_pInstance;

    void loadOptime();
    void setOptime();
    void runTimer();

private slots:
    void dispOptime();

};

#endif // SETUP_DEVICE_ACTUALTIME_H
