#include <math.h>
#include <QDebug>

#include "mainwindow.h"
#include "job_test_motion.h"
#include "ui_job_test_motion.h"
#include "dlg_messagebox.h"
#include "dlg_number.h"
#include "job_test_station.h"
#include "clickablewidgets.h"
#include "dlg_motionset.h"
#include <QGroupBox>

job_test_motion* job_test_motion::m_pInstance = NULL;

job_test_motion* job_test_motion::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_test_motion();
    }

    return m_pInstance;
}

job_test_motion::job_test_motion(QWidget *parent) : QWidget(parent),
        ui(new Ui::job_test_motion),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    initButtons();
    initWidgets();

    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                this, SLOT(updateStatus(MACRO_STATUS)));

    curSetting.motion = PICK_MOTION;
    curSetting.ext_motion = NORMAL_MOTION;
    curSetting.arm = LOWER_ARM;
    curSetting.dualArm = SINGLE_LEFT_ARM;

    updateMotionSetting(curSetting);

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(ontimer()));
}

job_test_motion::~job_test_motion(){
    delete ui;
}

void job_test_motion::initButtons(){

    ui->pushButton_stn_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->pushButton_stn_up->setIconSize(QSize(20, 20));
    ui->pushButton_stn_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->pushButton_stn_down->setIconSize(QSize(20, 20));
    ui->pushButton_slot_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->pushButton_slot_up->setIconSize(QSize(20, 20));
    ui->pushButton_slot_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->pushButton_slot_down->setIconSize(QSize(20, 20));
    ui->pushButton_run->setIcon(QIcon(":/icon/resource/play.png"));
    ui->pushButton_run->setIconSize(QSize(25, 25));
    ui->pushButton_stop->setIcon(QIcon(":/icon/resource/stop.png"));
    ui->pushButton_stop->setIconSize(QSize(25, 25));

    connect(ui->btn_w_checktest, SIGNAL(clicked()),
            this, SLOT(fuctionBtnclicked()));
    connect(ui->btn_l_low_wafer, SIGNAL(clicked()),
            this, SLOT(fuctionBtnclicked()));
    connect(ui->btn_r_low_wafer, SIGNAL(clicked()),
            this, SLOT(fuctionBtnclicked()));
    connect(ui->btn_l_up_wafer, SIGNAL(clicked()),
            this, SLOT(fuctionBtnclicked()));
    connect(ui->btn_r_up_wafer, SIGNAL(clicked()),
            this, SLOT(fuctionBtnclicked()));

    connect(ui->btn_settingchange,SIGNAL(clicked()),
            this,SLOT(motionSettingChange()));

    gotoBtns.append(ui->btn_wait_pos);
    gotoBtns.append(ui->btn_extend);
    gotoBtns.append(ui->btn_up);
    gotoBtns.append(ui->btn_down);
    gotoBtns.append(ui->btn_retract);

    foreach(QPushButton* btn, gotoBtns){
        connect(btn, SIGNAL(clicked()), this, SLOT(goToModeAction()));
    }

    connect(ui->pushButton_stn_up, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));
    connect(ui->pushButton_stn_down, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));
    connect(ui->pushButton_slot_up, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));
    connect(ui->pushButton_slot_down, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));
}

void job_test_motion::initWidgets(){

    addClickable(&ui->lcdNumber_station);
    addClickable(&ui->lcdNumber_slot);

    connect(ui->lcdNumber_station, SIGNAL(clicked()),
                this, SLOT(onEdit()));
    connect(ui->lcdNumber_slot, SIGNAL(clicked()),
                this, SLOT(onEdit()));
    setStationNo(1);
}

void job_test_motion::onEdit(){
    if(QWidget* widget = qobject_cast<QWidget*>(sender())){
        dlg_number numEdit;

        numEdit.autoPosition(widget);

        if(numEdit.exec() == QDialog::Accepted){
            if(widget == ui->lcdNumber_station){
                setStationNo(numEdit.getFValue());
            }
            else if(widget == ui->lcdNumber_slot){
                setSlotNo(numEdit.getFValue());
            }
        }
    }
}

void job_test_motion::showEvent(QShowEvent *){
    m_timer->start(500);
}

void job_test_motion::hideEvent(QHideEvent *){
    m_timer->stop();
}

void job_test_motion::ontimer(){

    QStringList valNames;
    QList<cn_variant> values;

    valNames.append(DEF_VAR_IS_LEFT_LOWWAFER);
    valNames.append(DEF_VAR_IS_RIGHT_LOWWAFER);
    valNames.append(DEF_VAR_IS_LEFT_UPWAFER);
    valNames.append(DEF_VAR_IS_RIGHT_UPWAFER);

    nrobo->getVariables(valNames,values);

    if(values[0].val.f32 > 0){
        ui->btn_l_low_wafer->setChecked(true);
        ui->btn_l_low_wafer->setText("LL Wafer\nExist");
    }
    else{
        ui->btn_l_low_wafer->setChecked(false);
        ui->btn_l_low_wafer->setText("LL Wafer\nNot Exist");
    }

    if(values[1].val.f32 > 0){
        ui->btn_r_low_wafer->setChecked(true);
        ui->btn_r_low_wafer->setText("LR Wafer\nExist");
    }
    else{
        ui->btn_r_low_wafer->setChecked(false);
        ui->btn_r_low_wafer->setText("LR Wafer\nNot Exist");
    }

    if(values[2].val.f32 > 0){
        ui->btn_l_up_wafer->setChecked(true);
        ui->btn_l_up_wafer->setText("UL Wafer\nExist");
    }
    else{
        ui->btn_l_up_wafer->setChecked(false);
        ui->btn_l_up_wafer->setText("UL Wafer\nNot Exist");
    }

    if(values[3].val.f32 > 0){
        ui->btn_r_up_wafer->setChecked(true);
        ui->btn_r_up_wafer->setText("UR Wafer\nExist");
    }
    else{
        ui->btn_r_up_wafer->setChecked(false);
        ui->btn_r_up_wafer->setText("UR Wafer\nNot Exist");
    }
}

void job_test_motion::fuctionBtnclicked(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    QString valName;
    cn_variant value;

    if(btn == ui->btn_w_checktest){
        if(ui->btn_w_checktest->isChecked()){
            ui->btn_w_checktest->setChecked(true);

            for(int i=0; i<gotoBtns.size();i++){
                gotoBtns[i]->setEnabled(false);
            }
        }
        else{
            ui->btn_w_checktest->setChecked(false);

            for(int i=0; i<gotoBtns.size();i++){
                gotoBtns[i]->setEnabled(true);
            }
        }
    }
    else if(btn == ui->btn_l_low_wafer){
        valName = DEF_VAR_IS_LEFT_LOWWAFER;
        value.val.f32 = (ui->btn_l_low_wafer->isChecked()) ? 1.0f : 0.0f;
    }
    else if(btn == ui->btn_r_low_wafer){
        valName = DEF_VAR_IS_RIGHT_LOWWAFER;
        value.val.f32 = (ui->btn_r_low_wafer->isChecked()) ? 1.0f : 0.0f;
    }
    else if(btn == ui->btn_l_up_wafer){
        valName = DEF_VAR_IS_LEFT_UPWAFER;
        value.val.f32 = (ui->btn_l_up_wafer->isChecked()) ? 1.0f : 0.0f;
    }
    else if(btn == ui->btn_r_up_wafer){
        valName = DEF_VAR_IS_RIGHT_UPWAFER;
        value.val.f32 = (ui->btn_r_up_wafer->isChecked()) ? 1.0f : 0.0f;
    }
    else{
        return;
    }

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
}

void job_test_motion::updateStatus(const MACRO_STATUS &macroStatus){

    switch(macroStatus){
        case MACRO_RUNNING:
            ui->pushButton_run->setIcon(QIcon(":/icon/resource/pause.png"));
            break;

        default:
            ui->pushButton_run->setIcon(QIcon(":/icon/resource/play.png"));
    }

    ui->pushButton_run->setIconSize(QSize(25, 25));
}

void job_test_motion::setStationNo(int stnNo){
    stnNO = stnNo;

    if(stnNo < 1){
        stnNO = 1;
    }

    if(stnNo > DEF_MAX_NUM_STATION){
        stnNO = DEF_MAX_NUM_STATION;
    }

    ui->lcdNumber_station->display(stnNO);

    setSlotNo(1);
}

void job_test_motion::setSlotNo(int slotNo){
    if(slotNo < 1){
        slotNO = 0;

        ui->lcdNumber_slot->display(slotNO);

        return;
    }

    QString valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNO);
    cn_variant value;

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value)
            == CN_ERR_NONE){
        if(slotNo > value.val.f32){
            slotNO = value.val.f32;
        }
        else{
            slotNO = slotNo;
        }
    }
    else{
        slotNO = 0;
    }

    ui->lcdNumber_slot->display(slotNO);
}

void job_test_motion::SetupParameter(){
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){

        if(btn == ui->pushButton_stn_up){
            setStationNo(stnNO + 1);
        }

        if(btn == ui->pushButton_stn_down){
            setStationNo(stnNO - 1);
        }

        if(btn == ui->pushButton_slot_up){
            setSlotNo(slotNO + 1);
        }

        if(btn == ui->pushButton_slot_down){
            setSlotNo(slotNO - 1);
        }
    }
}

void job_test_motion::stationVariableSet(){
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = ui->lcdNumber_station->intValue();
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = ui->lcdNumber_slot->intValue();
    values.append(value);

    nrobo->setVariables(valNames, values);
}


void job_test_motion::motionInformVariableSet(){

    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    valNames.append(VAR_MOTION_CURRENTCMD);
    value.type = CNVAR_FLOAT;

    if(curSetting.motion == PICK_MOTION){
        value.val.f32 = PICK_MOTION;
    }
    else if(curSetting.motion == PLACE_MOTION){
        value.val.f32 = PLACE_MOTION;
    }
    else{
        return;
    }

    values.append(value);

    valNames.append(VAR_MOTION_CURRENTEXTCMD);
    value.type = CNVAR_FLOAT;

    if(curSetting.ext_motion == NORMAL_MOTION){
        value.val.f32 = NORMAL_MOTION;
    }
    else if(curSetting.ext_motion == EXTEND_MOTION){
        value.val.f32 = EXTEND_MOTION;
    }
    else if(curSetting.ext_motion == RETRACT_MOTION){
        value.val.f32 = RETRACT_MOTION;
    }
    else{
        return;
    }

    values.append(value);

    valNames.append(VAL_MOTION_CURRENTARM);
    value.type = CNVAR_FLOAT;

    if(curSetting.arm == LOWER_ARM){
        value.val.f32 = LOWER_ARM;
    }
    else if(curSetting.arm == UPPER_ARM){
        value.val.f32 = UPPER_ARM;
    }
    else{
        return;
    }

    values.append(value);

    valNames.append(VAR_MOTION_CURRENTDUAL);
    value.type = CNVAR_FLOAT;

    if(curSetting.dualArm == SINGLE_LEFT_ARM){
        value.val.f32 = SINGLE_LEFT_ARM;
    }
    else if(curSetting.dualArm == SINGLE_RIGHT_ARM){
        value.val.f32 = SINGLE_RIGHT_ARM;
    }
    else if(curSetting.dualArm == DUAL_ARM){
        value.val.f32 = DUAL_ARM;
    }
    else{
        return;
    }

    values.append(value);

    nrobo->setVariables(valNames, values);
}

void job_test_motion::goToModeAction(){

    QString Pgname = "";

    if(!ckIsMoveable()){
        return;
    }

    stationVariableSet();
    motionInformVariableSet();

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if(btn == ui->btn_wait_pos){
            Pgname = DEF_MACRO_WAITPOS;
        }
        else if(btn == ui->btn_extend){
            Pgname = DEF_MACRO_EXTEND;
        }
        else if(btn == ui->btn_up){
            Pgname = DEF_MACRO_UP;
        }
        else if(btn == ui->btn_down){
            Pgname = DEF_MACRO_DOWN;
        }
        else if(btn == ui->btn_retract){
            Pgname = DEF_MACRO_RETRACT;
        }

        nrobo->executeProgram(0, Pgname, 1);
    }
}

bool job_test_motion::ckIsMoveable(){

    dlg_messagebox msg;

    if((system->getMode() != TEACH_AUTO)){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
        msg.exec();
        return false;
    }

    if(!system->isServo()){
        msg.msgInfo(MSG_FORBID, "critical", "Servo is turned off..");
        msg.exec();
        return false;
    }

    if(slotNO == 0){
        msg.msgInfo(MSG_FORBID, "error",
                        tr("Please choose\nthe slot number!"));
        msg.exec();
        return false;
    }

    return true;
}

void job_test_motion::on_pushButton_run_clicked(){

    QString Pgname;
    dlg_messagebox msg;

    switch(system->getMacroSt()){
        case MACRO_READY:
            if(!ckIsMoveable()){
                return;
            }
            if(!system->isSafePose()){
                msg.msgInfo(MSG_FORBID, "error",
                                "Move to safe position\nbefore run..");
                msg.exec();
                return;
            }

            stationVariableSet();
            motionInformVariableSet();

            if(curSetting.motion == PICK_MOTION){
                if(curSetting.ext_motion == NORMAL_MOTION){
                    Pgname = DEF_MACRO_PICK;
                }
                else if(curSetting.ext_motion == EXTEND_MOTION){
                    Pgname = DEF_MACRO_EXPICK;
                }
                else if(curSetting.ext_motion == RETRACT_MOTION){
                    Pgname = DEF_MACRO_REPICK;
                }
                else{
                    return;
                }
            }
            else if(curSetting.motion == PLACE_MOTION){
                if(curSetting.ext_motion == NORMAL_MOTION){
                    Pgname = DEF_MACRO_PLACE;
                }
                else if(curSetting.ext_motion == EXTEND_MOTION){
                    Pgname = DEF_MACRO_EXPLACE;
                }
                else if(curSetting.ext_motion == RETRACT_MOTION){
                    Pgname = DEF_MACRO_REPLACE;
                }
                else{
                    return;
                }
            }
            else{
                return;
            }

            nrobo->executeProgram(0, Pgname,1);
            return ;

        case MACRO_RUNNING:
            nrobo->holdProgram(0);
            break;

        case MACRO_PAUSE:
            nrobo->continueProgram(0);
            break;

        default:
            msg.msgInfo(MSG_FORBID, "critical", "Check connection or login");
            msg.exec();
    }
}

void job_test_motion::on_pushButton_stop_clicked(){    
    coreProgStop(0);
}

void job_test_motion::updateMotionSetting(MOTION_SET set){


    switch (set.motion) {
        case PICK_MOTION:
            if(set.ext_motion == NORMAL_MOTION){
                ui->label_motion->setText("PICK");
                curSetting.motion = PICK_MOTION;
                curSetting.ext_motion = NORMAL_MOTION;
            }
            else if(set.ext_motion == EXTEND_MOTION){
                ui->label_motion->setText("EX_PICK");
                curSetting.motion = PICK_MOTION;
                curSetting.ext_motion = EXTEND_MOTION;
            }
            else if(set.ext_motion == RETRACT_MOTION){
                ui->label_motion->setText("RE_PICK");
                curSetting.motion = PICK_MOTION;
                curSetting.ext_motion = RETRACT_MOTION;
            }
            else{
                return;
            }
            break;
        case PLACE_MOTION:
            if(set.ext_motion == NORMAL_MOTION){
                ui->label_motion->setText("PLACE");
                curSetting.motion = PLACE_MOTION;
                curSetting.ext_motion = NORMAL_MOTION;
            }
            else if(set.ext_motion == EXTEND_MOTION){
                ui->label_motion->setText("EX_PLACE");
                curSetting.motion = PLACE_MOTION;
                curSetting.ext_motion = EXTEND_MOTION;
            }
            else if(set.ext_motion == RETRACT_MOTION){
                ui->label_motion->setText("RE_PLACE");
                curSetting.motion = PLACE_MOTION;
                curSetting.ext_motion = RETRACT_MOTION;
            }
            else{
                return;
            }
            break;
        default:
            break;
    }

    switch(set.arm){
        case LOWER_ARM :
            ui->label_masterarm->setText("LOWER ARM");
            curSetting.arm = LOWER_ARM;
            break;
        case UPPER_ARM :
            ui->label_masterarm->setText("UPPER ARM");
            curSetting.arm = UPPER_ARM;
            break;
        default:
            break;
     }

    switch(set.dualArm){
        case SINGLE_LEFT_ARM:
            ui->label_dualarm->setText("SINGLE\nLEFT ARM");
            curSetting.dualArm = SINGLE_LEFT_ARM;
            break;
        case SINGLE_RIGHT_ARM:
            ui->label_dualarm->setText("SINGLE\nRIGHT ARM");
            curSetting.dualArm = SINGLE_RIGHT_ARM;
            break;
        case DUAL_ARM:
            ui->label_dualarm->setText("DUAL ARM");
            curSetting.dualArm = DUAL_ARM;
            break;
        default:
            break;
     }
}

void job_test_motion::motionSettingChange(){

    dlg_motionSet dlg;
    QWidget* widget = qobject_cast<QWidget*>(sender());

    dlg.setModal(true);
    dlg.autoPosition(widget);
    dlg.valueSetting(curSetting);

    if(dlg.exec() == QDialog::Accepted){
        curSetting = dlg.getValue();
        updateMotionSetting(curSetting);
    }
}

