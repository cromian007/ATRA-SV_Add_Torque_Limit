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
    curSetting.masterarm = LOWER_ARM;
    curSetting.isDualarm = SINGLE_ARM;
    updateMotionSetting(curSetting);

//GRIP_MAPPING BEGIN
    isMapRun = FALSE;
    isMapTeachRun = FALSE;

    //initMapWidgets();
//GRIP_MAPPING END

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

    connect(ui->btn_settingchange,SIGNAL(clicked()),
            this,SLOT(motionSettingChange()));

    gotoBtns.append(ui->btn_wait_pos);
    gotoBtns.append(ui->btn_extend);  
    gotoBtns.append(ui->btn_up);
    gotoBtns.append(ui->btn_down);
    gotoBtns.append(ui->btn_retract);

    //2024_09_03_shha
    gotoBtns.append(ui->btn_teach);

    foreach(QPushButton* btn, gotoBtns)
    {
        connect(btn, SIGNAL(clicked()), this, SLOT(goToModeAction()));
    }

    connect(ui->pushButton_stn_up, SIGNAL(clicked()), this, SLOT(SetupParameter()));
    connect(ui->pushButton_stn_down, SIGNAL(clicked()), this, SLOT(SetupParameter()));
    connect(ui->pushButton_slot_up, SIGNAL(clicked()), this, SLOT(SetupParameter()));
    connect(ui->pushButton_slot_down, SIGNAL(clicked()), this, SLOT(SetupParameter()));
    connect(ui->pushButton_rmr_left, SIGNAL(clicked()), this, SLOT(rmrReadypos()));
    connect(ui->pushButton_rmr_right, SIGNAL(clicked()), this, SLOT(rmrReadypos()));

    ui->radioButton_lower->setChecked(TRUE);
    connect(ui->pushButton_grip_test, SIGNAL(clicked()), this, SLOT(on_btn_clicked_in_grip_tab()));
    connect(ui->pushButton_save_grip_time, SIGNAL(clicked()), this, SLOT(on_btn_clicked_in_grip_tab()));
}

void job_test_motion::initWidgets(){

    addClickable(&ui->lcdNumber_station);
    addClickable(&ui->lcdNumber_slot);

    connect(ui->lcdNumber_station, SIGNAL(clicked()), this, SLOT(onEdit()));
    connect(ui->lcdNumber_slot, SIGNAL(clicked()), this, SLOT(onEdit()));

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

/*
void job_test_motion::fuctionBtnclicked(){


    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_visiontest){
        if(ui->btn_visiontest->isChecked()){
            ui->btn_visiontest->setChecked(true);

            for(int i=0; i<gotoBtns.size();i++){
                gotoBtns[i]->setEnabled(false);
            }
        }
        else{
            ui->btn_visiontest->setChecked(false);

            for(int i=0; i<gotoBtns.size();i++){
                gotoBtns[i]->setEnabled(true);
            }
        }
    }
}
*/

void job_test_motion::showEvent(QShowEvent *){
    m_timer->start(500);
}

void job_test_motion::hideEvent(QHideEvent *){
    m_timer->stop();
}


void job_test_motion::ontimer(){
//    ui->lineEdit_curcycle->setText(QString::number(nrobo->getCurProgramCycle(0)));
    //updateMapStatus();    //2024_08_20_shha
    update_grip_time();
}


void job_test_motion::updateStatus(const MACRO_STATUS &macroStatus){
    switch(macroStatus){
        case MACRO_RUNNING:
            ui->pushButton_run->setIcon(QIcon(":/icon/resource/pause.png"));
            break;

        default:
            ui->pushButton_run->setIcon(QIcon(":/icon/resource/play.png"));

            //GRIP_MAPPING BEGIN
            if(isMapRun == TRUE)
            {
                if(nrobo->isError()){
                    isMapRun = FALSE;
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_FORBID, "Not Saved", "Map Operation is not Completed.\nPlease Check error\n(Please check 'Map calibration is Done')");
                    msg.exec();
                    break;
                }
                else{
                    nrobo->saveVariable();
                    isMapRun = FALSE;
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_INFORM, "Saved", "Map Operation is Completed");
                    msg.exec();
                }
            }
            if(isMapTeachRun == TRUE)
            {
                if(nrobo->isError()){
                    isMapTeachRun = FALSE;
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_FORBID, "Not Saved", "Map Calibration is not Completed.\nPlease Check error");
                    msg.exec();
                    break;
                }
                else{
                    nrobo->saveVariable();
                    isMapTeachRun = FALSE;
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_INFORM, "Saved", "Map Calibration is Completed");
                    msg.exec();
                }
            }
        break;

            //GRIP_MAPPING END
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

/*
void job_test_motion::setCycleNum(int cycleNum){
    if(cycleNum < 1){
        ui->lineEdit_cycle ->setText("INF");
    }
    else{
        ui->lineEdit_cycle->setText(QString::number(cycleNum));
    }
}
*/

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

void job_test_motion::rmrReadypos(){

    QString Pgname;
    int rmrHint;
    QString valName;
    cn_variant value;
    dlg_messagebox msg;

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if(btn == ui->pushButton_rmr_left){
            rmrHint = 1;
        }
        if(btn == ui->pushButton_rmr_right){
            rmrHint = 2;
        }
    }

    if(!system->isSafePose()){
        msg.msgInfo(MSG_FORBID, "error","Move to safe position\nbefore run..");
        msg.exec();
        return;
    }

    //2024_10_31_shha
    if(!system->isHome()){
        msg.msgInfo(MSG_FORBID, "error","Move to Home\nbefore run..");
        msg.exec();
        return;
    }

    valName = VAR_MOTION_READYRMR;
    value.val.f32 = rmrHint;
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
    Pgname = DEF_MACRO_RMRREADY;
    nrobo->executeProgram(0, Pgname,1);
}

void job_test_motion::update_grip_time(){

    QStringList valNames;
    QList<cn_variant> values;


    if(ui->radioButton_lower->isChecked())
    {
        valNames.append("test_grip_time_l");
        valNames.append("test_ungrip_time_l");
    }
    else
    {
        valNames.append("test_grip_time_u");
        valNames.append("test_ungrip_time_u");
    }

    nrobo->getVariables(valNames,values);

    ui->lineEdit_grip_time->setText(QString::number(values[0].val.f32));
    ui->lineEdit_ungrip_time->setText(QString::number(values[1].val.f32));
}


void job_test_motion::on_btn_clicked_in_grip_tab(){

    QString Pgname;
    QString valName;
    cn_variant value;

    QStringList valNames;
    QList<cn_variant> values;

    dlg_messagebox msg;



    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID,"critical","Unauthorized..");
        msg.exec();

        return;
    }

    if((system->getMode() != TEACH_AUTO)){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
        msg.exec();

        return;
    }
    if(!system->isServo()){
        msg.msgInfo(MSG_FORBID, "critical", "Servo is turned off..");
        msg.exec();

        return;
    }

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->pushButton_grip_test){
        if(ui->pushButton_grip_test->text() == "TEST")
        {
            ui->pushButton_grip_test->setText(QString("STOP"));
            ui->radioButton_lower->setEnabled(FALSE);
            ui->radioButton_upper->setEnabled(FALSE);
            ui->pushButton_save_grip_time->setEnabled(FALSE);

            valName = "test_grip_arm";
            if(ui->radioButton_lower->isChecked())
            {
                value.val.f32 = 0;//lower
            }
            else
            {
                value.val.f32 = 1;//upper
            }

            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
            Pgname = "get_grip_time";
            nrobo->executeProgram(0, Pgname,-1);
        }
        else
        {
            ui->pushButton_grip_test->setText(QString("TEST"));
            ui->radioButton_lower->setEnabled(TRUE);
            ui->radioButton_upper->setEnabled(TRUE);
            ui->pushButton_save_grip_time->setEnabled(TRUE);
            nrobo->holdProgram(0);
        }
    }
    else if(btn == ui->pushButton_save_grip_time){

        msg.msgInfo(MSG_QUESTION, "SAVE", "Are you sure\nyou want to save Data?");

        if(msg.exec() == dlg_messagebox::Rejected){
            return;
        }

        if(ui->radioButton_lower->isChecked())
        {
            valNames.append("test_grip_time_l");
            valNames.append("test_ungrip_time_l");
            nrobo->getVariables(valNames,values);

            valName = "wait_grip_time_l";
            value.val.f32 = values[0].val.f32 * 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

            valName = "wait_ungrip_time_l";
            value.val.f32 = values[1].val.f32 * 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
        }
        else
        {
            valNames.append("test_grip_time_u");
            valNames.append("test_ungrip_time_u");
            nrobo->getVariables(valNames,values);

            valName = "wait_grip_time_u";
            value.val.f32 = values[0].val.f32 * 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

            valName = "wait_ungrip_time_u";
            value.val.f32 = values[1].val.f32 * 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
        }

        msg.msgInfo(MSG_INFORM,"complete","Save Complete!");
        msg.exec();
    }

}

void job_test_motion::goToModeAction()
{

    QString Pgname;
    cn_variant value;
    dlg_messagebox msg;

    int stnNo, ret;

    if(!ckIsMoveable()){
        return;
    }

   variableApply();

   //2024_11_18_Shha
   stnNo = ui->lcdNumber_station->intValue();
   ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value);
   if( (ret!=0) || (value.val.f32!=1.0f) )
   {
       msg.msgInfo(MSG_FORBID, "error", "Station not set");
       msg.exec();
       return;
   }
   //end 2024_11_18_shha

    QString valName = VAR_MOTION_CURRENTCMD;

    if(curSetting.motion == PLACE_MOTION){
        value.val.f32 = 1.0f;
    }
    else{
        value.val.f32 = 0.0f;
    }

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value,true);

    switch(curSetting.masterarm){
        case LOWER_ARM :
            valName = VAL_MOTION_CURRENTARM;
            value.val.f32 = LOWER_ARM;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
        break;
        case UPPER_ARM :
            valName = VAL_MOTION_CURRENTARM;
            value.val.f32 = UPPER_ARM;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
        break;
    }

    valName = VAR_MOTION_CURRENTDUAL;

    if(curSetting.isDualarm == SINGLE_ARM){
        value.val.f32 = 0.0f;
    }
    else{
        value.val.f32 = 1.0f;
    }
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    //2024_08_09_shha
    valName = VAR_SET_WAFER_HANDLING_NUM;
    value.val.f32 = curSetting.WaferCount;
    value.type = CNVAR_FLOAT;
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
#endif

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender()))
    {
        if(btn == ui->btn_wait_pos){
            Pgname = DEF_MACRO_WAITPOS;
        }
        else if(btn == ui->btn_extend)
        {
            Pgname = DEF_MACRO_EXTEND;
        }
        else if(btn == ui->btn_teach)//240610 mskim teach switch add
        {
            Pgname = DEF_MACRO_TEACH;
            //qDebug()<<Q_FUNC_INFO<<Pgname;
        }
        else if(btn == ui->btn_up)
        {
            Pgname = DEF_MACRO_UP;
        }
        else if(btn == ui->btn_down)
        {
            Pgname = DEF_MACRO_DOWN;
        }
        else if(btn == ui->btn_retract)
        {
            Pgname = DEF_MACRO_RETRACT;
        }

        nrobo->executeProgram(0, Pgname, 1);
    }
}

bool job_test_motion::ckIsMoveable(){
    dlg_messagebox msg;

    //2024_10_31_shha
    if(!system->isHome()){
        msg.msgInfo(MSG_FORBID, "error","Move to Home\nbefore run..");
        msg.exec();
        return false;
    }

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID,"critical","Unauthorized..");
        msg.exec();

        return false;
    }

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

//================================================================

void job_test_motion::on_pushButton_run_clicked(){

    QString Pgname;
    dlg_messagebox msg;

    QString valName;
    cn_variant value;
    int stnNo, ret;

    switch(system->getMacroSt())
    {

        case MACRO_READY:
            if(!ckIsMoveable())
            {
                return;
            }

            if(!system->isSafePose())
            {
                msg.msgInfo(MSG_FORBID, "error", "Move to safe position\nbefore run..");
                msg.exec();
                return;
            }

            variableApply();            

            //2024_11_18_Shha
            stnNo = ui->lcdNumber_station->intValue();
            ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value);
            if( (ret!=0) || (value.val.f32!=1.0f) )
            {
                msg.msgInfo(MSG_FORBID, "error", "Station not set");
                msg.exec();
                //return;
            }
            //end 2024_11_18_shha

            switch(curSetting.masterarm){
                case LOWER_ARM :
                    valName = VAL_MOTION_CURRENTARM;
                    value.val.f32 = LOWER_ARM;
                    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
                    break;
                case UPPER_ARM :
                    valName = VAL_MOTION_CURRENTARM;
                    value.val.f32 = UPPER_ARM;
                    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
                    break;
            }

            switch(curSetting.motion){
                case PICK_MOTION:
                    Pgname = DEF_MACRO_PICK;
                    valName = VAR_MOTION_CURRENTCMD;
                    value.val.f32 = PICK_MOTION;
                    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
                    break;

                case PLACE_MOTION:
                    Pgname = DEF_MACRO_PLACE;
                    valName = VAR_MOTION_CURRENTCMD;
                    value.val.f32 = PLACE_MOTION;
                    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
                    break;

                default: ;
            }

            valName = VAR_MOTION_CURRENTDUAL;

            if(curSetting.isDualarm == SINGLE_ARM){
                value.val.f32 = 0.0f;
            }
            else{
                value.val.f32 = 1.0f;
            }

            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
            //2024_08_09_shha
            valName = VAR_SET_WAFER_HANDLING_NUM;
            value.val.f32 = curSetting.WaferCount;
            value.type = CNVAR_FLOAT;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
#endif
            nrobo->executeProgram(0, Pgname,1);
            break;

        case MACRO_RUNNING:
            nrobo->holdProgram(0);
            break;

        case MACRO_PAUSE:
            nrobo->continueProgram(0);
            break;

        default:
            msg.msgInfo(MSG_FORBID, "critical", "Check connection or login");
            msg.exec();
    }//switch(system->getMacroSt())
}


//===================================================================

void job_test_motion::on_pushButton_stop_clicked(){
    coreProgStop(0);
}

//===================================================================

void job_test_motion::variableApply(){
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

void job_test_motion::updateMotionSetting(MOTION_SET set){

    switch (set.motion) {
        case PICK_MOTION:
            ui->label_motion->setText("PICK");
            curSetting.motion = PICK_MOTION;
            break;
        case PLACE_MOTION:
            ui->label_motion->setText("PLACE");
            curSetting.motion = PLACE_MOTION;
            break;
        default:
            break;
    }

    switch(set.masterarm){
        case UPPER_ARM :
            ui->label_masterarm->setText("UPPER ARM");
            curSetting.masterarm = UPPER_ARM;
        break;
        case LOWER_ARM :
            ui->label_masterarm->setText("LOWER ARM");
            curSetting.masterarm = LOWER_ARM;
        break;
     }

    switch(set.isDualarm){
        case SINGLE_ARM:
            ui->label_dualarm->setText("SINGLE ARM");
            curSetting.isDualarm = SINGLE_ARM;
        break;
        case DUAL_ARM:
            ui->label_dualarm->setText("DUAL ARM");
            curSetting.isDualarm = DUAL_ARM;
        break;
     }

#if 1// CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    //2024_08_09_shha
    ui->label_WfrCnt->setText( QString::number(curSetting.WaferCount));
#endif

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


//GRIP_MAPPING BEGIN***********************************************************************

void job_test_motion::initMapWidgets()
{
    QStringList valNames;
    QList<cn_variant> values;

    updateMapStatus();

    addClickable(&ui->lineEdit_safeDistance);
    addClickable(&ui->lineEdit_waferThresholdMIN);
    addClickable(&ui->lineEdit_waferThresholdMAX);
    addClickable(&ui->lineEdit_UpMargin);
    addClickable(&ui->lineEdit_DonwMargin);

    connect(ui->lineEdit_safeDistance, SIGNAL(clicked()),
                this, SLOT(onEditMapParam()));
    connect(ui->lineEdit_waferThresholdMIN, SIGNAL(clicked()),
                this, SLOT(onEditMapParam()));
    connect(ui->lineEdit_waferThresholdMAX, SIGNAL(clicked()),
                this, SLOT(onEditMapParam()));
    connect(ui->lineEdit_UpMargin, SIGNAL(clicked()),
                this, SLOT(onEditMapParam()));
    connect(ui->lineEdit_DonwMargin, SIGNAL(clicked()),
                this, SLOT(onEditMapParam()));
    connect(ui->pushButton_save, SIGNAL(clicked()),
                this, SLOT(onSaveRefresh()));

    connect(ui->pushButton_map, SIGNAL(clicked()),
            this, SLOT(on_mapBtn()));
    connect(ui->pushButton_map_teach, SIGNAL(clicked()),
            this, SLOT(on_mapBtn()));

    valNames.append(VAR_MAP_DISTANCE_OFFSET);
    valNames.append(VAR_MAP_WAFER_MIN_THRESHOLD);
    valNames.append(VAR_MAP_WAFER_MAX_THRESHOLD);
    valNames.append(VAR_MAP_Z_UP_MARGIN);
    valNames.append(VAR_MAP_Z_DOWN_MARGIN);

    nrobo->getVariables(valNames,values);
    ui->lineEdit_safeDistance->setText(QString::number(values[0].val.f32));
    ui->lineEdit_waferThresholdMIN->setText(QString::number(values[1].val.f32));
    ui->lineEdit_waferThresholdMAX->setText(QString::number(values[2].val.f32));
    ui->lineEdit_UpMargin->setText(QString::number(values[3].val.f32));
    ui->lineEdit_DonwMargin->setText(QString::number(values[4].val.f32));


    ui->checkBox_safe_check->setChecked(TRUE);
}


void job_test_motion::onEditMapParam(){

    dlg_messagebox msg;
    QStringList valNames;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;

    float fParam;
    float fCkParamMax;
    float fCkParamMin;

    if(QWidget* widget = qobject_cast<QWidget*>(sender())){
        dlg_number numEdit;

        numEdit.autoPosition(widget);

        if(numEdit.exec() == QDialog::Accepted){
            if(widget == ui->lineEdit_safeDistance){

                fParam = numEdit.getFValue();

                if( (fParam < 0) || (fParam > 10) ){
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Param Range\n0 < Param < 10");
                    msg.exec();
                    return;
                }

                dlg_messagebox msg;
                msg.msgInfo(MSG_QUESTION, "SAVE", "Are you sure\nyou want to save Data?");

                if(msg.exec() == dlg_messagebox::Rejected){
                    return;
                }

                valNames.clear();
                values.clear();


                valNames.append(VAR_MAP_DISTANCE_OFFSET);
                value.type = CNVAR_FLOAT;
                value.val.f32 = fParam;
                values.append(value);
                nrobo->setVariables(valNames, values);
                nrobo->saveVariable();

                msg.msgInfo(MSG_INFORM, "SAVED", "Parameter is saved.");
                msg.exec();
                return;

            }
            else if( (widget == ui->lineEdit_waferThresholdMIN) || (widget == ui->lineEdit_waferThresholdMAX) ){

                fParam = numEdit.getFValue();

                if( (fParam < 0) || (fParam > 3) ){
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Param Range\n0 < Param < 3");
                    msg.exec();
                    return;
                }

                if(widget == ui->lineEdit_waferThresholdMIN)
                {
                    fCkParamMax = ui->lineEdit_waferThresholdMAX->text().toFloat();
                    fCkParamMin = fParam;
                }
                else if(widget == ui->lineEdit_waferThresholdMAX)
                {
                    fCkParamMax = fParam;
                    fCkParamMin = ui->lineEdit_waferThresholdMIN->text().toFloat();
                }


                if( fCkParamMax <= fCkParamMin ){
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please Check MAX/MIN.");
                    msg.exec();
                    return;
                }


                if(widget == ui->lineEdit_waferThresholdMIN)
                {

                    dlg_messagebox msg;
                    msg.msgInfo(MSG_QUESTION, "SAVE", "Are you sure\nyou want to save Data?");

                    if(msg.exec() == dlg_messagebox::Rejected){
                        return;
                    }

                    valNames.clear();
                    values.clear();


                    valNames.append(VAR_MAP_WAFER_MIN_THRESHOLD);
                    value.type = CNVAR_FLOAT;
                    value.val.f32 = fParam;
                    values.append(value);
                    nrobo->setVariables(valNames, values);
                    nrobo->saveVariable();


                    msg.msgInfo(MSG_INFORM, "SAVED", "Parameter is saved.");
                    msg.exec();
                    return;
                }
                else if(widget == ui->lineEdit_waferThresholdMAX)
                {

                    dlg_messagebox msg;
                    msg.msgInfo(MSG_QUESTION, "SAVE", "Are you sure\nyou want to save Data?");

                    if(msg.exec() == dlg_messagebox::Rejected){
                        return;
                    }

                    valNames.clear();
                    values.clear();


                    valNames.append(VAR_MAP_WAFER_MAX_THRESHOLD);
                    value.type = CNVAR_FLOAT;
                    value.val.f32 = fParam;
                    values.append(value);
                    nrobo->setVariables(valNames, values);
                    nrobo->saveVariable();


                    msg.msgInfo(MSG_INFORM, "SAVED", "Parameter is saved.");
                    msg.exec();
                    return;
                }


            }

            else if( (widget == ui->lineEdit_UpMargin) || (widget == ui->lineEdit_DonwMargin) ){

                fParam = numEdit.getFValue();

                if( (fParam < 0) || (fParam > 5) ){
                    dlg_messagebox msg;
                    msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Param Range\n0 < Param < 5");
                    msg.exec();
                    return;
                }

                if(widget == ui->lineEdit_UpMargin)
                {

                    dlg_messagebox msg;
                    msg.msgInfo(MSG_QUESTION, "SAVE", "Are you sure\nyou want to save Data?");

                    if(msg.exec() == dlg_messagebox::Rejected){
                        return;
                    }

                    valNames.clear();
                    values.clear();


                    valNames.append(VAR_MAP_Z_UP_MARGIN);
                    value.type = CNVAR_FLOAT;
                    value.val.f32 = fParam;
                    values.append(value);
                    nrobo->setVariables(valNames, values);
                    nrobo->saveVariable();

                    msg.msgInfo(MSG_INFORM, "SAVED", "Parameter is saved.");
                    msg.exec();
                    return;
                }
                else if(widget == ui->lineEdit_DonwMargin)
                {

                    dlg_messagebox msg;
                    msg.msgInfo(MSG_QUESTION, "SAVE", "Are you sure\nyou want to save Data?");

                    if(msg.exec() == dlg_messagebox::Rejected){
                        return;
                    }

                    valNames.clear();
                    values.clear();


                    valNames.append(VAR_MAP_Z_DOWN_MARGIN);
                    value.type = CNVAR_FLOAT;
                    value.val.f32 = fParam;
                    values.append(value);
                    nrobo->setVariables(valNames, values);
                    nrobo->saveVariable();

                    msg.msgInfo(MSG_INFORM, "SAVED", "Parameter is saved.");
                    msg.exec();
                    return;
                }

            }

        }
    }
}


void job_test_motion::on_mapBtn(){

    QString Pgname;
    dlg_messagebox msg;
    QStringList valNames;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;

    unsigned int stnNo;
    unsigned int slotNo = 1;
    int mapArm;
    int mapDual;
    int mapCmd;
    float isTeach = 0;
    float isSafe = 0;

    msg.msgInfo(MSG_INFORM, "INFORMATION", "Mapping opperation will check all slots");
    msg.exec();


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

            stnNo = ui->lcdNumber_station->intValue();


            if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
                if(btn == ui->pushButton_map){
                    isTeach = 0;
                    isSafe = ui->checkBox_safe_check->isChecked() ? 1 : 0;
                    isMapRun = TRUE;
                }
                else if(btn == ui->pushButton_map_teach){
                    isTeach = 1;
                    isSafe = 1;
                    isMapTeachRun = TRUE;
                }
                else{
                    msg.msgInfo(MSG_FORBID, "error",
                                    "UI Error.. Please contact Developer.");
                    msg.exec();
                    return;
                }
            }



            valName = VAR_MAP_ARM;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                msg.msgInfo(MSG_FORBID, "error",
                                "UI Error.. Please contact Developer.");
                msg.exec();
                return;
            }
            mapArm = value.val.f32;


            valName = VAR_MAP_DUAL;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                msg.msgInfo(MSG_FORBID, "error",
                                "UI Error.. Please contact Developer.");
                msg.exec();
                return;
            }
            mapDual = value.val.f32;


            valName = VAR_MAP_CMD;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                msg.msgInfo(MSG_FORBID, "error",
                                "UI Error.. Please contact Developer.");
                msg.exec();
                return;
            }
            mapCmd = value.val.f32;

            valNames.append(VAR_STNPARAM_STNNO);
            value.type = CNVAR_FLOAT;
            value.val.f32 = stnNo;
            values.append(value);

            valNames.append(VAR_MOTION_SLOTNUM);
            value.type = CNVAR_FLOAT;
            value.val.f32 = slotNo;
            values.append(value);


            valNames.append(VAL_MOTION_CURRENTARM);
            value.type = CNVAR_FLOAT;
            value.val.f32 = mapArm;
            values.append(value);


            valNames.append(VAR_MOTION_CURRENTDUAL);
            value.type = CNVAR_FLOAT;
            value.val.f32 = mapDual;
            values.append(value);


            valNames.append(VAR_MOTION_CURRENTCMD);
            value.type = CNVAR_FLOAT;
            value.val.f32 = mapCmd;
            values.append(value);

            valNames.append(VAR_MAP_TEACH_OPTION);
            value.type = CNVAR_FLOAT;
            value.val.f32 = isTeach;
            values.append(value);

            valNames.append(VAR_MAP_SAFE_OPTION);
            value.type = CNVAR_FLOAT;
            value.val.f32 = isSafe;
            values.append(value);


            nrobo->setVariables(valNames, values);

            Pgname = DEF_MACRO_MAP;
            nrobo->executeProgram(0, Pgname,1);
            break;

        case MACRO_RUNNING:
            nrobo->holdProgram(0);
            break;

        case MACRO_PAUSE:
            nrobo->continueProgram(0);
            break;

        default:
            msg.msgInfo(MSG_FORBID, "critical", "Check connection or login");
            msg.exec();
        break;
    }

    return;
}

void job_test_motion::updateMapStatus(){

    QTableWidget* table = ui->tableWidget;
    QTableWidgetItem* item;
    QList<QList<QTableWidgetItem*> > itemLst;

    QStringList columnLabel;
    QStringList rowLabel;

    QList<QStringList> dataLst;
    QStringList slotLst;
    QStringList StatusLst;
    QStringList thickLst;

    QStringList valNames;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;
    QString strForm;

    unsigned int columnSize;
    unsigned int rowSize;
    float numFloatParam ;
    int numIntParam ;

    columnLabel.clear();
    columnLabel.append("Slot");
    columnLabel.append("Status");
    columnLabel.append("Thick");
    columnSize = columnLabel.size();

    valName = VAR_MAP_MAPED_SLOTS;
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
//        return ERR_VALUE;
        return;
    }
    rowSize = (unsigned int)(value.val.f32);

    table->clear();
    table->verticalHeader()->setVisible(false);
    table->setColumnCount(columnSize);
    table->setRowCount(rowSize);
    table->setHorizontalHeaderLabels(columnLabel);

#if (QT_VERSION < 0x050000)
        table->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setResizeMode(QHeaderView::ResizeToContents);
#else
        table->horizontalHeader()->
                    setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
#endif


    valNames.clear();
    values.clear();

    for(unsigned int i=0; i<rowSize; i++){
        valNames.append(tr(VAR_MAP_WAFER_STATUS).arg(i+1));
    }
    nrobo->getVariables(valNames, values);

    for(unsigned int i=0; i<rowSize; i++)
    {
        numFloatParam = values[i].val.f32;
        numIntParam = (unsigned int)(numFloatParam);

        if( (numIntParam >> 4) & 0x0001 ){
            // crossed wafer
            strForm = COM_WAFER_STATUS_THIN_MSG;
        }
        else if( (numIntParam >> 3) & 0x0001 ){
            // crossed wafer
            strForm = COM_WAFER_STATUS_CROSSED_MSG;
        }
        else if((numIntParam >> 2) & 0x0001 ){
            // Double wafer
            strForm = COM_WAFER_STATUS_DOUBLE_MSG;
        }
        else if((numIntParam >> 1) & 0x0001 ){
            // One wafer
            strForm = COM_WAFER_STATUS_OK_MSG;
        }
        else if((numIntParam >> 0) & 0x0001 ){
            // No wafer
            strForm = COM_WAFER_STATUS_NO_MSG;
        }
        else{
            // Unknown
            strForm = COM_WAFER_STATUS_UNKNOWN_MSG;
        }

        slotLst.append(tr("%1").arg(i+1));
        StatusLst.append(strForm);
    }
    dataLst.append(slotLst);
    dataLst.append(StatusLst);

    valNames.clear();
    values.clear();
    for(unsigned int i=0; i<rowSize; i++)
    {
        valNames.append(tr(VAR_MAP_WAFER_THICKNESS).arg(i+1));
    }
    nrobo->getVariables(valNames, values);

    for(unsigned int i=0; i<rowSize; i++)
    {
        numFloatParam = values[i].val.f32;
        strForm.sprintf("%3.2f",numFloatParam);
        thickLst.append(strForm);
    }
    dataLst.append(thickLst);


    for(unsigned int i = 0; i < rowSize; i++)
    {
        for(unsigned int j = 0; j < columnSize; j++)
        {
            QTableWidgetItem *newItem = new QTableWidgetItem(dataLst.at(j).at(i));
            table->setItem(i,j,newItem);
        }
    }

    table->show();


    valNames.clear();
    values.clear();



    valNames.append(VAR_MAP_DISTANCE_OFFSET);
    valNames.append(VAR_MAP_WAFER_MIN_THRESHOLD);
    valNames.append(VAR_MAP_WAFER_MAX_THRESHOLD);
    valNames.append(VAR_MAP_Z_UP_MARGIN);
    valNames.append(VAR_MAP_Z_DOWN_MARGIN);

    nrobo->getVariables(valNames,values);
    ui->lineEdit_safeDistance->setText(QString::number(values[0].val.f32));
    ui->lineEdit_waferThresholdMIN->setText(QString::number(values[1].val.f32));
    ui->lineEdit_waferThresholdMAX->setText(QString::number(values[2].val.f32));
    ui->lineEdit_UpMargin->setText(QString::number(values[3].val.f32));
    ui->lineEdit_DonwMargin->setText(QString::number(values[4].val.f32));

}


void job_test_motion::onSaveRefresh()
{

    dlg_messagebox msg;
    QStringList valNames;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;

    float fParam;
    bool isfloat;



    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if(btn == ui->pushButton_save){

            fParam = ui->lineEdit_waferThresholdMAX->text().toFloat(&isfloat);

            if( isfloat == FALSE ){
                dlg_messagebox msg;
                msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
                msg.exec();
                return;
            }


            valNames.append(VAR_MAP_WAFER_MAX_THRESHOLD);
            value.type = CNVAR_FLOAT;
            value.val.f32 = fParam;
            values.append(value);


            fParam = ui->lineEdit_waferThresholdMIN->text().toFloat(&isfloat);

            if( isfloat == FALSE ){
                dlg_messagebox msg;
                msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
                msg.exec();
                return;
            }


            valNames.append(VAR_MAP_WAFER_MIN_THRESHOLD);
            value.type = CNVAR_FLOAT;
            value.val.f32 = fParam;
            values.append(value);




            fParam = ui->lineEdit_UpMargin->text().toFloat(&isfloat);

            if( isfloat == FALSE ){
                dlg_messagebox msg;
                msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
                msg.exec();
                return;
            }


            valNames.append(VAR_MAP_Z_UP_MARGIN);
            value.type = CNVAR_FLOAT;
            value.val.f32 = fParam;
            values.append(value);



            fParam = ui->lineEdit_DonwMargin->text().toFloat(&isfloat);

            if( isfloat == FALSE ){
                dlg_messagebox msg;
                msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
                msg.exec();
                return;
            }


            valNames.append(VAR_MAP_Z_DOWN_MARGIN);
            value.type = CNVAR_FLOAT;
            value.val.f32 = fParam;
            values.append(value);



            fParam = ui->lineEdit_safeDistance->text().toFloat(&isfloat);

            if( isfloat == FALSE ){
                dlg_messagebox msg;
                msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
                msg.exec();
                return;
            }

            valNames.append(VAR_MAP_DISTANCE_OFFSET);
            value.type = CNVAR_FLOAT;
            value.val.f32 = fParam;
            values.append(value);

            valName = VAR_MAP_DISTANCE_REFERENCE;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                //
            }

            valNames.append(VAR_MAP_DISTANCE);
            value.val.f32 = value.val.f32 - fParam;
            values.append(value);
            nrobo->setVariables(valNames, values);
            nrobo->saveVariable();

            dlg_messagebox msg;
            msg.msgInfo(MSG_INFORM, "SAVED", "Parameter is saved.");
            msg.exec();
            return;

        }
        else{
            msg.msgInfo(MSG_FORBID, "error",
                            "UI Error.. Please contact Developer.");
            msg.exec();
            return;
        }
    }


}

//GRIP_MAPPING END***********************************************************************
