#include "setup_device_time.h"
#include "ui_setup_device_time.h"

#ifdef DEF_TYPE_LIB
#include "cuiapi.h"
#else
#include "cnrobo.h"
#endif
#include "dlg_number.h"
#include "mainwindow.h"
#include "mainwindow.h"
#include "dlg_messagebox.h"

#include <QDebug>
#include <QThread>
#include <QProcess>

setup_device_time* setup_device_time::m_pInstance = NULL;

setup_device_time* setup_device_time::getInstance()
{
    if(m_pInstance == NULL)
    {
        m_pInstance = new setup_device_time();
    }
    return m_pInstance;
}

setup_device_time::setup_device_time(QWidget *parent) :
        QWidget(parent),
        ui(new Ui::setup_device_time),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    ui->btn_year_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_month_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_day_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_hour_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_minute_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_sec_up->setIcon(QIcon(":/icon/resource/up.png"));

    ui->btn_year_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_month_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_day_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_hour_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_minute_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_sec_down->setIcon(QIcon(":/icon/resource/down.png"));


    foreach(QObject* element, this->children())
    {
        if(QWidget* widget = qobject_cast<QWidget*>(element))
        {
            if(QPushButton* button = qobject_cast<QPushButton*>(widget))
            {
                button->setIconSize(QSize(15, 15));
                connect(button, SIGNAL(clicked()), this, SLOT(handdleButton()));
            }
        }
    }

    ui->btn_setTime->setText("SET\nTIME");
}


setup_device_time::~setup_device_time()
{
    delete ui;
}


void setup_device_time::showEvent(QShowEvent *){
    QString strTime;

    nrobo->getDateTime(strTime);


    QDateTime now = QDateTime::fromString(strTime, Qt::ISODate);//strTime);//"yyyy-MM-ddThh:mm::ss");

    ui->lcdNumber_year->display(now.toString("yyyy"));
    ui->lcdNumber_month->display(now.toString("MM"));
    ui->lcdNumber_day->display(now.toString("dd"));

    ui->lcdNumber_hour->display(now.toString("hh"));
    ui->lcdNumber_minute->display(now.toString("mm"));
    ui->lcdNumber_second->display(now.toString("ss"));

    curTime_year = ui->lcdNumber_year->intValue();
    curTime_month = ui->lcdNumber_month->intValue();
    curTime_day = ui->lcdNumber_day->intValue();
    curTime_hour = ui->lcdNumber_hour->intValue();
    curTime_min = ui->lcdNumber_minute->intValue();
    curTime_sec = ui->lcdNumber_second->intValue();

    strTime_year.sprintf("%02d", curTime_year);
    strTime_month.sprintf("%02d", curTime_month);
    strTime_day.sprintf("%02d", curTime_day);
    strTime_hour.sprintf("%02d", curTime_hour);
    strTime_min.sprintf("%02d", curTime_min);
    strTime_sec.sprintf("%02d", curTime_sec);
}


void setup_device_time::handdleButton(){
    dlg_messagebox msg;

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){

        // year ////////////////////////////////////////////////
        if(btn == ui->btn_year_up){

            if(curTime_year == 2100){
                curTime_year = 1900;
            }
            else{
                curTime_year++;
            }

            strTime_year.sprintf("%4d", curTime_year);
            ui->lcdNumber_year->display(strTime_year);
        }

        else if(btn == ui->btn_year_down){            

            if(curTime_year == 1900){
                curTime_year = 2100;
            }
            else{
                curTime_year--;
            }
            strTime_year.sprintf("%4d", curTime_year);
            ui->lcdNumber_year->display(strTime_year);
        }
        else if(btn == ui->btn_year_edit){

            dlg_number dlg;

            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(480,115)));

            if(dlg.exec()){

                if(dlg.getFValue() != (int)dlg.getFValue() ||
                        dlg.getFValue() < 1900 ||
                        dlg.getFValue() > 2100){

                    msg.msgInfo(MSG_FORBID,"critical","1900~2100");
                    msg.exec();
                    return;
                }
                else{
                    curTime_year = dlg.getFValue();

                    strTime_year.sprintf("%4d", curTime_year);
                    ui->lcdNumber_year->display(strTime_year);
                }
            }
            else return;
        }
        //  month  ///////////////////////////////////////////////
        else if(btn == ui->btn_month_up){            

            if(curTime_month == 12){
                curTime_month = 1;
            }
            else{
                curTime_month++;
            }

            strTime_month.sprintf("%02d", curTime_month);
            ui->lcdNumber_month->display(strTime_month);
        }

        else if(btn == ui->btn_month_down){            

            if(curTime_month == 1){
                curTime_month = 12;
            }
            else{
                curTime_month--;
            }

            strTime_month.sprintf("%02d", curTime_month);
            ui->lcdNumber_month->display(strTime_month);
        }
        else if(btn == ui->btn_month_edit){

            dlg_number dlg;

            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(480,115)));

            if(dlg.exec()){

                if(dlg.getFValue() != (int)dlg.getFValue() ||
                        dlg.getFValue() < 1 ||
                        dlg.getFValue() > 12){

                    msg.msgInfo(MSG_FORBID,"critical","1~12");
                    msg.exec();
                    return;
                }
                else{
                    curTime_month = dlg.getFValue();

                    strTime_month.sprintf("%02d", curTime_month);
                    ui->lcdNumber_month->display(strTime_month);
                }
            }

        }

        //  day ////////////////////////////////////////////////
        else if(btn == ui->btn_day_up){           

            if(curTime_day == 31){
                curTime_day = 1;
            }
            else{
                curTime_day++;
            }

            strTime_day.sprintf("%02d", curTime_day);
            ui->lcdNumber_day->display(strTime_day);
        }

        else if(btn == ui->btn_day_down){            

            if(curTime_day == 1){
                curTime_day = 31;
            }
            else{
                curTime_day--;
            }

            strTime_day.sprintf("%02d", curTime_day);
            ui->lcdNumber_day->display(strTime_day);
        }
        else if(btn == ui->btn_day_edit){

            dlg_number dlg;

            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(0,115)));

            if(dlg.exec()){

                if(dlg.getFValue() != (int)dlg.getFValue() ||
                        dlg.getFValue() < 1 ||
                        dlg.getFValue() > 31){

                    msg.msgInfo(MSG_FORBID,"critical","1~31");
                    msg.exec();
                    return;
                }
                else{
                    curTime_day = dlg.getFValue();

                    strTime_day.sprintf("%02d", curTime_day);
                    ui->lcdNumber_day->display(strTime_day);
                }
            }

        }


        // hour ///////////////////////////////////////////////
        else if(btn == ui->btn_hour_up){            

            if(curTime_hour == 23){
                curTime_hour = 0;
            }
            else{
                curTime_hour++;
            }

            strTime_hour.sprintf("%02d", curTime_hour);
            ui->lcdNumber_hour->display(strTime_hour);
        }

        else if(btn == ui->btn_hour_down){

            if(curTime_hour == 0){
                curTime_hour = 23;
            }
            else{
                curTime_hour--;
            }

            strTime_hour.sprintf("%02d", curTime_hour);
            ui->lcdNumber_hour->display(strTime_hour);
        }
        else if(btn == ui->btn_hour_edit){

            dlg_number dlg;

            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(480,115)));

            if(dlg.exec()){

                if(dlg.getFValue() != (int)dlg.getFValue() ||
                        dlg.getFValue() < 0 ||
                        dlg.getFValue() > 23){

                    msg.msgInfo(MSG_FORBID,"critical","0~23");
                    msg.exec();
                    return;
                }
                else{
                    curTime_hour = dlg.getFValue();

                    strTime_hour.sprintf("%02d", curTime_hour);
                    ui->lcdNumber_hour->display(strTime_hour);
                }
            }
        }

        // minute //////////////////////////////////////////////
        else if(btn == ui->btn_minute_up){

            if(curTime_min == 59){
                curTime_min = 0;
            }
            else{
                curTime_min++;
            }

            strTime_min.sprintf("%02d", curTime_min);
            ui->lcdNumber_minute->display(strTime_min);
        }

        else if(btn == ui->btn_minute_down){

            if(curTime_min == 0){
                curTime_min = 59;
            }
            else{
                curTime_min--;
            }

            strTime_min.sprintf("%02d", curTime_min);
            ui->lcdNumber_minute->display(strTime_min);
        }
        else if(btn == ui->btn_minute_edit){

            dlg_number dlg;

            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(480,115)));

            if(dlg.exec()){

                if(dlg.getFValue() != (int)dlg.getFValue() ||
                        dlg.getFValue() < 0 ||
                        dlg.getFValue() > 59){

                    msg.msgInfo(MSG_FORBID,"critical","0~59");
                    msg.exec();
                    return;
                }
                else{
                    curTime_min = dlg.getFValue();

                    strTime_min.sprintf("%02d", curTime_min);
                    ui->lcdNumber_minute->display(strTime_min);
                }
            }
        }        

        // second ////////////////////////////////////////////////
        else if(btn == ui->btn_sec_up){

            if(curTime_sec == 59){
                curTime_sec = 0;
            }
            else{
                curTime_sec++;
            }

            strTime_sec.sprintf("%02d", curTime_sec);
            ui->lcdNumber_second->display(strTime_sec);
        }

        else if(btn == ui->btn_sec_down){

            if(curTime_sec == 0){
                curTime_sec = 59;
            }
            else{
                curTime_sec--;
            }

            strTime_sec.sprintf("%02d", curTime_sec);
            ui->lcdNumber_second->display(strTime_sec);
        }
        else if(btn == ui->btn_sec_edit){

            dlg_number dlg;

            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(0,115)));

            if(dlg.exec()){

                if(dlg.getFValue() != (int)dlg.getFValue() ||
                        dlg.getFValue() < 0 ||
                        dlg.getFValue() > 59){

                    msg.msgInfo(MSG_FORBID,"critical","0~59");
                    msg.exec();
                    return;
                }
                else{
                    curTime_sec = dlg.getFValue();

                    strTime_sec.sprintf("%02d", curTime_sec);
                    ui->lcdNumber_second->display(strTime_sec);
                }
            }
        }
    }
}

void setup_device_time::on_btn_setTime_clicked(){

    dlg_messagebox msg;
    QProcess bash;

    QString set_str = tr("%1-%2-%3T%4:%5:%6").arg(strTime_year).arg(strTime_month)
            .arg(strTime_day).arg(strTime_hour).arg(strTime_min).arg(strTime_sec);

    QDateTime now = QDateTime::fromString(set_str,Qt::ISODate);

    msg.msgInfo(MSG_INFORM, "Time Setting", "Save completed!");
    msg.exec();

    msg.msgInfo(MSG_QUESTION, "Time Setting", "You must System restart for apply to time!\nContinue?");

    if(msg.exec() == dlg_messagebox::Rejected){
        return;
    }
    else{
        nrobo->setDateTime(now.toString(Qt::ISODate));
        bash.start("hwclock -w");
        bash.waitForFinished(-1);
        bash.start("sync");
        bash.waitForFinished(-1);
        bash.start("reboot");
        bash.waitForFinished(-1);
    }
}
