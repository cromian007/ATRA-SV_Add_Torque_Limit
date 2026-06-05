#include "dlg_speed_select.h"
#include "ui_dlg_speed_select.h"
#include "QDebug"

#include "clickablewidgets.h"
#include "../../Raon/Manager/CManagerRobot.h" //2025_01_23_shha SpeedTable

dlg_speed_select::dlg_speed_select(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dlg_speed_select),
    system(SystemStatus::getInstance())
{

    ui->setupUi(this);
    setWindowTitle("SPEED SELECT");  

    connect(ui->pb_low_speed,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_mid_speed,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_high_speed,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_speed_done,SIGNAL(clicked()),this,SLOT(handdleButton()));
    connect(ui->pb_speed_cancle,SIGNAL(clicked()),this,SLOT(handdleButton()));

    addClickable(&ui->lcdSpeed);
    connect(ui->lcdSpeed, SIGNAL(clicked()), this, SLOT(handleLcdEdit()));
}

dlg_speed_select::~dlg_speed_select()
{
    delete ui;
}

void dlg_speed_select::showEvent(QShowEvent *)
{
    //MainSpeed[LOW_SPEED] = robot_info.MainSpeedTable.value(LOW_SPEED);
    //MainSpeed[MID_SPEED] = robot_info.MainSpeedTable.value(MID_SPEED);
    //MainSpeed[HIGH_SPEED] = robot_info.MainSpeedTable.value(HIGH_SPEED);

    //2025_01_23_shha SpeedTable
    if(system->getLoginLevel() == DEVELOPER)
        ui->lcdSpeed->setVisible(true);
    else
        ui->lcdSpeed->setVisible(false);
}

void dlg_speed_select::handdleButton()
{
       QPushButton* btn = qobject_cast<QPushButton*>(sender());

       if(btn == ui->pb_low_speed)
       {
            //2025_01_23_shha SpeedTable
           g_iSpeed = robot_info.MainSpeedTable.value(LOW_SPEED);//DEF_ROBOT_SPEED_LOW;
           ui->pb_mid_speed->setChecked(false);
           ui->pb_high_speed->setChecked(false);
       }
       else if(btn == ui->pb_mid_speed)
       {
            //2025_01_23_shha SpeedTable
           g_iSpeed = robot_info.MainSpeedTable.value(MID_SPEED);//DEF_ROBOT_SPEED_MID;
           ui->pb_low_speed->setChecked(false);
           ui->pb_high_speed->setChecked(false);
       }
       else if(btn == ui->pb_high_speed)
       {
            //2025_01_23_shha SpeedTable
           g_iSpeed = robot_info.MainSpeedTable.value(HIGH_SPEED);//DEF_ROBOT_SPEED_HIGH;
           ui->pb_low_speed->setChecked(false);
           ui->pb_mid_speed->setChecked(false);
       }
       else if(btn == ui->pb_speed_done)
       {
           accept();
       }
       else if(btn == ui->pb_speed_cancle)
       {
           reject();
       }

       ui->lcdSpeed->display(QString :: number(g_iSpeed));
}


void dlg_speed_select::valueSetting(int speed)
{    
#if 0

    switch(speed)
    {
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

#else
    //2025_01_23_shha SpeedTable
    qDebug() << Q_FUNC_INFO << ">>>>>>>> Speed : " << speed;

    ui->pb_low_speed->setChecked(false);
    ui->pb_mid_speed->setChecked(false);
    ui->pb_high_speed->setChecked(false);

    if(speed == robot_info.MainSpeedTable.value(LOW_SPEED))         ui->pb_low_speed->setChecked(true);
    else if(speed == robot_info.MainSpeedTable.value(MID_SPEED))    ui->pb_mid_speed->setChecked(true);
    else if(speed == robot_info.MainSpeedTable.value(HIGH_SPEED))   ui->pb_high_speed->setChecked(true);

    if(system->getLoginLevel() > LEVEL_3) ui->lcdSpeed->display(QString :: number(speed));
    //end 2025_01_23_shha SpeedTable
#endif
}


int dlg_speed_select::getValue()
{
    return g_iSpeed;
}

void dlg_speed_select :: handleLcdEdit()
{
    Dlg_Numpad dlg;

    dlg.setPrevValue(QString :: number(g_iSpeed));
    dlg.setMinMaxValue(1.0f, 100.0f);
    dlg.exec();
    g_iSpeed = (int)dlg.getFValue();
    ui->lcdSpeed->display(QString :: number(g_iSpeed));

    valueSetting(g_iSpeed);

}
