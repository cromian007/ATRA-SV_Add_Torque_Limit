#include <math.h>
#include <QDebug>
#include <QIcon>

#include "job_test_station.h"
#include "ui_job_test_station.h"
#include "mainwindow.h"
#include "dlg_awcteach_static.h"
#include "dlg_messagebox.h"
#include "dlg_number.h"
#include "dlg_stn_param_copy.h"

job_test_station* job_test_station::m_pInstance = NULL;

CURLOCA_OPTION job_test_station::option = {CNR_TC_JOINT, 0};

job_test_station* job_test_station::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_test_station();
    }

    return m_pInstance;
}

job_test_station::job_test_station(QWidget *parent) : QWidget(parent),
        ui(new Ui::job_test_station),
        system(SystemStatus::getInstance()),
        axis(SetupJogAxis::getInstance()){

    ui->setupUi(this);

    curStationNo = 0;

    initDisplays();
    initBtns();    

    connect(axis, SIGNAL(axisUpdate()), this, SLOT(initParams()));
    connect(system, SIGNAL(teachModeChanged(TEACH_MODE)),
                this, SLOT(updateTeachModeState(TEACH_MODE)));
}

job_test_station::~job_test_station(){
    delete ui;
}

void job_test_station::updateTeachModeState(const TEACH_MODE &mode){
    switch (mode) {
        case TEACH_REMOTE:
        case TEACH_DENIED:
            ui->pushButton_job_station_save->setEnabled(false);
            break;
        default:
            ui->pushButton_job_station_save->setEnabled(true);
            break;
    }
}

void job_test_station::addEdit(QLineEdit **body){
    addClickable(body);

    connect((*body), SIGNAL(clicked()), this, SLOT(onEditParam()));
}

void job_test_station::initDisplays(){
    addClickable(&ui->lcdNumber_job_station_stationNO);

    connect(ui->lcdNumber_job_station_stationNO, SIGNAL(clicked()),
                        this, SLOT(stationChange()));

    addEdit(&ui->line_numslot);
    addEdit(&ui->line_speed);
    addEdit(&ui->line_pitch);
//    addEdit(&ui->line_retract);grip offset
    addEdit(&ui->line_di);
    addEdit(&ui->line_upstr);
    addEdit(&ui->line_downstr);
    addEdit(&ui->line_upspeed);
    addEdit(&ui->line_downspeed);
    addEdit(&ui->line_do);
    addEdit(&ui->line_rtcdtc);
    addEdit(&ui->line_rtcdegree);
    addEdit(&ui->line_waitoffset);
    addEdit(&ui->lineAwc_sen_channel);
    addEdit(&ui->lineAwcLim_Min_X);
    addEdit(&ui->lineAwcLim_Min_Y);
    addEdit(&ui->lineAwcLim_Max_X);
    addEdit(&ui->lineAwcLim_Max_Y);
    addEdit(&ui->line_waitRearOffset);
    addEdit(&ui->line_waitRearOffset_2);
    addEdit(&ui->line_intermediateOffsetX);
    addEdit(&ui->line_intermediateOffsetY);

    //240529 jylee PitchSensorDelayTime
    addEdit(&ui->lineEdit_PitchSensorDelayTime);
}

void job_test_station::initBtns(){

    ui->pushButton_job_station_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->pushButton_job_station_up->setIconSize(QSize(20, 20));
    ui->pushButton_job_station_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->pushButton_job_station_down->setIconSize(QSize(20, 20));

    ui->btn_function_bar->setText("<<\nFunctn");

    ui->btn_up_get_2->setText("GET\nCURRENT LOCATION\n(UPPER)");

    #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
    ui->btn_low_get_2->hide();
    ui->btn_copy_ltou_2->hide();
    ui->btn_copy_utol_2->hide();
    #else
    ui->btn_low_get_2->setText("GET\nCURRENT LOCATION\n(LOWER)");
    ui->btn_copy_ltou_2->setText("LOWER->UPPER\nCOPY LOCATION");
    ui->btn_copy_utol_2->setText("UPPER->LOWER\nCOPY LOCATION");
    #endif

    connect(ui->pushButton_job_station_up,SIGNAL(clicked()),
                    this, SLOT(stationChange()));
    connect(ui->pushButton_job_station_down,SIGNAL(clicked()),
                    this, SLOT(stationChange()));
    connect(ui->btn_refresh,SIGNAL(clicked()),
                    this, SLOT(handdlebutton()));
    connect(ui->btn_up_get_2,SIGNAL(clicked()),
                    this, SLOT(handdlebutton()));
    #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
    #else
    connect(ui->btn_low_get_2,SIGNAL(clicked()),
                    this, SLOT(handdlebutton()));
    connect(ui->btn_copy_ltou_2,SIGNAL(clicked()),
                    this, SLOT(handdlebutton()));
    connect(ui->btn_copy_utol_2,SIGNAL(clicked()),
                    this, SLOT(handdlebutton()));
    #endif
    connect(ui->btn_param_copy,SIGNAL(clicked()),
                    this, SLOT(handdlebutton()));

    connect(ui->pbClear, SIGNAL(clicked(bool)), this, SLOT(onClearStn()));
    connect(ui->btn_RAxis,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_linear,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_negative_elbow,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_positive_elbow,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_negative_wrist,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_positive_wrist,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_hint_relative,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_hint_linear,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_function_bar, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_awc_on, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_rear_on, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_rear_on_2, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_intermediate_on, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_DiagonalMotionOnOff, SIGNAL(clicked()), this, SLOT(onToggle()));

    // 240529 jylee PitchMotionEnable
    connect(ui->btn_PitchMotionEnable, SIGNAL(clicked()), this, SLOT(onToggle()));

}

void job_test_station::initParams(){

    QList<AXIS_INFO> infoList;

    infoList = axis->getAxisList(1);
    option.coord = CNR_TC_BASE;

    for(int i=0; i<2; i++){
        foreach(STN_AXISVIEW view, axisList[i]){
            view.label->close();
            view.edit->close();
        }

        axisList[i].clear();
    }

    foreach(AXIS_INFO info, infoList){
        add(info.name, info.pos - 1);
    }

    align(5);

    int numTabs = ui->tabWidget->count();

    for(int i=0; i<numTabs; i++){
        ui->tabWidget->setTabText(i, tr("PARAM_%1").arg(i+1));
    }

    allDataRead();
    connect(this, SIGNAL(stnNoChanged()), this, SLOT(loadData()));
    setStnNo(1);


    #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
        ui->station_tab->removeTab(0);
    #endif
}

void job_test_station::add(QString name, int pos){

    STN_AXISVIEW view;
    QFrame* frm[2];

    frm[0] = ui->frame_stnloca_low_2;
    frm[1] = ui->frame_stnloca_up_2;

    for(int i=0; i<2; i++){
        view.label = new QLabel(name, frm[i]);
        view.edit = new ClickableLineEdit(frm[i]);
        view.posIndex = pos;

        view.label->setAlignment(Qt::AlignCenter);
        view.edit->setFocusPolicy(Qt::NoFocus);
        view.edit->setAlignment(Qt::AlignRight);

        connect(view.edit, SIGNAL(clicked()), this, SLOT(onAxisEdit()));

        axisList[i].append(view);
    }

}

void job_test_station::align(int gap){

    QFrame* frame = ui->frame_stnloca_low_2;
    QList<STN_AXISVIEW> sorted;

    int size = axisList[0].size();

    if(size < 1){
        return;
    }

    int x = 10;
    int y = 10;
    int blockWidth = frame->geometry().width() - 10 - x -(gap * 3);
    int axisHeight = (frame->geometry().height() - 10 - y -(gap * (size + 1))) / size;
    float rateLabel = 20.0f;

    for(int i=0; i<2; i++){
        sorted = axisList[i];
        qSort(sorted);

        for(int j=0; j<size; j++){
            int labelWidth = blockWidth * rateLabel / 100.0;
            int yPosition = y + gap + ((axisHeight + gap) * j);

            sorted[j].label->setGeometry(x + gap, yPosition,
                                    labelWidth, axisHeight);
            sorted[j].edit->setGeometry(x + labelWidth + (gap * 2), yPosition,
                                    blockWidth - labelWidth - gap, axisHeight);
        }
    }

//    QList<STN_AXISVIEW> sorted = axisList;
//    qSort(sorted);

//    int size = axisList.size();

//    if(size < 1){
//        return;
//    }

//    int x = 570;
//    int y = 40;
//    int blockWidth = width() - 10 - x -(gap * 3);
//    int axisHeight = (height() - 10 - y -(gap * (size + 1))) / size;
//    float rateLabel = 20.0f;

//    for(int i=0; i<size; i++){
//        int labelWidth = blockWidth * rateLabel / 100.0;
//        int yPosition = y + gap + ((axisHeight + gap) * i);

//        sorted[i].label->setGeometry(x + gap, yPosition,
//                                labelWidth, axisHeight);
//        sorted[i].edit->setGeometry(x + labelWidth + (gap * 2), yPosition,
//                                blockWidth - labelWidth - gap, axisHeight);
//    }
}

void job_test_station::on_pushButton_job_station_save_clicked(){

    cn_variant value;
    QString valName;
    dlg_messagebox msg;

    if(parameterSave(curStationNo)){
        msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
        msg.exec();
        return;
    }

    valName = VAR_STNPARAM_STATION_NUMBER_BG;
    value.val.f32 = curStationNo;

    if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true) != 0){
        msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
        msg.exec();
        return;
    }

    valName = VAR_STNPARAM_STATION_SAVE_FLAG;
    value.val.f32 = 1.0;

    if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true) != 0){
        msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
        msg.exec();
        return;
    }

    msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
    msg.exec();

    nrobo->saveVariable();

    RefreshData();
}


int job_test_station::parameterSave(int stnNum){

    int result = 0;
    QStringList valNames;
    QList<cn_variant> values;
    cn_variant value;
    QString valName;
    cn_variant hand_gap_value;

    float hand_gap = 0.0f;

    valName = DEF_VAL_HAND_GAP;

    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&hand_gap_value)){
        hand_gap = hand_gap_value.val.f32;
    }



    valNames.append(tr(VAR_STNPARAM_LOCA1).arg(stnNum));
    value.type = CNVAR_TRANS;

#if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))


    stnprm.trans_low.p[0] =  stnprm.trans_up.p[0];
    stnprm.trans_low.p[1] =  stnprm.trans_up.p[1];
    stnprm.trans_low.p[2] =  stnprm.trans_up.p[2] + hand_gap;
    stnprm.trans_low.eu[0] = stnprm.trans_up.eu[0];
    stnprm.trans_low.eu[1] = stnprm.trans_up.eu[1];
    stnprm.trans_low.eu[2] = stnprm.trans_up.eu[2];

#endif
    value.val.trans = stnprm.trans_low;
    values.append(value);


    valNames.append(tr(VAR_STNPARAM_LOCA2).arg(stnNum));
    value.type = CNVAR_TRANS;
    value.val.trans = stnprm.trans_up;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_JLOCA).arg(stnNum));
    value.type = CNVAR_JOINT;
    value.val.joint = stnprm.joint;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_STATIONNTYPE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.stntype;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_NUMSLOT).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.numSlot;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_SPEED).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.speed;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_PITCH).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.pitch;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_DOORIN).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.doorIn;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_UP_STR).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.upStroke;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_DOWN_STR).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.downStroke;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_UPSPEED).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.upSpeed;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_DOWNSPEED).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.downSpeed;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_DOOROUT).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.doorOut;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_RTCDTC).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.rtcdtc;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_RTCDEGREE).arg(stnNum));
    value.type = CNVAR_FLOAT;

    if(stnprm.motion == LINEAR_TYPE)
    {
        value.val.f32 = stnprm.rtcdegree;
    }
    else
    {
        value.val.f32 = 0;
    }
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MOTION).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.motion;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_ELBOW).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.elbow;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_WRIST).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.wrist;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_WAITOFFSET).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.waitoffset;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_ISREAR).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.isRear ? 1.0 : 0.0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_REAROFFSET).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.waitRearOffset;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_ISREAR_2).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.isRear_2 ? 1.0 : 0.0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_REAROFFSET_2).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.waitRearOffset_2;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_X).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.intermediateOffsetX;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_Y).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.intermediateOffsetY;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_AWCONOFF).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.isAwcEnable ? 1.0 : 0.0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_AWCSENCHANNEL).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.awcSenChannel;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.awcLimMinX;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.awcLimMinY;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.awcLimMaxX;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.awcLimMaxY;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_INTERMEDIATE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.isIntermediateEnable ? 1.0 : 0.0;
    values.append(value);

    // AWC MIN/MAX's are the all same
//    for(int i = 1; i <= DEF_MAX_NUM_STATION; i++)
//    {
//        valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(i));
//        value.type = CNVAR_FLOAT;
//        value.val.f32 = stnprm.awcLimMinX;
//        values.append(value);

//        valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(i));
//        value.type = CNVAR_FLOAT;
//        value.val.f32 = stnprm.awcLimMinY;
//        values.append(value);

//        valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(i));
//        value.type = CNVAR_FLOAT;
//        value.val.f32 = stnprm.awcLimMaxX;
//        values.append(value);

//        valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(i));
//        value.type = CNVAR_FLOAT;
//        value.val.f32 = stnprm.awcLimMaxY;
//        values.append(value);
//    }

    valNames.append(tr(VAR_STNPARAM_HINT).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.hint;
    values.append(value);

    //240216 jylee DiagonalMotion add
    valNames.append(tr(VAL_STNPARAM_DIAGONAL_MOTION_ON_OFF).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.bDiagonalMotionOnOff ? 1.0 : 0.0;
    values.append(value);

    //240502 jylee dPitchSensorDelayTime
    valNames.append(tr(VAL_STNPARAM_PITCH_SENSOR_DELAY_TIME).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.dPitchSensorDelayTime;
    values.append(value);

    // 240529 jylee PitchMotionEnable
    valNames.append(tr(VAL_STNPARAM_PITCH_MOTION_ENABLE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.bPitchMotionEnable ? 1.0 : 0.0;
    values.append(value);

    if(nrobo->setVariables(valNames, values))
    {
        result = -1;
        return result;
    }

    return result;
}

void job_test_station::stationChange(){

    QWidget* widget = qobject_cast<QWidget*>(sender());

    if(widget == ui->pushButton_job_station_up){
        setStnNo(curStationNo + 1);
    }
    if(widget == ui->pushButton_job_station_down){
        setStnNo(curStationNo - 1);
    }
    if(widget == ui->lcdNumber_job_station_stationNO){
        dlg_number dlg;
        dlg.autoPosition(widget);
        if(dlg.exec() == dlg_number::Accepted){
            setStnNo(dlg.getFValue());
        }
        else{
            return;
        }
    }
}

void job_test_station::allDataRead(){
    for(int i=1; i<=DEF_MAX_NUM_STATION; i++){
        readStnParam(i);
    }
}

void job_test_station::readStnParam(int stnNo){

    QStringList valNames;
    QList<cn_variant> values;

    valNames.append(tr(VAR_STNPARAM_LOCA1).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_LOCA2).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_JLOCA).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_SPEED).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_PITCH).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_UP_STR).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOORIN).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOOROUT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_UPSPEED).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOWNSPEED).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCSENCHANNEL).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_STATIONNTYPE).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_RTCDTC).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_RTCDEGREE).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MOTION).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_ELBOW).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_WRIST).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_WAITOFFSET).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_ISREAR).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_ISREAR_2).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_REAROFFSET).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_REAROFFSET_2).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_X).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_Y).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_HINT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_INTERMEDIATE).arg(stnNo));

    //240216 jylee DiagonalMotion add
    valNames.append(tr(VAL_STNPARAM_DIAGONAL_MOTION_ON_OFF).arg(stnNo));

    //240502 jylee dPitchSensorDelayTime
    valNames.append(tr(VAL_STNPARAM_PITCH_SENSOR_DELAY_TIME).arg(stnNo));

    // 240529 jylee PitchMotionEnable
    valNames.append(tr(VAL_STNPARAM_PITCH_MOTION_ENABLE).arg(stnNo));

    if(nrobo->getVariables(valNames, values) != 0)
    {
        return;
    }

    if(--stnNo < 0){
        stnNo = 0;
    }

    if(valNames.size() == values.size())
    {

        oldParam[stnNo].trans_low = values[STN_NUM_LOCA_LOW].val.trans;
        oldParam[stnNo].trans_up = values[STN_NUM_LOCA_UP].val.trans;
        oldParam[stnNo].joint = values[STN_NUM_JLOCA].val.joint;

        if(isnan(values[STN_NUM_SLOT].val.f32)){
            oldParam[stnNo].numSlot = -1;
        }
        else{
            oldParam[stnNo].numSlot = (int)values[STN_NUM_SLOT].val.f32;
        }

        if(isnan(values[STN_NUM_SPEED].val.f32)){
            oldParam[stnNo].speed = -1;
        }
        else{
            oldParam[stnNo].speed = (int)values[STN_NUM_SPEED].val.f32;
        }

        oldParam[stnNo].pitch = values[STN_NUM_PITCH].val.f32;
        oldParam[stnNo].upStroke = values[STN_NUM_UPSTR].val.f32;
        oldParam[stnNo].downStroke = values[STN_NUM_DOWNSTR].val.f32;

        if(isnan(values[STN_NUM_DOORIN].val.f32)){
            oldParam[stnNo].doorIn = -1;
        }
        else{
            oldParam[stnNo].doorIn = (int)values[STN_NUM_DOORIN].val.f32;
        }

        if(isnan(values[STN_NUM_DOOROUT].val.f32)){
            oldParam[stnNo].doorOut = -1;
        }
        else{
            oldParam[stnNo].doorOut = (int)values[STN_NUM_DOOROUT].val.f32;
        }

        oldParam[stnNo].upSpeed = values[STN_NUM_UPSPD].val.f32;
        oldParam[stnNo].downSpeed = values[STN_NUM_DOWNSPD].val.f32;


        if(values[STN_NUM_AWCONOFF].val.f32 == 1.0){
            oldParam[stnNo].isAwcEnable = true;
        }
        else{
            oldParam[stnNo].isAwcEnable = false;
        }


        oldParam[stnNo].awcSenChannel = values[STN_NUM_AWCCHANNEL].val.f32;
        oldParam[stnNo].awcLimMinX = values[STN_NUM_AWCLIMMINX].val.f32;
        oldParam[stnNo].awcLimMinY = values[STN_NUM_AWCLIMMINY].val.f32;
        oldParam[stnNo].awcLimMaxX = values[STN_NUM_AWCLIMMAXX].val.f32;
        oldParam[stnNo].awcLimMaxY = values[STN_NUM_AWCLIMMAXY].val.f32;


        if(isnan(values[STN_NUM_STNTYPE].val.f32))
        {
            oldParam[stnNo].stntype = -1;
        }
        else
        {
            oldParam[stnNo].stntype = (int)values[STN_NUM_STNTYPE].val.f32;
        }

        if(isnan(values[STN_NUM_RTCDTC].val.f32))
        {
            oldParam[stnNo].rtcdtc = -1;
        }
        else
        {
            oldParam[stnNo].rtcdtc = values[STN_NUM_RTCDTC].val.f32;
        }

        if(isnan(values[STN_NUM_RTCDEGREE].val.f32))
        {
            oldParam[stnNo].rtcdegree = -1;
        }
        else
        {
            oldParam[stnNo].rtcdegree = values[STN_NUM_RTCDEGREE].val.f32;
        }

        if(isnan(values[STN_NUM_MOTION].val.f32))
        {
            oldParam[stnNo].motion = -1;
        }
        else
        {
            oldParam[stnNo].motion = (int)values[STN_NUM_MOTION].val.f32;
        }

        if(isnan(values[STN_NUM_ELBOW].val.f32))
        {
            oldParam[stnNo].elbow = -1;
        }
        else
        {
            oldParam[stnNo].elbow = (int)values[STN_NUM_ELBOW].val.f32;
        }

        if(isnan(values[STN_NUM_WRIST].val.f32))
        {
            oldParam[stnNo].wrist = -1;
        }
        else
        {
            oldParam[stnNo].wrist = (int)values[STN_NUM_WRIST].val.f32;
        }

        if(isnan(values[STN_NUM_WAITOFFSET].val.f32))
        {
            oldParam[stnNo].waitoffset = -1;
        }
        else
        {
            oldParam[stnNo].waitoffset = values[STN_NUM_WAITOFFSET].val.f32;
        }

        if(values[STN_NUM_ISREAR].val.f32 == 1.0)
        {
            oldParam[stnNo].isRear = true;
        }
        else
        {
            oldParam[stnNo].isRear = false;
        }

        if(values[STN_NUM_ISREAR_2].val.f32 == 1.0)
        {
            oldParam[stnNo].isRear_2 = true;
        }
        else
        {
            oldParam[stnNo].isRear_2 = false;
        }

        if(isnan(values[STN_NUM_WAITREAR_OFFSET].val.f32))
        {
            oldParam[stnNo].waitRearOffset = -1;
        }
        else
        {
            oldParam[stnNo].waitRearOffset = values[STN_NUM_WAITREAR_OFFSET].val.f32;
        }

        if(isnan(values[STN_NUM_WAITREAR_OFFSET_2].val.f32))
        {
            oldParam[stnNo].waitRearOffset_2 = -1;
        }
        else
        {
            oldParam[stnNo].waitRearOffset_2 = values[STN_NUM_WAITREAR_OFFSET_2].val.f32;
        }

        if(isnan(values[STN_NUM_INTERMEDIATE_OFFSET_X].val.f32))
        {
            oldParam[stnNo].intermediateOffsetX = -1;
        }
        else
        {
            oldParam[stnNo].intermediateOffsetX = values[STN_NUM_INTERMEDIATE_OFFSET_X].val.f32;
        }

        if(isnan(values[STN_NUM_INTERMEDIATE_OFFSET_Y].val.f32))
        {
            oldParam[stnNo].intermediateOffsetY = -1;
        }
        else
        {
            oldParam[stnNo].intermediateOffsetY = values[STN_NUM_INTERMEDIATE_OFFSET_Y].val.f32;
        }

        if(isnan(values[STN_NUM_HINT].val.f32))
        {
            oldParam[stnNo].hint = -1;
        }
        else
        {
            oldParam[stnNo].hint = values[STN_NUM_HINT].val.f32;
        }

        if(values[STN_NUM_INTERMEDIDATEONOFF].val.f32 == 1.0)
        {
            oldParam[stnNo].isIntermediateEnable = true;
        }
        else
        {
            oldParam[stnNo].isIntermediateEnable = false;
        }

        //240216 jylee DiagonalMotion add
        if(values[STN_NUM_DIAGONAL_MOTION_ON_OFF].val.f32 == 1.0)
        {
            oldParam[stnNo].bDiagonalMotionOnOff = true;
        }
        else
        {
            oldParam[stnNo].bDiagonalMotionOnOff = false;
        }

        //240502 jylee dPitchSensorDelayTime
        if(isnan(values[STN_NUM_PITCH_SENSOR_DELAY_TIME].val.f32))
        {
            oldParam[stnNo].dPitchSensorDelayTime = -1;
        }
        else
        {
            oldParam[stnNo].dPitchSensorDelayTime = values[STN_NUM_PITCH_SENSOR_DELAY_TIME].val.f32;
        }

        // 240529 jylee PitchMotionEnable
        if(values[STN_NUM_PITCH_MOTION_ENABLE].val.f32 == 1.0)
        {
            oldParam[stnNo].bPitchMotionEnable = true;
        }
        else
        {
            oldParam[stnNo].bPitchMotionEnable = false;
        }

    }

    loadedParam = oldParam[stnNo];
}

void job_test_station::getLoadedParam(){
    stnprm = loadedParam;
}

void job_test_station::handdlebutton(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_low_get_2){

        float* trans = nrobo->getCurTrans();

        stnprm.trans_low.p[0] = trans[0];
        stnprm.trans_low.p[1] = trans[1];
        stnprm.trans_low.p[2] = trans[2];
        stnprm.trans_low.eu[0] = trans[3];
        stnprm.trans_low.eu[1] = trans[4];
        stnprm.trans_low.eu[2] = trans[5];

        for(int i=0;i<4;i++){
            axisList[0][i].edit->setText(paramToString(trans[i]));
        }
    }
    else if(btn == ui->btn_up_get_2){

        float* trans = nrobo->getCurTrans();

        QString valName;
        cn_variant value;
        float hand_gap = 0.0f;

        valName = DEF_VAL_HAND_GAP;

        if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)){
            hand_gap = value.val.f32;
        }

        stnprm.trans_up.p[0] = trans[0];
        stnprm.trans_up.p[1] = trans[1];
        stnprm.trans_up.p[2] = trans[2];
        stnprm.trans_up.eu[0] = trans[3];
        stnprm.trans_up.eu[1] = trans[4];
        stnprm.trans_up.eu[2] = trans[5];

        for(int i=0;i<4;i++){
            axisList[1][i].edit->setText(paramToString(trans[i]));
        }

        #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))

            stnprm.trans_low.p[0] = trans[0];
            stnprm.trans_low.p[1] = trans[1];
            stnprm.trans_low.p[2] = trans[2] + hand_gap;
            stnprm.trans_low.eu[0] = trans[3];
            stnprm.trans_low.eu[1] = trans[4];
            stnprm.trans_low.eu[2] = trans[5];

            for(int i=0;i<4;i++){
                axisList[0][i].edit->setText(paramToString(trans[i]));
            }
        #endif
    }
    else if(btn == ui->btn_copy_ltou_2){

        dlg_messagebox msg;
        QString valName;
        cn_variant value;
        float hand_gap = 0.0f;

        valName = DEF_VAL_HAND_GAP;

        if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)){
            hand_gap = value.val.f32;
        }

        valName = (tr(VAR_STNPARAM_LOCA1).arg(curStationNo));

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,valName,&value)){
            msg.msgInfo(MSG_FORBID, "critical",
                            "Lower hand teaching data is not exist!!");
            msg.exec();
            return;
        }
        else{
            stnprm.trans_up.p[0] = value.val.trans.p[0];
            stnprm.trans_up.p[1] = value.val.trans.p[1];
            stnprm.trans_up.p[2] = value.val.trans.p[2] - hand_gap;
            stnprm.trans_up.eu[0] = value.val.trans.eu[0];
            stnprm.trans_up.eu[1] = value.val.trans.eu[1];
            stnprm.trans_up.eu[2] = value.val.trans.eu[2];

            updateView();
        }
    }
    else if(btn == ui->btn_copy_utol_2){

        dlg_messagebox msg;
        QString valName;
        cn_variant value;
        float hand_gap = 0.0f;

        valName = DEF_VAL_HAND_GAP;

        if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)){
            hand_gap = value.val.f32;
        }

        valName = (tr(VAR_STNPARAM_LOCA2).arg(curStationNo));

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,valName,&value)){
            msg.msgInfo(MSG_FORBID, "critical",
                            "Upper hand teaching data is not exist!!");
            msg.exec();
            return;
        }
        else{
            stnprm.trans_low.p[0] = value.val.trans.p[0];
            stnprm.trans_low.p[1] = value.val.trans.p[1];
            stnprm.trans_low.p[2] = value.val.trans.p[2] + hand_gap;
            stnprm.trans_low.eu[0] = value.val.trans.eu[0];
            stnprm.trans_low.eu[1] = value.val.trans.eu[1];
            stnprm.trans_low.eu[2] = value.val.trans.eu[2];

            updateView();
        }
    }
    else if(btn == ui->btn_refresh){
        RefreshData();
    }
    else if(btn == ui->btn_param_copy){

        QPushButton* edit = qobject_cast<QPushButton*>(sender());
        dlg_stn_param_copy copyDlg(this);

        copyDlg.setModal(true);
        copyDlg.autoPosition(edit);

        copyDlg.exec();
    }
}

void job_test_station::onToggle(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_awc_on)
    {
        stnprm.isAwcEnable = !stnprm.isAwcEnable;
        setAwcEnable(stnprm.isAwcEnable);
    }

    if(btn == ui->btn_rear_on)
    {
        stnprm.isRear = !stnprm.isRear;
        setRearEnable(stnprm.isRear);
    }

    if(btn == ui->btn_rear_on_2)
    {
        stnprm.isRear_2 = !stnprm.isRear_2;
        setRearEnable_2(stnprm.isRear_2);
    }

    if(btn == ui->btn_intermediate_on)
    {
        stnprm.isIntermediateEnable = !stnprm.isIntermediateEnable;
        setIntermediateEnable(stnprm.isIntermediateEnable);
    }

    if(btn == ui->btn_RAxis)
    {
        ui->btn_RAxis->setChecked(true);
        ui->btn_linear->setChecked(false);
        stnprm.motion = RAXIS_TYPE;
    }

    if(btn == ui->btn_linear)
    {
        ui->btn_RAxis->setChecked(false);
        ui->btn_linear->setChecked(true);
        stnprm.motion = LINEAR_TYPE;
    }        

    if(btn == ui->btn_negative_elbow)
    {
        ui->btn_negative_elbow->setChecked(true);
        ui->btn_positive_elbow->setChecked(false);
        stnprm.elbow = NEGATIVE_ELBOW_TYPE;
    }

    if(btn == ui->btn_positive_elbow)
    {
        ui->btn_negative_elbow->setChecked(false);
        ui->btn_positive_elbow->setChecked(true);
        stnprm.elbow = POSITIVE_ELBOW_TYPE;
    }


    if(btn == ui->btn_negative_wrist)
    {
        ui->btn_negative_wrist->setChecked(true);
        ui->btn_positive_wrist->setChecked(false);
        stnprm.wrist = NEGATIVE_WRIST_TYPE;
    }

    if(btn == ui->btn_positive_wrist)
    {
        ui->btn_negative_wrist->setChecked(false);
        ui->btn_positive_wrist->setChecked(true);
        stnprm.wrist = POSITIVE_WRIST_TYPE;
    }


    if(btn == ui->btn_hint_relative)
    {
        ui->btn_hint_relative->setChecked(true);
        ui->btn_hint_linear->setChecked(false);
        stnprm.hint = HINT_RELATIVE_TYPE;
    }

    if(btn == ui->btn_hint_linear)
    {
        #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
        ui->btn_hint_relative->setChecked(true);
        ui->btn_hint_linear->setChecked(false);
        stnprm.hint = HINT_RELATIVE_TYPE;
        #else
        ui->btn_hint_relative->setChecked(false);
        ui->btn_hint_linear->setChecked(true);
        stnprm.hint = HINT_LINEAR_TYPE;
        #endif
    }

    if(btn == ui->btn_function_bar)
    {
        if(ui->btn_function_bar->isChecked())
        {
            ui->btn_function_bar->setText(">>\nFunctn");
            ui->widget_function->setGeometry(10,70,450,310);
        }
        else
        {
            ui->btn_function_bar->setText("<<\nFunctn");
            ui->widget_function->setGeometry(10,410,450,310);
        }
    }

    //240216 jylee DiagonalMotion add
    if(btn == ui->btn_DiagonalMotionOnOff)
    {
        stnprm.bDiagonalMotionOnOff = !stnprm.bDiagonalMotionOnOff;
        setDiagonalMotionEnable(stnprm.bDiagonalMotionOnOff);
    }

    // 240529 jylee PitchMotionEnable
    if(btn == ui->btn_PitchMotionEnable)
    {
        stnprm.bPitchMotionEnable = !stnprm.bPitchMotionEnable;
        setPitchMotionEnable(stnprm.bPitchMotionEnable);
    }

}

void job_test_station::RefreshData()
{
    readStnParam(curStationNo);
    loadData();
}

void job_test_station::setStnNo(int stnNo){

    dlg_messagebox msg;

    if(stnNo > DEF_MAX_NUM_STATION){
        stnNo = DEF_MAX_NUM_STATION;
    }
    if(stnNo < 1){
        stnNo = 1;
    }
    if(isChanged() && (curStationNo != 0)){
        msg.msgInfo(MSG_QUESTION, "unsaved",
                        "Settings are changed..\nDo you want to continue?");
        if(msg.exec() != dlg_messagebox::Accepted){
            return;
        }
    }

    curStationNo = stnNo;
    ui->lcdNumber_job_station_stationNO->display(curStationNo);

    emit stnNoChanged();

    RefreshData();
}

QString job_test_station::paramToString(int num){
    QString retVal = "-";

    if(num >= 0){
        retVal = QString::number(num);
    }
    return retVal;
}

QString job_test_station::paramToString(float num){
    QString retVal = "-";

    if(!isnan(num)){
        retVal.sprintf("%.3f", num);
    }
    return retVal;
}


void job_test_station::setAwcEnable(bool isEnable){

    ui->btn_awc_on->setChecked(isEnable);

    if(isEnable){
        ui->btn_awc_on->setText(tr("ON"));
    }
    else{
        ui->btn_awc_on->setText(tr("OFF"));
    }
}

void job_test_station::setRearEnable(bool isEnable){

    ui->btn_rear_on->setChecked(isEnable);

    if(isEnable){
        ui->btn_rear_on->setText(tr("ON"));
    }
    else{
        ui->btn_rear_on->setText(tr("OFF"));
    }
}


void job_test_station::setRearEnable_2(bool isEnable){

    ui->btn_rear_on_2->setChecked(isEnable);

    if(isEnable){
        ui->btn_rear_on_2->setText(tr("ON"));
    }
    else{
        ui->btn_rear_on_2->setText(tr("OFF"));
    }
}

void job_test_station::setIntermediateEnable(bool isEnable){

    ui->btn_intermediate_on->setChecked(isEnable);

    if(isEnable){
        ui->btn_intermediate_on->setText(tr("ON"));
    }
    else{
        ui->btn_intermediate_on->setText(tr("OFF"));
    }
}


//240216 jylee DiagonalMotion add
void job_test_station::setDiagonalMotionEnable(bool isEnable){

    ui->btn_DiagonalMotionOnOff->setChecked(isEnable);

    if(isEnable)
    {
        ui->btn_DiagonalMotionOnOff->setText(tr("ON"));
    }
    else
    {
        ui->btn_DiagonalMotionOnOff->setText(tr("OFF"));
    }
}



// 240529 jylee PitchMotionEnable
void job_test_station::setPitchMotionEnable(bool isEnable)
{

    ui->btn_PitchMotionEnable->setChecked(isEnable);

    if(isEnable)
    {
        ui->btn_PitchMotionEnable->setText(tr("ON"));
    }
    else
    {
        ui->btn_PitchMotionEnable->setText(tr("OFF"));
    }
}


void job_test_station::updateElbowType(int elbowtype){

    switch(elbowtype){
        case NEGATIVE_ELBOW_TYPE :
            ui->btn_negative_elbow->setChecked(true);
            ui->btn_positive_elbow->setChecked(false);
            break;
        case POSITIVE_ELBOW_TYPE :
            ui->btn_positive_elbow->setChecked(true);
            ui->btn_negative_elbow->setChecked(false);
            break;
        default :
            ui->btn_negative_elbow->setChecked(false);
            ui->btn_positive_elbow->setChecked(false);
            break;
    }
}



void job_test_station::updateWristType(int wristtype){

    switch(wristtype){
        case NEGATIVE_WRIST_TYPE :
            ui->btn_negative_wrist->setChecked(true);
            ui->btn_positive_wrist->setChecked(false);
            break;
        case POSITIVE_WRIST_TYPE :
            ui->btn_positive_wrist->setChecked(true);
            ui->btn_negative_wrist->setChecked(false);
            break;
        default :
            ui->btn_negative_wrist->setChecked(false);
            ui->btn_positive_wrist->setChecked(false);
            break;
    }
}

void job_test_station::updateMotionType(int motiontype){

    switch(motiontype){
        case RAXIS_TYPE :
            ui->btn_RAxis->setChecked(true);
            ui->btn_linear->setChecked(false);
            break;
        case LINEAR_TYPE :
            ui->btn_linear->setChecked(true);
            ui->btn_RAxis->setChecked(false);
            break;
        default :
            ui->btn_RAxis->setChecked(false);
            ui->btn_linear->setChecked(false);
            break;
    }
}

void job_test_station::updateHintType(int hinttype){

    switch(hinttype){
        case HINT_RELATIVE_TYPE :
            ui->btn_hint_relative->setChecked(true);
            ui->btn_hint_linear->setChecked(false);
            break;
        case HINT_LINEAR_TYPE :
            ui->btn_hint_linear->setChecked(true);
            ui->btn_hint_relative->setChecked(false);
            break;
        default :
            ui->btn_hint_linear->setChecked(false);
            ui->btn_hint_relative->setChecked(false);
            break;
    }
}

void job_test_station::updateView(){

    int size = axisList[0].size();

    for(int i=0; i<size; i++){
        if(i < 3){
            axisList[0][i].edit->setText(paramToString(stnprm.trans_low.p[i]));
            axisList[1][i].edit->setText(paramToString(stnprm.trans_up.p[i]));
        }
        else if(i < 6){
            axisList[0][i].edit->setText(paramToString(stnprm.trans_low.eu[i - 3]));
            axisList[1][i].edit->setText(paramToString(stnprm.trans_up.eu[i - 3]));
        }
    }

    ui->line_numslot->setText(paramToString(stnprm.numSlot));
    ui->line_speed->setText(paramToString(stnprm.speed));
    ui->line_pitch->setText(paramToString(stnprm.pitch));
    ui->line_di->setText(paramToString(stnprm.doorIn));
    ui->line_upstr->setText(paramToString(stnprm.upStroke));
    ui->line_downstr->setText(paramToString(stnprm.downStroke));
    ui->line_upspeed->setText(paramToString(stnprm.upSpeed));
    ui->line_downspeed->setText(paramToString(stnprm.downSpeed));
    ui->line_do->setText(paramToString(stnprm.doorOut));

    setAwcEnable(stnprm.isAwcEnable);
    setRearEnable(stnprm.isRear);
    setRearEnable_2(stnprm.isRear_2);
    setIntermediateEnable(stnprm.isIntermediateEnable);

    //updateStnType(stnprm.stntype);
    updateElbowType(stnprm.elbow);
    updateWristType(stnprm.wrist);
    updateMotionType(stnprm.motion);
    updateHintType(stnprm.hint);

    ui->lineAwc_sen_channel->setText(paramToString(stnprm.awcSenChannel));
    ui->lineAwcLim_Min_X->setText(paramToString(stnprm.awcLimMinX));
    ui->lineAwcLim_Min_Y->setText(paramToString(stnprm.awcLimMinY));
    ui->lineAwcLim_Max_X->setText(paramToString(stnprm.awcLimMaxX));
    ui->lineAwcLim_Max_Y->setText(paramToString(stnprm.awcLimMaxY));

    ui->line_rtcdtc->setText(paramToString(stnprm.rtcdtc));
    ui->line_rtcdegree->setText(paramToString(stnprm.rtcdegree));
    ui->line_waitoffset->setText(paramToString(stnprm.waitoffset));
    ui->line_waitRearOffset->setText(paramToString(stnprm.waitRearOffset));
    ui->line_waitRearOffset_2->setText(paramToString(stnprm.waitRearOffset_2));
    ui->line_intermediateOffsetX->setText(paramToString(stnprm.intermediateOffsetX));
    ui->line_intermediateOffsetY->setText(paramToString(stnprm.intermediateOffsetY));

    //240216 jylee DiagonalMotion add
    setDiagonalMotionEnable(stnprm.bDiagonalMotionOnOff);

    //240529 jylee PitchSensorDelayTime
    ui->lineEdit_PitchSensorDelayTime->setText(paramToString(stnprm.dPitchSensorDelayTime));


    //240216 jylee DiagonalMotion add
    setPitchMotionEnable(stnprm.bPitchMotionEnable);
}

void job_test_station::onAxisEdit(){

    ClickableLineEdit* edit = qobject_cast<ClickableLineEdit*>(sender());
    dlg_number numDlg;
    int size = axisList[0].size();

    numDlg.setModal(true);
    numDlg.autoPosition(edit);

    for(int i=0; i<size; i++){

        if(axisList[0][i].edit == edit){
            option.index = i;

            numDlg.setCurLocaFunction(getCurLocation);

            if(numDlg.execCurLoca() == dlg_number::Accepted){
                if(i < 3){
                    stnprm.trans_low.p[i] = numDlg.getFValue();
                }
                else{
                    stnprm.trans_low.eu[i - 3] = numDlg.getFValue() ;
                }

                stnprm.joint.joint[i] = numDlg.getFValue();

                updateView();
            }
        }
        else if(axisList[1][i].edit == edit){
            option.index = i;

            numDlg.setCurLocaFunction(getCurLocation);

            if(numDlg.execCurLoca() == dlg_number::Accepted){
                if(i < 3){
                    stnprm.trans_up.p[i] = numDlg.getFValue();
                }
                else{
                    stnprm.trans_up.eu[i - 3] = numDlg.getFValue() ;
                }

                stnprm.joint.joint[i] = numDlg.getFValue();

                updateView();
            }
        }
    }
}

QString job_test_station::getCurLocation(){

    QString retVal;
    float value = sqrt(-1);     // nan

    if(option.index < 0){
        option.index = 0;
    }

    switch(option.coord){
        case CNR_TC_JOINT:
            if(option.index < CN_MAX_JOINT){
                value = nrobo->getCurJoint()[option.index];
            }
            break;

        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            if(option.index < CN_MAX_TRANS){
                value = nrobo->getCurTrans()[option.index];
            }
            break;

        case CNR_TC_USER:
            if(option.index < CN_MAX_USER){
                value = nrobo->getCurUC()[option.index];
            }
            break;

        default :
            break;
    }

    if(!isnan(value)){
        retVal.sprintf("%.3f", value);
    }

    return retVal;
}

bool job_test_station::isChanged(){

    int size = axisList[0].size();
    int stnNo = curStationNo - 1;

    if(stnNo < 0){
        stnNo = 0;
    }

    for(int i=0; i<size; i++){
        if(i < 3){
            if((stnprm.trans_low.p[i] != oldParam[stnNo].trans_low.p[i])
                    && !isnan(stnprm.trans_low.p[i])){
                return true;
            }

            if((stnprm.trans_up.p[i] != oldParam[stnNo].trans_up.p[i])
                    && !isnan(stnprm.trans_up.p[i])){
                return true;
            }
        }
        else if(i < 6){
            if((stnprm.trans_low.eu[i-3] != oldParam[stnNo].trans_low.eu[i-3])
                    && !isnan(stnprm.trans_low.eu[i-3])){
                return true;
            }
            if((stnprm.trans_up.eu[i-3] != oldParam[stnNo].trans_up.eu[i-3])
                    && !isnan(stnprm.trans_up.eu[i-3])){
                return true;
            }
        }

        if((stnprm.joint.joint[i] != oldParam[stnNo].joint.joint[i])
                    && !isnan(stnprm.joint.joint[i])){
            return true;
        }
    }

    if(stnprm.numSlot != oldParam[stnNo].numSlot){
        return true;
    }

    if(stnprm.speed != oldParam[stnNo].speed){
        return true;
    }

    if((stnprm.pitch != oldParam[stnNo].pitch) && !isnan(stnprm.pitch)){
        return true;
    }

    if(stnprm.doorIn != oldParam[stnNo].doorIn){
        return true;
    }

    if((stnprm.upStroke != oldParam[stnNo].upStroke)
            && !isnan(stnprm.upStroke)){
        return true;
    }

    if((stnprm.downStroke != oldParam[stnNo].downStroke)
            && !isnan(stnprm.downStroke)){
        return true;
    }

    if((stnprm.upSpeed != oldParam[stnNo].upSpeed) && !isnan(stnprm.upSpeed)){
        return true;
    }

    if((stnprm.downSpeed != oldParam[stnNo].downSpeed)
            && !isnan(stnprm.downSpeed)){
        return true;
    }

    if(stnprm.doorOut != oldParam[stnNo].doorOut){
        return true;
    }


    if(stnprm.isAwcEnable != oldParam[stnNo].isAwcEnable){
        return true;
    }

    if((stnprm.awcSenChannel != oldParam[stnNo].awcSenChannel)
            && !isnan(stnprm.awcSenChannel)){
        return true;
    }

    if((stnprm.awcLimMinX != oldParam[stnNo].awcLimMinX) && !isnan(stnprm.awcLimMinX)){
        return true;
    }

    if((stnprm.awcLimMinY != oldParam[stnNo].awcLimMinY) && !isnan(stnprm.awcLimMinY)){
        return true;
    }

    if((stnprm.awcLimMaxX != oldParam[stnNo].awcLimMaxX) && !isnan(stnprm.awcLimMaxX)){
        return true;
    }

    if((stnprm.awcLimMaxY != oldParam[stnNo].awcLimMaxY) && !isnan(stnprm.awcLimMaxY)){
        return true;
    }

    if((stnprm.stntype != oldParam[stnNo].stntype) && !isnan(stnprm.stntype)){
        return true;
    }
    if((stnprm.rtcdtc != oldParam[stnNo].rtcdtc) && !isnan(stnprm.rtcdtc)){
        return true;
    }
    if((stnprm.rtcdegree != oldParam[stnNo].rtcdegree) && !isnan(stnprm.rtcdegree)){
        return true;
    }
    if((stnprm.motion != oldParam[stnNo].motion) && !isnan(stnprm.motion)){
        return true;
    }
    if((stnprm.elbow != oldParam[stnNo].elbow) && !isnan(stnprm.elbow)){
        return true;
    }
    if((stnprm.wrist != oldParam[stnNo].wrist) && !isnan(stnprm.wrist)){
        return true;
    }
    if((stnprm.waitoffset != oldParam[stnNo].waitoffset) && !isnan(stnprm.waitoffset)){
        return true;
    }
    if((stnprm.isRear != oldParam[stnNo].isRear) && !isnan(stnprm.isRear)){
        return true;
    }
    if((stnprm.isRear_2 != oldParam[stnNo].isRear_2) && !isnan(stnprm.isRear_2)){
        return true;
    }
    if((stnprm.waitRearOffset != oldParam[stnNo].waitRearOffset) && !isnan(stnprm.waitRearOffset)){
        return true;
    }
    if((stnprm.waitRearOffset_2 != oldParam[stnNo].waitRearOffset_2) && !isnan(stnprm.waitRearOffset_2)){
        return true;
    }
    if((stnprm.intermediateOffsetX != oldParam[stnNo].intermediateOffsetX) && !isnan(stnprm.intermediateOffsetX)){
        return true;
    }
    if((stnprm.intermediateOffsetY != oldParam[stnNo].intermediateOffsetY) && !isnan(stnprm.intermediateOffsetY)){
        return true;
    }
    if((stnprm.hint != oldParam[stnNo].hint) && !isnan(stnprm.hint)){
        return true;
    }
    if(stnprm.isIntermediateEnable != oldParam[stnNo].isIntermediateEnable)
    {
        return true;
    }

    //240216 jylee DiagonalMotion add
    if(stnprm.bDiagonalMotionOnOff != oldParam[stnNo].bDiagonalMotionOnOff){
        return true;
    }

    //240529 jylee PitchSensorDelayTime
    if((stnprm.dPitchSensorDelayTime != oldParam[stnNo].dPitchSensorDelayTime) && !isnan(stnprm.dPitchSensorDelayTime)){
        return true;
    }

    // 240529 jylee PitchMotionEnable
    if(stnprm.bPitchMotionEnable != oldParam[stnNo].bPitchMotionEnable){
        return true;
    }

    return false;
}

void job_test_station::loadData(){

    stnprm = oldParam[curStationNo-1];
    updateView();
}

void job_test_station::onEditParam(){

    QLineEdit* edit = qobject_cast<QLineEdit*>(sender());
    dlg_number numDlg(this);
    dlg_messagebox msg(this);

    numDlg.autoPosition(edit);

    if(numDlg.exec() == dlg_number::Accepted){

        float value = numDlg.getFValue();

//        if(value < 0){
//            msg.msgInfo(MSG_FORBID, "critical",
//                                "Please enter the positive value!");
//            msg.exec();
//            return;
//        }

        if(edit == ui->line_numslot){
            if(value != (int)value){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Please enter the intager");
                msg.exec();
                return;
            }

            QString valName;
            cn_variant cn_value;
            float max_slot = 0;

            valName = VAR_MAX_SLOT_NUM;

            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&cn_value);

            max_slot = cn_value.val.f32;

            if(value > (int)max_slot){
                msg.msgInfo(MSG_FORBID, "critical",
                                tr("Please enter the intager under %1").arg((int)max_slot));
                msg.exec();
                return;
            }

            stnprm.numSlot = value;
        }
        else if(edit == ui->line_speed){
            if(value != (int)value){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Please enter the intager");
                msg.exec();
                return;
            }

            if((value < 5) || (value > 100)){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Speed Range :\n5% ~ 100%");
                msg.exec();
                return;
            }

            stnprm.speed = value;
        }
        else if(edit == ui->line_pitch){
            stnprm.pitch = value;
        }        
        else if(edit == ui->line_di){
            if(value != (int)value){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Please enter the intager");
                msg.exec();
                return;
            }

            stnprm.doorIn = value;
        }
        else if(edit == ui->line_upstr){
            stnprm.upStroke = value;
        }
        else if(edit == ui->line_downstr){
            stnprm.downStroke = value;
        }
        else if(edit == ui->line_upspeed){
            stnprm.upSpeed = value;
        }
        else if(edit == ui->line_downspeed){
            stnprm.downSpeed = value;
        }
        else if(edit == ui->line_do){
            if(value != (int)value){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Please enter the intager");
                msg.exec();
                return;
            }

            stnprm.doorOut = value;
        }
        else if(edit == ui->line_rtcdtc){
            stnprm.rtcdtc = value;
        }
        else if(edit == ui->line_rtcdegree){
            stnprm.rtcdegree = value;
        }
        else if(edit == ui->line_waitoffset){
            #if (((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1)))
            stnprm.waitoffset = 0.0f;
            #else
            stnprm.waitoffset = value;
            #endif

        }
        else if(edit == ui->line_waitRearOffset){
            stnprm.waitRearOffset = value;
        }
        else if(edit == ui->line_waitRearOffset_2){
            stnprm.waitRearOffset_2 = value;
        }
        else if(edit == ui->line_intermediateOffsetX){
            stnprm.intermediateOffsetX = value;
        }
        else if(edit == ui->line_intermediateOffsetY){
            stnprm.intermediateOffsetY = value;
        }
        else if(edit == ui->lineAwc_sen_channel){

            if((value < 1) || (value > SENSOR_CHANNEL_NO)){
                msg.msgInfo(MSG_FORBID,"critical",tr("Channel Select :\n1~%1").arg(SENSOR_CHANNEL_NO));
                msg.exec();
                return;
            }
            stnprm.awcSenChannel = value;
        }
        else if(edit == ui->lineAwcLim_Min_X){
            if((value >= 0) && (value < ui->lineAwcLim_Max_X->text().toFloat()))
            {
                stnprm.awcLimMinX = value;
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Invalid value\nOR MIN Limit value is bigger than MAX Limit"));
                msg.exec();
                return;
            }
        }
        else if(edit == ui->lineAwcLim_Min_Y){
            if((value >= 0) && (value < ui->lineAwcLim_Max_Y->text().toFloat()))
            {
                stnprm.awcLimMinY = value;
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Invalid value\nOR MIN Limit value is bigger than MAX Limit"));
                msg.exec();
                return;
            }
        }
        else if(edit == ui->lineAwcLim_Max_X){
            if((value >= 0) && (value <= AWC_CORRECTION_LIMIT_MAX) && (value > ui->lineAwcLim_Min_X->text().toFloat()))
            {
                stnprm.awcLimMaxX = value;
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Invalid value (range : 0~%1)\nOR MAX Limit value is smaller than MIN Limit.").arg(AWC_CORRECTION_LIMIT_MAX));
                msg.exec();
                return;
            }
        }
        else if(edit == ui->lineAwcLim_Max_Y){
            if((value >= 0) && (value <= AWC_CORRECTION_LIMIT_MAX) && (value > ui->lineAwcLim_Min_Y->text().toFloat()))
            {
                stnprm.awcLimMaxY = value;
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Invalid value (range : 0~%1)\nOR MAX Limit value is smaller than MIN Limit.").arg(AWC_CORRECTION_LIMIT_MAX));
                msg.exec();
                return;
            }
        }

        //240529 jylee PitchSensorDelayTime
        else if(edit == ui->lineEdit_PitchSensorDelayTime)
        {
            if((value < 0) || (value > 5000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Delay Time :(0 ~ 5000)");
                msg.exec();
                return;
            }
            stnprm.dPitchSensorDelayTime = value;
        }

        updateView();
    }
}

void job_test_station::onClearStn(){

    stnprm.trans_low.p[0] = 99999.998;
    stnprm.trans_low.p[1] = 99999.998;
    stnprm.trans_low.p[2] = 99999.998;
    stnprm.trans_low.eu[0] = 0.0;
    stnprm.trans_low.eu[1] = 0.0;
    stnprm.trans_low.eu[2] = 0.0;

    stnprm.trans_up.p[0] = 99999.998;
    stnprm.trans_up.p[1] = 99999.998;
    stnprm.trans_up.p[2] = 99999.998;
    stnprm.trans_up.eu[0] = 0.0;
    stnprm.trans_up.eu[1] = 0.0;
    stnprm.trans_up.eu[2] = 0.0;

    for(int i=0; i<CN_MAX_JOINT; i++){
        stnprm.joint.joint[i] = 99999.998f;
    }

    stnprm.stntype = 1;
    stnprm.numSlot = 0;
    stnprm.speed = 0;
    stnprm.pitch = 0.0;
    stnprm.upStroke = 0.0;
    stnprm.downStroke = 0.0;
    stnprm.doorIn = 0;
    stnprm.doorOut = 0;
    stnprm.upSpeed = 0.0;
    stnprm.downSpeed = 0.0;

    stnprm.isAwcEnable = false;
    stnprm.awcLimMinX = 0.0;
    stnprm.awcLimMinY = 0.0;
    stnprm.awcLimMaxX = 0.0;
    stnprm.awcLimMaxY = 0.0;
    stnprm.awcSenChannel = 0.0f;

    stnprm.rtcdtc = 0.0;
    stnprm.rtcdegree = 0.0;
    stnprm.motion = LINEAR_TYPE;
    stnprm.elbow = 1;
    stnprm.wrist = 1;
    stnprm.hint = 1;
    stnprm.waitoffset = 0.0;
    stnprm.isRear = false;
    stnprm.isRear_2 = false;
    stnprm.waitRearOffset = 0;
    stnprm.waitRearOffset_2 = 0;
    stnprm.intermediateOffsetX = 0;
    stnprm.intermediateOffsetY = 0;
    stnprm.isIntermediateEnable = false;

    //240216 jylee DiagonalMotion add
    stnprm.bDiagonalMotionOnOff = false;

    //240529 jylee PitchSensorDelayTime
    stnprm.dPitchSensorDelayTime = 0.;

    // 240529 jylee PitchMotionEnable
    stnprm.bPitchMotionEnable = false;


    updateView();
}
