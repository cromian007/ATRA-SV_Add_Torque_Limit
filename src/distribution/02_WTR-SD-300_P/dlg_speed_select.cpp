#include "dlg_speed_select.h"
#include "ui_dlg_speed_select.h"
#include "QDebug"

dlg_speed_select::dlg_speed_select(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dlg_speed_select),
    system(SystemStatus::getInstance()){

    ui->setupUi(this);
    setWindowTitle("SPEED SELECT");
    connect(ui->pb_low_speed,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_mid_speed,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_high_speed,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_speed_done,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_speed_cancle,SIGNAL(clicked()),this,SLOT(handdleButton()));
}

dlg_speed_select::~dlg_speed_select()
{
    delete ui;
}

void dlg_speed_select::showEvent(QShowEvent *){
}

void dlg_speed_select::handdleButton(){
       QPushButton* btn = qobject_cast<QPushButton*>(sender());

       if(btn == ui->pb_low_speed){
           g_iSpeed = DEF_ROBOT_SPEED_LOW;
           ui->pb_mid_speed->setChecked(false);
           ui->pb_high_speed->setChecked(false);
       }
       else if(btn == ui->pb_mid_speed){
           g_iSpeed = DEF_ROBOT_SPEED_MID;
           ui->pb_low_speed->setChecked(false);
           ui->pb_high_speed->setChecked(false);
       }
       else if(btn == ui->pb_high_speed){
           g_iSpeed = DEF_ROBOT_SPEED_HIGH;
           ui->pb_low_speed->setChecked(false);
           ui->pb_mid_speed->setChecked(false);
       }
       else if(btn == ui->pb_speed_done){
           accept();
       }
       else if(btn == ui->pb_speed_cancle){
           reject();
       }
}

void dlg_speed_select::valueSetting(int speed){
    switch(speed){
    case DEF_ROBOT_SPEED_LOW :
        ui->pb_low_speed->setChecked(true);
        break;
    case DEF_ROBOT_SPEED_MID :
        ui->pb_mid_speed->setChecked(true);
        break;
    case DEF_ROBOT_SPEED_HIGH :
        ui->pb_high_speed->setChecked(true);
        break;
    }
}

int dlg_speed_select::getValue(){
    return g_iSpeed;
}


