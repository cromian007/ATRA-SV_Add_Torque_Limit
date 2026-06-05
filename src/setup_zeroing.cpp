#include "setup_zeroing.h"
#include "ui_setup_zeroing.h"

#include "dlg_number.h"
#include "mainwindow.h"
#include "systemstatus.h"
#include "dlg_messagebox.h"

#include <QDebug>

setup_zeroing::setup_zeroing(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::setup_zeroing),
    system(SystemStatus::getInstance()){

    ui->setupUi(this);    

    ui->btn_allzero->setText("Zeroing");
    ui->btn_cur_loca->setText("Load\nCurrent\nLocation");

    connect(system, SIGNAL(robotConfigLoaded(bool)),
                this, SLOT(initAxis(bool)));
    connect(ui->btn_allzero,SIGNAL(clicked()),
            this,SLOT(zeroing()));

    m_timer = new QTimer(this); //Timer
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimer()));
}

setup_zeroing::~setup_zeroing(){
    delete ui;
}

void setup_zeroing::showEvent(QShowEvent *){
    m_timer->start(200);
}

void setup_zeroing::hideEvent(QHideEvent *){
    m_timer->stop();
}

void setup_zeroing::onTimer(){
    QString str;

    float* joint = nrobo->getCurJoint();

    for(int i=0; i<LstLcd1.size(); i ++){

        str.sprintf("%8.3f", joint[i]);
        LstLcd1[i]->setText(str);
    }
}

void setup_zeroing::initAxis(const bool &isloaded){
    if(isloaded){
        int axisCount = nrobo->getAxisCount();
        QMap<QString, QStringList> robotConfig = system->getRobotConf();

        QStringList vaEnable = robotConfig[DEF_CONF_VAXIS_ENABLE];
        QStringList axisNames = robotConfig[DEF_CONF_AXISNAMES];
        QStringList axistype = robotConfig[DEF_CONF_AXIS_TYPE];

        if(!vaEnable.isEmpty()){
            if(vaEnable[0].toInt() > 0){
                axistype = robotConfig[DEF_CONF_VAXIS_TYPE];
            }
        }

        for(int i=axisNames.size(); i<axisCount; i++){
            axisNames.append(tr("A_%1").arg(i));
        }

        for(int i=axistype.size(); i<axisCount; i++){
            axistype.append("R");
        }

        for(int i=0; i<axisCount; i++){
            if(axistype[i] == "T"){
                add(axisNames[i],"mm");
            }
            else{
                add(axisNames[i],"deg");
            }
        }

        align(5);
    }
}

void setup_zeroing::add(QString name, QString unit)
{
    QLabel* axislabel = new QLabel(ui->frame_axisName);
    axislabel->setText(name);
    axislabel->setAlignment(Qt::AlignCenter);
    LstaxiLab.append(axislabel);

    QLineEdit* lcd1 = new QLineEdit(ui->frame_curloca);
    ClickableLineEdit* lcd2 = new ClickableLineEdit(ui->frame_zerooffset);

    lcd1->setFocusPolicy(Qt::NoFocus);
    lcd1->setAlignment(Qt::AlignRight);

    lcd2->setFocusPolicy(Qt::NoFocus);
    lcd2->setAlignment(Qt::AlignRight);

    lcd2->setText("0.000");

    connect(lcd2,SIGNAL(clicked()),this,SLOT(inputNumber()));

    LstLcd1.append(lcd1);
    LstLcd2.append(lcd2);

    QLabel* lab1 = new QLabel(ui->frame_curloca_unit);
    QLabel* lab2 = new QLabel(ui->frame_zerooffset_unit);

    lab1->setText(unit);
    lab2->setText(unit);

    lab1->setAlignment(Qt::AlignCenter);
    lab2->setAlignment(Qt::AlignCenter);

    LstUnitLab1.append(lab1);
    LstUnitLab2.append(lab2);
}

void setup_zeroing::align(int gap){
    int size = LstaxiLab.size();

    if(size > 0){
        int height = (ui->frame_axisName->geometry().height()
                        - (gap * (size - 1))) / size;
        int axisLabelWidth = ui->frame_axisName->geometry().width()
                        - (gap * 2);
        int lcdNumberWidth = ui->frame_curloca->geometry().width() - gap;
        int unitLabelWidth = ui->frame_curloca_unit->geometry().width()
                        - gap;

        for(int i=0; i<size; i++){
            LstaxiLab[i]->setGeometry(gap, (height + gap) * i,
                                axisLabelWidth, height);

            LstLcd1[i]->setGeometry(0, (height + gap) * i,
                               lcdNumberWidth, height);
            LstLcd2[i]->setGeometry(0, (height + gap) * i,
                                lcdNumberWidth, height);

            LstUnitLab1[i]->setGeometry(0, (height + gap) * i,
                                unitLabelWidth, height);
            LstUnitLab2[i]->setGeometry(0, (height + gap) * i,
                                unitLabelWidth, height);
        }
    }
}


void setup_zeroing::inputNumber(){
    dlg_number dlg;

    QString offset;

    dlg.setWindowTitle("Zero Offset");

    dlg.move(MainWindow::getInstance()->
             mapToGlobal(QPoint(480,115)));

    if(dlg.exec()){

        if(ClickableLineEdit* btn = qobject_cast<ClickableLineEdit*>(sender())){

            if(btn == LstLcd2[0]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[0]->setText(offset);
            }
            else if(btn == LstLcd2[1]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[1]->setText(offset);
            }
            else if(btn == LstLcd2[2]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[2]->setText(offset);
            }
            else if(btn == LstLcd2[3]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[3]->setText(offset);
            }
            else if(btn == LstLcd2[4]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[4]->setText(offset);
            }
            else if(btn == LstLcd2[5]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[5]->setText(offset);
            }
            else if(btn == LstLcd2[6]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[6]->setText(offset);
            }
            else if(btn == LstLcd2[7]){
                offset.sprintf("%8.3f", dlg.getFValue());
                LstLcd2[7]->setText(offset);
            }
        }
    }
    else return;
}
#if 0
//240502 jylee Modify Zeroing
void setup_zeroing::zeroing(){
    dlg_messagebox msg;
    dlg_messagebox msgq;

    float posArray[8];

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "No control", "Unauthorized..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Manual Mode");
        msg.exec();
        return;
    }

    if(SystemStatus::getInstance()->isServo()){
        msg.msgInfo(MSG_FORBID, "critical", "Servo is ON!\nTurn off the servo!");
        msg.exec();
        return;
    }

    msgq.msgInfo(MSG_QUESTION, "Zeroing", "Are you sure??");

    if(msgq.exec() == dlg_messagebox::Accepted){
        QPushButton* btn = qobject_cast<QPushButton*>(sender());

        for(int i=0; i<LstLcd2.size(); i++){
            posArray[i] = LstLcd2[i]->text().toFloat();
        }

        nrobo->setZeroingOffset(posArray,LstLcd2.size());

        if(btn == LstEditbtn[0]){
            nrobo->zeroing(1);
        }
        else if(btn == LstEditbtn[1]){
            nrobo->zeroing(2);
        }
        else if(btn == LstEditbtn[2]){
            nrobo->zeroing(4);
        }
        else if(btn == LstEditbtn[3]){
            nrobo->zeroing(8);
        }
        else{
            nrobo->zeroing(-1);
        }

        msg.msgInfo(MSG_INFORM,"Zeroing","Zeroing Complete!!");
        msg.exec();
    }
    else{
        return;
    }
}
#else
void setup_zeroing::zeroing()
{
    dlg_messagebox msg;
    dlg_messagebox msgq;
    int nRet;

    float posArray[8];

    if(!system->isLock())
    {
        msg.msgInfo(MSG_FORBID, "No control", "Unauthorized..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_MANUAL)
    {
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Manual Mode");
        msg.exec();
        return;
    }

    if(SystemStatus::getInstance()->isServo()){
        msg.msgInfo(MSG_FORBID, "critical", "Servo is ON!\nTurn off the servo!");
        msg.exec();
        return;
    }

    msgq.msgInfo(MSG_QUESTION, "Zeroing", "Are you sure??");

    if(msgq.exec() == dlg_messagebox::Accepted)
    {
        QPushButton* btn = qobject_cast<QPushButton*>(sender());

        for(int i=0; i<LstLcd2.size(); i++)
        {
            posArray[i] = LstLcd2[i]->text().toFloat();
        }

        nRet = nrobo->setZeroingOffset(posArray,LstLcd2.size());

        if(nRet != 0)
        {
            msg.msgInfo(MSG_FORBID, "critical", "setZeroingOffset Error");
            msg.exec();
            return;
        }

        nRet = nrobo->zeroing(-1);

        if(nRet != 0)
        {
            msg.msgInfo(MSG_FORBID, "critical", "zeroing Error");
            msg.exec();
            return;
        }


        msg.msgInfo(MSG_INFORM,"Zeroing","Zeroing Complete!!");
        msg.exec();
    }
    else{
        return;
    }
}
#endif

void setup_zeroing::on_btn_cur_loca_clicked(){
    QString str;
    float* joint = nrobo->getCurJoint();


    for(int i=0; i<LstLcd1.size(); i ++){

        str.sprintf("%8.3f", joint[i]);
        LstLcd2[i]->setText(str);
    }

}
