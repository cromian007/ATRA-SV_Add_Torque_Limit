#include "setup_device_actualtime.h"
#include "ui_setup_device_actualtime.h"
#include "mainwindow.h"
#include "qdebug.h"

setup_device_actualtime* setup_device_actualtime::m_pInstance = NULL;

setup_device_actualtime* setup_device_actualtime::getInstance()
{
    if(m_pInstance == NULL){
        m_pInstance = new setup_device_actualtime();
    }
    return m_pInstance;
}

setup_device_actualtime::setup_device_actualtime(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::setup_device_actualtime)
{
    ui->setupUi(this);

    opTime = new QTimer(this);    
    connect(opTime,SIGNAL(timeout()),this,SLOT(dispOptime()));

    curOptime_m = 0.0f;
    curOptime_h = 0.0f;
    curOptime_d = 0.0f;

    //2024_11_01_shha
    totalOptime_m = gINIDevActTime.stDevTotalOpTime.nMinute;
    totalOptime_h = gINIDevActTime.stDevTotalOpTime.nHour;
    totalOptime_d = gINIDevActTime.stDevTotalOpTime.nDay;
    //end 2024_11_01_shha

    runTimer();
}

setup_device_actualtime::~setup_device_actualtime()
{
    delete ui;
}

void setup_device_actualtime::timerStop()
{
    qDebug() << Q_FUNC_INFO << "Timer Stop!!!";
    opTime->stop();
}

void setup_device_actualtime::runTimer(){
    loadOptime();
    opTime->start(60000);
}

void setup_device_actualtime::dispOptime(){
    setOptime();
    loadOptime();
}

void setup_device_actualtime::loadOptime(){

    QString valName;
    cn_variant value;
    float loadOptime_d;
    float loadOptime_h;
    float loadOptime_m;

    valName = DEF_VAR_RUNTIMEM;
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value) != 0){
        value.val.f32 = 0.0f;
    }

    loadOptime_m = totalOptime_m;//value.val.f32;

    valName = DEF_VAR_RUNTIMEH;
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value) != 0){
        value.val.f32 = 0.0f;
    }

    loadOptime_h = totalOptime_h;//value.val.f32;

    valName = DEF_VAR_RUNTIMED;
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value) != 0){
        value.val.f32 = 0.0f;
    }

    loadOptime_d = totalOptime_d;//value.val.f32;

    ui->lcd_total_day->display((int)loadOptime_d);
    ui->lcd_total_time->display((int)loadOptime_h);
    ui->lcd_total_minutes->display((int)loadOptime_m);
}

void setup_device_actualtime::setOptime(){

    curOptime_m++;
    totalOptime_m++;//2024_11_01_shha

    if(curOptime_m >= 60){
        curOptime_m = 0;
        curOptime_h++;        

        //2024_11_01_shha
        gINIDevActTime.stDevTotalOpTime.nMinute = (int)totalOptime_m;
        gINIDevActTime.stDevTotalOpTime.nHour = (int)totalOptime_h;
        gINIDevActTime.stDevTotalOpTime.nDay = (int)totalOptime_d;

        gINIDevActTime.SaveIniFile(gPath.GetIniDevTotalOpTimeFilePath(), gPath.GetIniDevTotalOpTimeFileName(), true);
        //end 2024_11_01_shha
    }
    else if(curOptime_h >= 24){
        curOptime_h = 0;
        curOptime_d++;
    }

    //2024_11_01_shha
    if(totalOptime_m>=60)
    {
        totalOptime_m = 0;
        totalOptime_h++;
    }

    if(totalOptime_h>=24)
    {
        totalOptime_d++;
        totalOptime_h=0;
    }
    //end 2024_11_01_shha

    ui->lcd_cur_minutes->display((int)curOptime_m);
    ui->lcd_cur_time->display((int)curOptime_h);
    ui->lcd_cur_day->display((int)curOptime_d);
}

