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
        axis(SetupJogAxis::getInstance())
{

    ui->setupUi(this);

    curStationNo = 0;

    initDisplays();
    initBtns();

    //2024_12_03 psy
    m_pTabWidget->SetPageBtn();

    connect(axis, SIGNAL(axisUpdate()), this, SLOT(initParams()));
    connect(system, SIGNAL(teachModeChanged(TEACH_MODE)), this, SLOT(updateTeachModeState(TEACH_MODE)));

}

job_test_station::~job_test_station()
{
    functionPage=0;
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

//2024_12_03 psy
void job_test_station::updatePageBtn(bool bShow)
{
    m_bShowPageBtn = bShow;

    if(bShow)
    {
        connect(ui->btn_page_up, SIGNAL(clicked()), m_pTabWidget, SLOT(clickedPageUp()));
        connect(ui->btn_page_down, SIGNAL(clicked()), m_pTabWidget, SLOT(clickedPageDown()));
    }

    showPageBtn(bShow);
}

//2024-12-04 psy
void job_test_station::setErrorLabel(QString strError)
{
    ui->label_error->show();
    ui->label_error->setText(strError);
}

void job_test_station::addEdit(QLineEdit **body){
    addClickable(body);

    connect((*body), SIGNAL(clicked()), this, SLOT(onEditParam()));
}

/**
 * @brief job_test_station::initDisplays
 * @details
 * @author unknown\n
 *         2025_04_14 shha
 * @note 2025_04_14 Aligner 보정 버튼 추가\n
 */
void job_test_station::initDisplays(){
    addClickable(&ui->lcdNumber_job_station_stationNO);

    connect(ui->lcdNumber_job_station_stationNO, SIGNAL(clicked()), this, SLOT(stationChange()));

#if 1
    //2024_12_03 psy
    ui->label_error->hide();
    m_bError = false;

    m_pTabWidget = new DataTabWidget_Robo(NULL, 0, false, this);
    if(m_pTabWidget->getError() != "")
    {
        m_bError = true;
        setErrorLabel(m_pTabWidget->getError());
    }

    connect(m_pTabWidget, SIGNAL(showPageBtn(bool)), this, SLOT(updatePageBtn(bool)));

#else
    //param1
    addEdit(&ui->line_numslot);
    addEdit(&ui->line_speed);
    addEdit(&ui->line_pitch);
    addEdit(&ui->line_di);

    //param2
    addEdit(&ui->line_upstr);
    addEdit(&ui->line_downstr);
    addEdit(&ui->line_upspeed);
    addEdit(&ui->line_downspeed);
    addEdit(&ui->line_do);

    //param3
    addEdit(&ui->line_edge_idt);
    addEdit(&ui->line_ElevatorOffset);
    addEdit(&ui->line_PlaceOffset);
    addEdit(&ui->line_GripDetectCheckTime);
    addEdit(&ui->line_WaferDetectCheckTime);
    addEdit(&ui->lineEdit_PitchSensorDelayTime);

    //param4
    addEdit(&ui->line_rtcdtc);
    addEdit(&ui->line_rtcdegree);
    addEdit(&ui->line_intermediateOffsetX);
    addEdit(&ui->line_intermediateOffsetY);

    //param5
    addEdit(&ui->line_waitoffset);

    //param6
    addEdit(&ui->line_waitRearOffset_1st);
    addEdit(&ui->line_waitRearOffset_2nd);

    //param7
    addEdit(&ui->lineAwc_sen_channel);
    addEdit(&ui->lineAwcLim_Min_X);
    addEdit(&ui->lineAwcLim_Min_Y);
    addEdit(&ui->lineAwcLim_Max_X);
    addEdit(&ui->lineAwcLim_Max_Y);

    //2024_06_13_shha ATRA-SV param8
    addEdit(&ui->lineEdit_MappingSpeed);
    addEdit(&ui->lineEdit_ThicknessOffset);
    addEdit(&ui->lineEdit_WaferCenterAreaOffsetUp);
    addEdit(&ui->lineEdit_WaferCenterAreaOffsetDn);

    //2024_06_13_shha ATRA-SV param9
    addEdit(&ui->lineEdit_MapDistDetect);
    addEdit(&ui->lineEdit_MapDistSafe1);
    addEdit(&ui->lineEdit_MapDistSafe2);
    addEdit(&ui->lineEdit_MapOffsetZUp);
    addEdit(&ui->lineEdit_MapOffsetZDn);
#endif

    //240502 jylee Add rTheta
    //R-Theta Calculator
    addEdit(&ui->line_low_dx_RTheta);
    addEdit(&ui->line_low_dy_RTheta);
    addEdit(&ui->line_up_dx_RTheta);
    addEdit(&ui->line_up_dy_RTheta);

    ui->line_low_dx_RTheta->setText(paramToString(0.0f));
    ui->line_low_dy_RTheta->setText(paramToString(0.0f));
    ui->line_up_dx_RTheta->setText(paramToString(0.0f));
    ui->line_up_dy_RTheta->setText(paramToString(0.0f));

    //2025_04_14_shha aligner dx/dy
    //! Aligner 보정 menu
    addEdit(&ui->line_low_Aligner_dx);
    addEdit(&ui->line_low_Aligner_dy);
    addEdit(&ui->line_up_Aligner_dx);
    addEdit(&ui->line_up_Aligner_dy);

    ui->line_low_Aligner_dx->setText(paramToString(0.0f));
    ui->line_low_Aligner_dy->setText(paramToString(0.0f));
    ui->line_up_Aligner_dx->setText(paramToString(0.0f));
    ui->line_up_Aligner_dy->setText(paramToString(0.0f));
    //end 2025_04_14_shha aligner dx/dy

}

/**
 * @brief job_test_station::initBtns
 * @details
 * @author unknown\n
 *         2025_04_14 shha
 * @note 2025_04_14 Aligner Signal/Slot 추가\n
 */
void job_test_station::initBtns()
{

    ui->pushButton_job_station_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->pushButton_job_station_up->setIconSize(QSize(20, 20));
    ui->pushButton_job_station_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->pushButton_job_station_down->setIconSize(QSize(20, 20));

    //2024_12_03 psy
    ui->btn_page_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_page_up->setIconSize(QSize(20, 20));
    ui->btn_page_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_page_down->setIconSize(QSize(20, 20));

    ui->btn_function_bar->setText("<<\nFunctn");

    ui->btn_low_get_2->setText("GET\nCURRENT LOCATION\n(LOWER)");
    ui->btn_up_get_2->setText("GET\nCURRENT LOCATION\n(UPPER)");
    ui->btn_copy_ltou_2->setText("LOWER->UPPER\nCOPY LOCATION");
    ui->btn_copy_utol_2->setText("UPPER->LOWER\nCOPY LOCATION");

    connect(ui->pushButton_job_station_up,SIGNAL(clicked()), this, SLOT(stationChange()));
    connect(ui->pushButton_job_station_down,SIGNAL(clicked()), this, SLOT(stationChange()));
    connect(ui->btn_refresh,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    connect(ui->btn_low_get_2,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    connect(ui->btn_up_get_2,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    connect(ui->btn_copy_ltou_2,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    connect(ui->btn_copy_utol_2,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    connect(ui->btn_param_copy,SIGNAL(clicked()), this, SLOT(handdlebutton()));

    connect(ui->pbClear, SIGNAL(clicked(bool)), this, SLOT(onClearStn()));

    connect(ui->btn_function_bar, SIGNAL(clicked()), this, SLOT(onToggle()));
    // 240502 jylee Add rTheta
    connect(ui->btn_up_RTheta_Calculator,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    connect(ui->btn_low_RTheta_Calculator,SIGNAL(clicked()), this, SLOT(handdlebutton()));

    //2025_04_14_shha aligner dx/dy
    //! 2025_04_14 Aligner Signal/Slot 추가
    connect(ui->btn_low_Aligner,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    connect(ui->btn_up_Aligner,SIGNAL(clicked()), this, SLOT(handdlebutton()));
    //end 2025_04_14_shha aligner dx/dy

#if 0
    //param1 2024_11_18_shha
    connect(ui->btn_StationSelect, SIGNAL(clicked()), this, SLOT(onToggle()));

    //param3
    connect(ui->btn_PitchMotionEnable, SIGNAL(clicked()), this, SLOT(onToggle()));

    //param4
    connect(ui->btn_intermediate_on, SIGNAL(clicked()), this, SLOT(onToggle()));

    //param5
    connect(ui->btn_RAxis,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_linear,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_negative_elbow,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_positive_elbow,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_negative_wrist,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_positive_wrist,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_hint_relative,SIGNAL(clicked()),this,SLOT(onToggle()));
    connect(ui->btn_hint_linear,SIGNAL(clicked()),this,SLOT(onToggle()));

    //param6
    connect(ui->btn_colliison_free_1st, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_colliison_free_2nd, SIGNAL(clicked()), this, SLOT(onToggle()));

    //2024_11_18_shha
    ui->btn_awc_enable->setHidden(true);
    ui->label_awcsenchannel_2->setHidden(true);
    ui->btn_awc_enable->setEnabled(false);
    //end 2024_11_18_shha

    //connect(ui->btn_awc_enable, SIGNAL(clicked()), this, SLOT(onToggle())); //2024_11_18_shha disable

    //param7
    connect(ui->btn_awc_sensor_none, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_awc_sensor_both, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_awc_sensor_left, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_awc_sensor_right, SIGNAL(clicked()), this, SLOT(onToggle()));

    //param8
    connect(ui->btn_MappingUse, SIGNAL(clicked()), this, SLOT(onToggle())); //2024_11_18_shha
    //connect(ui->btn_MapSensor_None, SIGNAL(clicked()), this, SLOT(onToggle()));
    //connect(ui->btn_MapSensor_Low, SIGNAL(clicked()), this, SLOT(onToggle()));
    //connect(ui->btn_MapSensor_Up, SIGNAL(clicked()), this, SLOT(onToggle()));

    //param9
    connect(ui->btn_MapSafeCount_None, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_MapSafeCount_1, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->btn_MapSafeCount_2, SIGNAL(clicked()), this, SLOT(onToggle()));
#endif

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

#if 0
    int numTabs = ui->tabWidget->count();

    for(int i=0; i<numTabs; i++){
        ui->tabWidget->setTabText(i, tr("PARAM_%1").arg(i+1));
    }
#endif

    allDataRead();
    connect(this, SIGNAL(stnNoChanged()), this, SLOT(loadData()));
    setStnNo(1);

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
    bool isErr = false;


#if 0
    if( ui->btn_RAxis->isChecked() )
#else
     if(!m_pTabWidget->getButtonChecked("MOTION_METHOD"))
#endif
    {
        dxdyRthetaconvert(stnprm.trans_low,isErr);
        if (isErr)
        {

            msg.msgInfo(MSG_QUESTION, "unsaved",
                            "Check the teaching data.\nR-Theta Lower Teaching data is incorrect.\nDo you want to continue?");
            if(msg.exec() != dlg_messagebox::Accepted){
                return;
            }
        }
        dxdyRthetaconvert(stnprm.trans_up,isErr);
        if(isErr)
        {
            msg.msgInfo(MSG_QUESTION, "unsaved", "Check the teaching data.\nR-Theta Upper Teaching data is incorrect.\nDo you want to continue?");
            if(msg.exec() != dlg_messagebox::Accepted)
            {
                return;
            }
        }
    }


    if(parameterSave(curStationNo) < 0)
    {
        msg.msgInfo(MSG_FORBID, "variable save", "Save failed..");
        msg.exec();
        return;
    }

    m_pTabWidget->clickedBtnSave();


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

    //teaching point
    valNames.append(tr(VAR_STNPARAM_LOCA1).arg(stnNum));
    value.type = CNVAR_TRANS;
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
    //end teaching point

#if 0
    //param1
    //2024_11_18_shha
    valNames.append(tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.bUsed? 1:0;
    values.append(value);
    //end 2024_11_18_shha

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
    //end param1

    //param2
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
    //end param2

    //param3
    valNames.append(tr(VAR_STNPARAM_EDGE_IDT).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.EdgeIdt;
    values.append(value);

    //2024_06_27_shha
    valNames.append(tr(VAR_STNPARAM_ELEVATOR_OFFSET).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.ElevatorOffset;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_PLACE_OFFSET).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.PlaceOffset;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_GRIP_DETECT_CHECK_TIME).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.GripDetectChkTime;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_WAFER_DETECT_CHECK_TIME).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.WaferDetectChkTime;
    values.append(value);

    valNames.append(tr(VAL_STNPARAM_PITCH_MOTION_ENABLE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.bPitchMotionEnable ? 1.0 : 0.0;
    values.append(value);

    valNames.append(tr(VAL_STNPARAM_PITCH_SENSOR_DELAY_TIME).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.dPitchSensorDelayTime;
    values.append(value);
    //end param3

    //param4
    valNames.append(tr(VAR_STNPARAM_RTCDTC).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.rtcDtc;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_RTCDEGREE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.rtcDegree;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_INTERMEDIATE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.isIntermediateEnable ? 1.0 : 0.0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_X).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.intermediateOffsetX;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_Y).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.intermediateOffsetY;
    values.append(value);
    //end param4

    //param5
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

    valNames.append(tr(VAR_STNPARAM_HINT).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.hint;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_WAITOFFSET).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.waitoffset;
    values.append(value);
    //end param5

    //param6
    valNames.append(tr(VAR_STNPARAM_ISREAR_2).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.collisionFree1stEnbale ? 1.0 : 0.0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_REAROFFSET_2).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.collisionFree1stOffset;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_ISREAR).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.collisionFree2ndEnbale ? 1.0 : 0.0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_REAROFFSET).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.collisionFree2ndOffset;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_AWCONOFF).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.isAwcEnable ? 1.0 : 0.0;
    values.append(value);
    //end param6

    //param7
    valNames.append(tr(VAR_WAFER_DETECT_MODE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = (float)stnprm.sel_awc_sen;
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
    //end param7

    //param8
    valNames.append(tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.bMappingUsed? 1:0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_STATION_MAP_ALARM_USE).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.bMappingAlarmUsed?1:0;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_SPEED).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMappingSpeed;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_THICKNESS_OFFSET1).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fThicknessOffset_1;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_THICKNESS_OFFSET2).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fThicknessOffset_2;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fAreaOffsetDn;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fAreaOffsetUp;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_OFFSET_Z_DOWN).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapOffsetZDn;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_OFFSET_Z_UP).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapOffsetZUp;
    values.append(value);
    //end param8

    //param9
    valNames.append(tr(VAR_STNPARAM_MAP_SAFE_COUNT).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapSafeCount;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_DIST_DETECT).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapDistDetect;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_SAFE1_DIST).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapSafe1_Dist;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_SAFE2_DIST).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapSafe2_Dist;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_WTOW_MIN).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapWtoW_Min;
    values.append(value);

    valNames.append(tr(VAR_STNPARAM_MAP_WTOW_MAX).arg(stnNum));
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnprm.fMapWtoW_Max;
    values.append(value);
    //param9

#endif
    if(nrobo->setVariables(valNames, values)!=0)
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

    //teaching point
    valNames.append(tr(VAR_STNPARAM_LOCA1).arg(stnNo));//low
    valNames.append(tr(VAR_STNPARAM_LOCA2).arg(stnNo));//up
    valNames.append(tr(VAR_STNPARAM_JLOCA).arg(stnNo));//joint

#if 0
    //param1
    valNames.append(tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo));//2024_11_18_shha
    valNames.append(tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_SPEED).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_PITCH).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOORIN).arg(stnNo));

    //param2
    valNames.append(tr(VAR_STNPARAM_UP_STR).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_UPSPEED).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOWNSPEED).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_DOOROUT).arg(stnNo));

    //param3
    valNames.append(tr(VAR_STNPARAM_EDGE_IDT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_ELEVATOR_OFFSET).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_PLACE_OFFSET).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_GRIP_DETECT_CHECK_TIME).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_WAFER_DETECT_CHECK_TIME).arg(stnNo));
    valNames.append(tr(VAL_STNPARAM_PITCH_MOTION_ENABLE).arg(stnNo));
    valNames.append(tr(VAL_STNPARAM_PITCH_SENSOR_DELAY_TIME).arg(stnNo));

    //param4
    valNames.append(tr(VAR_STNPARAM_RTCDTC).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_RTCDEGREE).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_INTERMEDIATE).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_X).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_INTER_OFFSET_Y).arg(stnNo));

    //param5
    valNames.append(tr(VAR_STNPARAM_MOTION).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_ELBOW).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_WRIST).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_HINT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_WAITOFFSET).arg(stnNo));

    //param6
    valNames.append(tr(VAR_STNPARAM_ISREAR_2).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_REAROFFSET_2).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_ISREAR).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_REAROFFSET).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));

    //param7
    valNames.append(tr(VAR_WAFER_DETECT_MODE).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCSENCHANNEL).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));

    //param8
    valNames.append(tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNo));  //2024_11_18_shha
    valNames.append(tr(VAR_STNPARAM_STATION_MAP_ALARM_USE).arg(stnNo)); //2024_11_22_shha
    valNames.append(tr(VAR_STNPARAM_MAP_SPEED).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_THICKNESS_OFFSET1).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_THICKNESS_OFFSET2).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MAP_OFFSET_Z_DOWN).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MAP_OFFSET_Z_UP).arg(stnNo));

    //param9
    valNames.append(tr(VAR_STNPARAM_MAP_SAFE_COUNT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MAP_DIST_DETECT).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MAP_SAFE1_DIST).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MAP_SAFE2_DIST).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MAP_WTOW_MIN).arg(stnNo));
    valNames.append(tr(VAR_STNPARAM_MAP_WTOW_MAX).arg(stnNo));
#endif

    if(nrobo->getVariables(valNames, values) != 0)
    {
        return;
    }

    if(--stnNo < 0){
        stnNo = 0;
    }

    if(valNames.size() == values.size())
    {
        //teaching point
        oldParam[stnNo].trans_low = values[STN_NUM_LOCA_LOW].val.trans;
        oldParam[stnNo].trans_up = values[STN_NUM_LOCA_UP].val.trans;
        oldParam[stnNo].joint = values[STN_NUM_JLOCA].val.joint;

#if 0
        //param1
        //2024_11_18_shha
        if(values[STN_NUM_STATION_USE].val.f32 == 1.0) oldParam[stnNo].bUsed = true;
        else oldParam[stnNo].bUsed = false;

        if(isnan(values[STN_NUM_SLOT].val.f32)) oldParam[stnNo].numSlot = -1;
        else oldParam[stnNo].numSlot = (int)values[STN_NUM_SLOT].val.f32;

        if(isnan(values[STN_NUM_SPEED].val.f32)) oldParam[stnNo].speed = -1;
        else oldParam[stnNo].speed = (int)values[STN_NUM_SPEED].val.f32;

        oldParam[stnNo].pitch = values[STN_NUM_PITCH].val.f32;

        if(isnan(values[STN_NUM_DOORIN].val.f32)) oldParam[stnNo].doorIn = -1;
        else oldParam[stnNo].doorIn = (int)values[STN_NUM_DOORIN].val.f32;
        //end param1

        //param2
        oldParam[stnNo].upStroke = values[STN_NUM_UPSTR].val.f32;
        oldParam[stnNo].downStroke = values[STN_NUM_DOWNSTR].val.f32;
        oldParam[stnNo].upSpeed = values[STN_NUM_UPSPD].val.f32;
        oldParam[stnNo].downSpeed = values[STN_NUM_DOWNSPD].val.f32;

        if(isnan(values[STN_NUM_DOOROUT].val.f32)) oldParam[stnNo].doorOut = -1;
        else oldParam[stnNo].doorOut = (int)values[STN_NUM_DOOROUT].val.f32;
        //end param2

        //param3
        oldParam[stnNo].EdgeIdt = values[STN_NUM_GRIPOFF].val.f32;
        oldParam[stnNo].ElevatorOffset = values[STN_NUM_ELEVATOROFF].val.f32;
        oldParam[stnNo].PlaceOffset = values[STN_NUM_PLACEOFF].val.f32;
        oldParam[stnNo].GripDetectChkTime = values[STN_NUM_GRIP_DETECT_CHECK_TIME].val.f32;
        oldParam[stnNo].WaferDetectChkTime = values[STN_NUM_WAFER_DETECT_CHECK_TIME].val.f32;
        if(values[STN_NUM_PITCH_MOTION_ENABLE].val.f32==1.0) oldParam[stnNo].bPitchMotionEnable = true;
        else oldParam[stnNo].bPitchMotionEnable = false;
        oldParam[stnNo].dPitchSensorDelayTime = values[STN_NUM_PITCH_SENSOR_DELAY_TIME].val.f32;
        //end param3

        //param4
        if(isnan(values[STN_NUM_RTCDTC].val.f32)) oldParam[stnNo].rtcDtc = -1;
        else oldParam[stnNo].rtcDtc = values[STN_NUM_RTCDTC].val.f32;

        if(isnan(values[STN_NUM_RTCDEGREE].val.f32)) oldParam[stnNo].rtcDegree = -1;
        else oldParam[stnNo].rtcDegree = values[STN_NUM_RTCDEGREE].val.f32;

        if(values[STN_NUM_INTERMEDIDATEONOFF].val.f32 == 1.0)
            oldParam[stnNo].isIntermediateEnable = true;
        else
            oldParam[stnNo].isIntermediateEnable = false;

        if(isnan(values[STN_NUM_INTERMEDIATE_OFFSET_X].val.f32))
            oldParam[stnNo].intermediateOffsetX = -1;
        else
            oldParam[stnNo].intermediateOffsetX = values[STN_NUM_INTERMEDIATE_OFFSET_X].val.f32;

        if(isnan(values[STN_NUM_INTERMEDIATE_OFFSET_Y].val.f32))
            oldParam[stnNo].intermediateOffsetY = -1;
        else
            oldParam[stnNo].intermediateOffsetY = values[STN_NUM_INTERMEDIATE_OFFSET_Y].val.f32;
        //end param4

        //param5
        if(isnan(values[STN_NUM_MOTION].val.f32)) oldParam[stnNo].motion = RAXIS_TYPE;
        else oldParam[stnNo].motion = (int)values[STN_NUM_MOTION].val.f32;

        if(isnan(values[STN_NUM_ELBOW].val.f32)) oldParam[stnNo].elbow = NEGATIVE_ELBOW_TYPE;
        else oldParam[stnNo].elbow = (int)values[STN_NUM_ELBOW].val.f32;

        if(isnan(values[STN_NUM_WRIST].val.f32)) oldParam[stnNo].wrist = NEGATIVE_WRIST_TYPE;
        else oldParam[stnNo].wrist = (int)values[STN_NUM_WRIST].val.f32;

        if(isnan(values[STN_NUM_HINT].val.f32)) oldParam[stnNo].hint = HINT_RELATIVE_TYPE;
        else oldParam[stnNo].hint = (int)values[STN_NUM_HINT].val.f32;

        if(isnan(values[STN_NUM_WAITOFFSET].val.f32)) oldParam[stnNo].waitoffset = -1;
        else oldParam[stnNo].waitoffset = values[STN_NUM_WAITOFFSET].val.f32;
        //end param5

        //param6
        if(values[STN_NUM_COL_FREE_1ST_ENABLE].val.f32 == 1.0) oldParam[stnNo].collisionFree1stEnbale = true;
        else
            oldParam[stnNo].collisionFree1stEnbale = false;

        if(isnan(values[STN_NUM_COL_FREE_1ST_OFFSET].val.f32)) oldParam[stnNo].collisionFree1stOffset = -1;
        else
            oldParam[stnNo].collisionFree1stOffset = values[STN_NUM_COL_FREE_1ST_OFFSET].val.f32;

        if(values[STN_NUM_COL_FREE_2ND_ENABLE].val.f32 == 1.0){
            oldParam[stnNo].collisionFree2ndEnbale = true;
        }
        else{
            oldParam[stnNo].collisionFree2ndEnbale = false;
        }

        if(isnan(values[STN_NUM_COL_FREE_2ND_OFFSET].val.f32))
            oldParam[stnNo].collisionFree2ndOffset = -1;
        else
            oldParam[stnNo].collisionFree2ndOffset = values[STN_NUM_COL_FREE_2ND_OFFSET].val.f32;

        if(values[STN_NUM_AWC_ENABLE].val.f32 == 1.0) oldParam[stnNo].isAwcEnable = true;
        else oldParam[stnNo].isAwcEnable = false;
        //end param6

        //param7
        oldParam[stnNo].sel_awc_sen = (SEL_AWC_SEN)values[STN_NUM_WAFER_SELECT_MODE].val.f32;

        if(isnan(values[STN_NUM_AWCCHANNEL].val.f32)) oldParam[stnNo].awcSenChannel = -1;
        else oldParam[stnNo].awcSenChannel = values[STN_NUM_AWCCHANNEL].val.f32;

        if(isnan(values[STN_NUM_AWCLIMMINX].val.f32)) oldParam[stnNo].awcLimMinX = -1;
        else oldParam[stnNo].awcLimMinX = values[STN_NUM_AWCLIMMINX].val.f32;

        if(isnan(values[STN_NUM_AWCLIMMINY].val.f32)) oldParam[stnNo].awcLimMinY = -1;
        else oldParam[stnNo].awcLimMinY = values[STN_NUM_AWCLIMMINY].val.f32;

        if(isnan(values[STN_NUM_AWCLIMMAXX].val.f32)) oldParam[stnNo].awcLimMaxX = -1;
        else oldParam[stnNo].awcLimMaxX = values[STN_NUM_AWCLIMMAXX].val.f32;

        if(isnan(values[STN_NUM_AWCLIMMAXY].val.f32)) oldParam[stnNo].awcLimMaxY = -1;
        else oldParam[stnNo].awcLimMaxY = values[STN_NUM_AWCLIMMAXY].val.f32;
        //end param7

        //param8
        //2024_11_18_shha
        if(values[STN_NUM_MAP_USE].val.f32 == 1.0) oldParam[stnNo].bMappingUsed = true;
        else oldParam[stnNo].bMappingUsed = false;

        //2024_11_22_shha
        if(values[STN_NUM_MAP_ALARM_USE].val.f32 == 1.0) oldParam[stnNo].bMappingAlarmUsed = true;
        else oldParam[stnNo].bMappingAlarmUsed = false;

        if(isnan(values[STN_NUM_MAPPING_SPEED].val.f32))
            oldParam[stnNo].fMappingSpeed = -1;
        else
            oldParam[stnNo].fMappingSpeed = values[STN_NUM_MAPPING_SPEED].val.f32;

        if(isnan(values[STN_NUM_THICKNESS_OFFSET1].val.f32))
            oldParam[stnNo].fThicknessOffset_1 = 0;
        else
            oldParam[stnNo].fThicknessOffset_1 = values[STN_NUM_THICKNESS_OFFSET1].val.f32;

        if(isnan(values[STN_NUM_THICKNESS_OFFSET2].val.f32))
            oldParam[stnNo].fThicknessOffset_2 = 0;
        else
            oldParam[stnNo].fThicknessOffset_2 = values[STN_NUM_THICKNESS_OFFSET2].val.f32;

        if(isnan(values[STN_NUM_WAFER_AREA_OFFSET_DN].val.f32))
            oldParam[stnNo].fAreaOffsetDn = -1;
        else
            oldParam[stnNo].fAreaOffsetDn = values[STN_NUM_WAFER_AREA_OFFSET_DN].val.f32;

        if(isnan(values[STN_NUM_WAFER_AREA_OFFSET_UP].val.f32))
            oldParam[stnNo].fAreaOffsetUp = -1;
        else
            oldParam[stnNo].fAreaOffsetUp = values[STN_NUM_WAFER_AREA_OFFSET_UP].val.f32;

        if(isnan(values[STN_NUM_MAP_OFFSET_Z_DN].val.f32)) oldParam[stnNo].fMapOffsetZDn = -1;
        else oldParam[stnNo].fMapOffsetZDn = values[STN_NUM_MAP_OFFSET_Z_DN].val.f32;

        if(isnan(values[STN_NUM_MAP_OFFSET_Z_UP].val.f32)) oldParam[stnNo].fMapOffsetZUp = -1;
        else oldParam[stnNo].fMapOffsetZUp = values[STN_NUM_MAP_OFFSET_Z_UP].val.f32;
        //end param8


        //param9
        if(isnan(values[STN_NUM_MAP_SAFE_COUNT].val.f32)) oldParam[stnNo].fMapSafeCount = -1;
        else oldParam[stnNo].fMapSafeCount = values[STN_NUM_MAP_SAFE_COUNT].val.f32;

        if(isnan(values[STN_NUM_MAP_DIST_DETECT].val.f32)) oldParam[stnNo].fMapDistDetect = -1;
        else oldParam[stnNo].fMapDistDetect = values[STN_NUM_MAP_DIST_DETECT].val.f32;

        if(isnan(values[STN_NUM_MAP_SAFE1_DIST].val.f32)) oldParam[stnNo].fMapSafe1_Dist = -1;
        else oldParam[stnNo].fMapSafe1_Dist = values[STN_NUM_MAP_SAFE1_DIST].val.f32;

        if(isnan(values[STN_NUM_MAP_SAFE2_DIST].val.f32)) oldParam[stnNo].fMapSafe2_Dist = -1;
        else oldParam[stnNo].fMapSafe2_Dist = values[STN_NUM_MAP_SAFE2_DIST].val.f32;

        if(isnan(values[STN_NUM_MAP_WTOW_MIN].val.f32)) oldParam[stnNo].fMapWtoW_Min = 0;
        else oldParam[stnNo].fMapWtoW_Min = values[STN_NUM_MAP_WTOW_MIN].val.f32;

        if(isnan(values[STN_NUM_MAP_WTOW_MAX].val.f32)) oldParam[stnNo].fMapWtoW_Max = 0;
        else oldParam[stnNo].fMapWtoW_Max = values[STN_NUM_MAP_WTOW_MAX].val.f32;
        //param9
#endif

    }

    loadedParam = oldParam[stnNo];
}

void job_test_station::getLoadedParam(){
    stnprm = loadedParam;
}

/**
 * @brief job_test_station::handdlebutton
 * @author unknown\n
 *         2025_04_14 shha\n
 * @date 2025_04_14\n
 * @note
 *       2025_04_14 Aligner 얼라이너 보정 데이터(dx/dy) 적용 버튼 추가\n
 */
void job_test_station::handdlebutton(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_low_get_2)
    {

        float* trans = nrobo->getCurTrans();

        stnprm.trans_low.p[0] = trans[0];
        stnprm.trans_low.p[1] = trans[1];
        stnprm.trans_low.p[2] = trans[2];
        stnprm.trans_low.eu[0] = trans[3];
        stnprm.trans_low.eu[1] = trans[4];
        stnprm.trans_low.eu[2] = trans[5];

        for(int i=0;i<4;i++)
        {
            axisList[0][i].edit->setText(paramToString(trans[i]));
        }
    }
    else if(btn == ui->btn_up_get_2)
    {

        float* trans = nrobo->getCurTrans();

        stnprm.trans_up.p[0] = trans[0];
        stnprm.trans_up.p[1] = trans[1];
        stnprm.trans_up.p[2] = trans[2];
        stnprm.trans_up.eu[0] = trans[3];
        stnprm.trans_up.eu[1] = trans[4];
        stnprm.trans_up.eu[2] = trans[5];

        for(int i=0;i<4;i++)
        {
            axisList[1][i].edit->setText(paramToString(trans[i]));
        }
    }
    else if(btn == ui->btn_copy_ltou_2)
    {

        dlg_messagebox msg;
        QString valName;
        cn_variant value;
        float hand_gap = 0.0f;

        valName = DEF_VAL_HAND_GAP;

        if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value))
        {
            hand_gap = value.val.f32;
        }

        valName = (tr(VAR_STNPARAM_LOCA1).arg(curStationNo));

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,valName,&value))
        {
            msg.msgInfo(MSG_FORBID, "critical",
                            "Lower hand teaching data is not exist!!");
            msg.exec();
            return;
        }
        else
        {
            stnprm.trans_up.p[0] = value.val.trans.p[0];
            stnprm.trans_up.p[1] = value.val.trans.p[1];
            stnprm.trans_up.p[2] = value.val.trans.p[2] - hand_gap;
            stnprm.trans_up.eu[0] = value.val.trans.eu[0];
            stnprm.trans_up.eu[1] = value.val.trans.eu[1];
            stnprm.trans_up.eu[2] = value.val.trans.eu[2];

            updateView();
        }
    }
    else if(btn == ui->btn_copy_utol_2)
    {

        dlg_messagebox msg;
        QString valName;
        cn_variant value;
        float hand_gap = 0.0f;

        valName = DEF_VAL_HAND_GAP;

        if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value))
        {
            hand_gap = value.val.f32;
        }

        valName = (tr(VAR_STNPARAM_LOCA2).arg(curStationNo));

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,valName,&value))
        {
            msg.msgInfo(MSG_FORBID, "critical",
                            "Upper hand teaching data is not exist!!");
            msg.exec();
            return;
        }
        else
        {
            stnprm.trans_low.p[0] = value.val.trans.p[0];
            stnprm.trans_low.p[1] = value.val.trans.p[1];
            stnprm.trans_low.p[2] = value.val.trans.p[2] + hand_gap;
            stnprm.trans_low.eu[0] = value.val.trans.eu[0];
            stnprm.trans_low.eu[1] = value.val.trans.eu[1];
            stnprm.trans_low.eu[2] = value.val.trans.eu[2];

            updateView();
        }
    }
    else if(btn == ui->btn_refresh)
    {
        //2023-12-03 psy
        m_pTabWidget->clickedBtnRefresh();

        RefreshData();
    }
    else if(btn == ui->btn_param_copy)
    {

        QPushButton* edit = qobject_cast<QPushButton*>(sender());
        dlg_stn_param_copy copyDlg(this);

        copyDlg.setModal(true);
        copyDlg.autoPosition(edit);

        copyDlg.exec();
    }

    //240502 jylee Add rTheta
    else if(btn == ui->btn_low_RTheta_Calculator)
    {
        cn_trans inputTrans;
        cn_trans retTrans;
        float dx,dy;
        bool isfloat;
        bool isErr = false;

        inputTrans = stnprm.trans_low;

        dx = ui->line_low_dx_RTheta->text().toFloat(&isfloat);
        if( isfloat == FALSE )
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
            msg.exec();
            return;
        }

        dy = ui->line_low_dy_RTheta->text().toFloat(&isfloat);
        if( isfloat == FALSE )
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
            msg.exec();
            return;
        }

        inputTrans.p[0] = inputTrans.p[0] + dx;
        inputTrans.p[1] = inputTrans.p[1] + dy;

        retTrans = dxdyRthetaconvert(inputTrans,isErr);

        stnprm.trans_low = retTrans;
        axisList[0][0].edit->setText(paramToString(stnprm.trans_low.p[0]));
        axisList[0][1].edit->setText(paramToString(stnprm.trans_low.p[1]));
        axisList[0][2].edit->setText(paramToString(stnprm.trans_low.p[2]));
        axisList[0][3].edit->setText(paramToString(stnprm.trans_low.eu[0]));

    }

    //240502 jylee Add rTheta
    else if(btn == ui->btn_up_RTheta_Calculator)
    {
        cn_trans inputTrans;
        cn_trans retTrans;
        float dx,dy;
        bool isfloat;
        bool isErr = false;

        inputTrans = stnprm.trans_up;

        dx = ui->line_up_dx_RTheta->text().toFloat(&isfloat);

        if( isfloat == FALSE )
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
            msg.exec();
            return;
        }


        dy = ui->line_up_dy_RTheta->text().toFloat(&isfloat);

        if( isfloat == FALSE )
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM SAVE ERROR", "Please check param type.");
            msg.exec();
            return;
        }

        inputTrans.p[0] = inputTrans.p[0] + dx;
        inputTrans.p[1] = inputTrans.p[1] + dy;

        retTrans = dxdyRthetaconvert(inputTrans,isErr);

        stnprm.trans_up = retTrans;
        axisList[1][0].edit->setText(paramToString(stnprm.trans_up.p[0]));
        axisList[1][1].edit->setText(paramToString(stnprm.trans_up.p[1]));
        axisList[1][2].edit->setText(paramToString(stnprm.trans_up.p[2]));
        axisList[1][3].edit->setText(paramToString(stnprm.trans_up.eu[0]));
    }
    //! 2025_04_14_shha aligner low dx/dy button
    else if(btn == ui->btn_low_Aligner)
    {
        cn_trans inputTrans;
        float dx,dy, radT;
        bool isfloat;
        const float dT = 90.0;

        if(ui->station_tab->currentIndex() != 0)
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM ERROR", "Parameter selection is incorrect.\nButton selection: Lower Aligner\nTeaching position: Upper Arm");
            msg.exec();
            return;
        }

        inputTrans = stnprm.trans_low;
        radT = static_cast<float>((stnprm.trans_low.eu[0] + dT)*DTOR);//(float)((stnprm.trans_low.eu[0] + dT )* DTOR);

        dx = (-1)*ui->line_low_Aligner_dy->text().toFloat(&isfloat);
        if(isnan(dx))
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM ERROR", "The entered dx is incorrect");
            msg.exec();
            return;
        }

        dy = ui->line_low_Aligner_dx->text().toFloat(&isfloat) * sin(radT);
        if(isnan(dy))
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM ERROR", "The entered dy is incorrect");
            msg.exec();
            return;
        }

        inputTrans.p[0] = inputTrans.p[0] + ( dx* sin(radT)) + (dy * cos(radT));
        inputTrans.p[1] = inputTrans.p[1] + (dy*sin(radT)) - (dx * cos(radT));

        stnprm.trans_low = inputTrans;
        axisList[0][0].edit->setText(paramToString(stnprm.trans_low.p[0])); //x
        axisList[0][1].edit->setText(paramToString(stnprm.trans_low.p[1])); //y
        axisList[0][2].edit->setText(paramToString(stnprm.trans_low.p[2])); //z
        axisList[0][3].edit->setText(paramToString(stnprm.trans_low.eu[0]));//t

    }
    //! 2025_04_14_shha aligner up dx/dy button
    else if(btn == ui->btn_up_Aligner)
    {
        cn_trans inputTrans;
        float dx,dy, radT;
        bool isfloat;
        const float dT = 90.0;

        if(ui->station_tab->currentIndex() != 1)
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM ERROR", "Parameter selection is incorrect.\nButton selection: Upper Aligner\nTeaching position: Lower Arm");
            msg.exec();
            return;
        }

        inputTrans = stnprm.trans_up;
        radT = static_cast<float>((stnprm.trans_up.eu[0] + dT )* DTOR);

        dx = (-1)*ui->line_up_Aligner_dy->text().toFloat(&isfloat);
        if(isnan(dx))
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM ERROR", "The entered dx is incorrect");
            msg.exec();
            return;
        }

        dy = ui->line_up_Aligner_dx->text().toFloat(&isfloat) * sin(radT);
        if(isnan(dy))
        {
            dlg_messagebox msg;
            msg.msgInfo(MSG_FORBID, "PARAM ERROR", "The entered dy is incorrect");
            msg.exec();
            return;
        }

        inputTrans.p[0] = inputTrans.p[0] + ( dx* sin(radT)) + (dy * cos(radT));
        inputTrans.p[1] = inputTrans.p[1] + (dy*sin(radT)) - (dx * cos(radT));

        stnprm.trans_up = inputTrans;
        axisList[1][0].edit->setText(paramToString(stnprm.trans_up.p[0])); //x
        axisList[1][1].edit->setText(paramToString(stnprm.trans_up.p[1])); //y
        axisList[1][2].edit->setText(paramToString(stnprm.trans_up.p[2])); //z
        axisList[1][3].edit->setText(paramToString(stnprm.trans_up.eu[0]));//t
    }
}

/**
 * @brief job_test_station::onToggle
 * @details push 버튼 입력했을때 동작 함수
 * @author \n
 *        2025_04_14 shha
 * @date 2025_04_14 page 2 및 Aligner Menu 추가
 */
void job_test_station::onToggle()
{

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_function_bar)
    {
        if(functionPage==2)
        {

            functionPage=0;
            ui->btn_function_bar->setChecked(false);
        }
        else
        {
            functionPage++;
            ui->btn_function_bar->setChecked(true);
        }

        qDebug("%s >>>>> funcpage %d", Q_FUNC_INFO, functionPage);
    }

    if(functionPage==1)
    {
        showTab(true);
        ui->btn_function_bar->setText("Func\nPage1");
        ui->widget_function->setGeometry(10,70,450,310);
        ui->widget_function_2->setGeometry(10,410,450,310);
    }
    else if(functionPage==2)
    {
        showTab(true);
        ui->btn_function_bar->setText("Func\nPage2");
        ui->widget_function->setGeometry(10,410,450,310);
        ui->widget_function_2->setGeometry(10,70,450,310);
    }
    else
    {
        showTab(false);
        ui->btn_function_bar->setText("<<\nFunctn");
        ui->widget_function->setGeometry(10,410,450,310);
        ui->widget_function_2->setGeometry(10,410,450,310);
        if(m_bError) ui->label_error->hide();

    }


#if 0
    //2024_11_18_shha
    //param1 statin used flag
    if(btn == ui->btn_StationSelect)
    {
        if(stnprm.bUsed==true)
        {
            stnprm.bUsed=false;
            ui->btn_StationSelect->setChecked(false);
            ui->btn_StationSelect->setText("OFF");
        }
        else
        {
            stnprm.bUsed=true;
            ui->btn_StationSelect->setChecked(true);
            ui->btn_StationSelect->setText("ON");
        }
    }
    //end 2024_11_18_shha

    if(btn == ui->btn_intermediate_on)
    {
        stnprm.isIntermediateEnable = !stnprm.isIntermediateEnable;
        setIntermediateEnable(stnprm.isIntermediateEnable);
    }

    if(btn == ui->btn_RAxis)
    {
        ui->btn_RAxis->setChecked(true);
        ui->btn_linear->setChecked(false);

        //240502 jylee Add rTheta
        ui->btn_low_RTheta_Calculator->setEnabled(true);
        ui->btn_up_RTheta_Calculator->setEnabled(true);
        stnprm.motion = RAXIS_TYPE;
    }

    if(btn == ui->btn_linear)
    {
        ui->btn_RAxis->setChecked(false);
        ui->btn_linear->setChecked(true);

        //240502 jylee Add rTheta
        ui->btn_low_RTheta_Calculator->setEnabled(false);
        ui->btn_up_RTheta_Calculator->setEnabled(false);
        stnprm.motion = LINEAR_TYPE;
    }

    if(btn == ui->btn_negative_elbow){
        ui->btn_negative_elbow->setChecked(true);
        ui->btn_positive_elbow->setChecked(false);
        stnprm.elbow = NEGATIVE_ELBOW_TYPE;
    }

    if(btn == ui->btn_positive_elbow){
        ui->btn_negative_elbow->setChecked(false);
        ui->btn_positive_elbow->setChecked(true);
        stnprm.elbow = POSITIVE_ELBOW_TYPE;
    }

    if(btn == ui->btn_negative_wrist){
        ui->btn_negative_wrist->setChecked(true);
        ui->btn_positive_wrist->setChecked(false);
        stnprm.wrist = NEGATIVE_WRIST_TYPE;
    }

    if(btn == ui->btn_positive_wrist){
        ui->btn_negative_wrist->setChecked(false);
        ui->btn_positive_wrist->setChecked(true);
        stnprm.wrist = POSITIVE_WRIST_TYPE;
    }

    if(btn == ui->btn_hint_relative){
        ui->btn_hint_relative->setChecked(true);
        ui->btn_hint_linear->setChecked(false);
        stnprm.hint = HINT_RELATIVE_TYPE;
    }

    if(btn == ui->btn_hint_linear){
        ui->btn_hint_relative->setChecked(false);
        ui->btn_hint_linear->setChecked(true);
        stnprm.hint = HINT_LINEAR_TYPE;
    }

    if(btn == ui->btn_colliison_free_1st){
        stnprm.collisionFree1stEnbale = !stnprm.collisionFree1stEnbale;
        setcolliFree1stEnable(stnprm.collisionFree1stEnbale);
    }

    if(btn == ui->btn_colliison_free_2nd){
        stnprm.collisionFree2ndEnbale = !stnprm.collisionFree2ndEnbale;
        setcolliFree2ndEnable(stnprm.collisionFree2ndEnbale);
    }

    if(btn == ui->btn_awc_enable){
        stnprm.isAwcEnable = !stnprm.isAwcEnable;
        setAwcEnable(stnprm.isAwcEnable);
    }

    // 240529 jylee PitchMotionEnable
    if(btn == ui->btn_PitchMotionEnable)
    {
        stnprm.bPitchMotionEnable = !stnprm.bPitchMotionEnable;
        setPitchMotionEnable(stnprm.bPitchMotionEnable);
    }

    //none
    if(btn == ui->btn_awc_sensor_none)
    {
        stnprm.sel_awc_sen = SEL_NONE;

        ui->btn_awc_sensor_left->setChecked(false);
        ui->btn_awc_sensor_right->setChecked(false);
        ui->btn_awc_sensor_both->setChecked(false);
    }

   //Left
   if(btn == ui->btn_awc_sensor_left)
   {
       stnprm.sel_awc_sen = SEL_LEFT;

       ui->btn_awc_sensor_none->setChecked(false);
       ui->btn_awc_sensor_right->setChecked(false);
       ui->btn_awc_sensor_both->setChecked(false);
   }

   //Right
   if(btn == ui->btn_awc_sensor_right)
   {
       stnprm.sel_awc_sen = SEL_RIGHT;
       ui->btn_awc_sensor_none->setChecked(false);
       ui->btn_awc_sensor_left->setChecked(false);
       ui->btn_awc_sensor_both->setChecked(false);
   }

   //Both
   if(btn == ui->btn_awc_sensor_both)
   {
       stnprm.sel_awc_sen = SEL_BOTH;
       ui->btn_awc_sensor_none->setChecked(false);
       ui->btn_awc_sensor_left->setChecked(false);
       ui->btn_awc_sensor_right->setChecked(false);
   }

   //param8
   //2024_11_18_shha
   if(btn == ui->btn_MappingUse)
   {
       if(stnprm.bMappingUsed==true)
       {
           stnprm.bMappingUsed=false;
           ui->btn_MappingUse->setChecked(false);
           ui->btn_MappingUse->setText("OFF");
       }
       else
       {
           stnprm.bMappingUsed=true;
           ui->btn_MappingUse->setChecked(true);
           ui->btn_MappingUse->setText("ON");
       }
   }
   //end 2024_11_18_shha

   //2024_06_13_shha ATRA-SV param9
    if(btn==ui->btn_MapSafeCount_None)
    {
        stnprm.fMapSafeCount=0;
        ui->btn_MapSafeCount_1->setChecked(false);
        ui->btn_MapSafeCount_2->setChecked(false);
    }

    if(btn==ui->btn_MapSafeCount_1)
    {
        stnprm.fMapSafeCount=1;
        ui->btn_MapSafeCount_None->setChecked(false);
        ui->btn_MapSafeCount_2->setChecked(false);
    }

    if(btn==ui->btn_MapSafeCount_2)
    {
        stnprm.fMapSafeCount=2;
        ui->btn_MapSafeCount_None->setChecked(false);
        ui->btn_MapSafeCount_1->setChecked(false);
    }
#endif
    //end //2024_06_13_shha ATRA-SV param9


}

void job_test_station::RefreshData(){
    readStnParam(curStationNo);
    m_pTabWidget->clickedBtnRefresh();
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
    if(isChanged() && (curStationNo != 0))
    {
        msg.msgInfo(MSG_QUESTION, "unsaved", "Settings are changed..\nDo you want to continue?");
        if(msg.exec() != dlg_messagebox::Accepted){
            return;
        }
    }
    curStationNo = stnNo;
    ui->lcdNumber_job_station_stationNO->display(curStationNo);

    emit stnNoChanged();

    //2023-12-03 psy
    m_pTabWidget->stnNumChange(curStationNo);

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

//2024_11_18_shha param1
void job_test_station::setStationUse(bool isEnable)
{

    //ui->btn_StationSelect->setChecked(isEnable);
    //
    //if(isEnable)
    //{
    //    ui->btn_StationSelect->setText(tr("ON"));
    //}
    //else{
    //    ui->btn_StationSelect->setText(tr("OFF"));
    //}
}
//end 2024_11_18_shha

/*
void job_test_station::setAwcEnable(bool isEnable){

    ui->btn_awc_enable->setChecked(isEnable);

    if(isEnable){
        ui->btn_awc_enable->setText(tr("ON"));
    }
    else{
        ui->btn_awc_enable->setText(tr("OFF"));
    }
}
*/

void job_test_station::setcolliFree1stEnable(bool isEnable){

    //ui->btn_colliison_free_1st->setChecked(isEnable);
    //
    //if(isEnable){
    //    ui->btn_colliison_free_1st->setText(tr("ON"));
    //}
    //else{
    //    ui->btn_colliison_free_1st->setText(tr("OFF"));
    //}
}

void job_test_station::setcolliFree2ndEnable(bool isEnable){

    //ui->btn_colliison_free_2nd->setChecked(isEnable);
    //
    //if(isEnable){
    //    ui->btn_colliison_free_2nd->setText(tr("ON"));
    //}
    //else{
    //    ui->btn_colliison_free_2nd->setText(tr("OFF"));
    //}
}

void job_test_station::setIntermediateEnable(bool isEnable){

    //ui->btn_intermediate_on->setChecked(isEnable);
    //
    //if(isEnable){
    //    ui->btn_intermediate_on->setText(tr("ON"));
    //}
    //else{
    //    ui->btn_intermediate_on->setText(tr("OFF"));
    //}
}

// 240529 jylee PitchMotionEnable
void job_test_station::setPitchMotionEnable(bool isEnable)
{

    //ui->btn_PitchMotionEnable->setChecked(isEnable);
    //
    //if(isEnable)
    //{
    //    ui->btn_PitchMotionEnable->setText(tr("ON"));
    //}
    //else
    //{
    //    ui->btn_PitchMotionEnable->setText(tr("OFF"));
    //}
}


void job_test_station::updateElbowType(int elbowtype){

    //switch(elbowtype){
    //    case NEGATIVE_ELBOW_TYPE :
    //        ui->btn_negative_elbow->setChecked(true);
    //        ui->btn_positive_elbow->setChecked(false);
    //        break;
    //    case POSITIVE_ELBOW_TYPE :
    //        ui->btn_negative_elbow->setChecked(false);
    //        ui->btn_positive_elbow->setChecked(true);
    //        break;
    //    default :
    //        ui->btn_negative_elbow->setChecked(true);
    //        ui->btn_positive_elbow->setChecked(false);
    //        break;
    //}
}


/*
void job_test_station::updateWristType(int wristtype){

    switch(wristtype){
        case NEGATIVE_WRIST_TYPE :
            ui->btn_negative_wrist->setChecked(true);
            ui->btn_positive_wrist->setChecked(false);
            break;
        case POSITIVE_WRIST_TYPE :
            ui->btn_negative_wrist->setChecked(false);
            ui->btn_positive_wrist->setChecked(true);

            break;
        default :
            ui->btn_negative_wrist->setChecked(true);
            ui->btn_positive_wrist->setChecked(false);
            break;
    }
}
*/

void job_test_station::updateMotionType(int motiontype){

    //switch(motiontype){
    //    case RAXIS_TYPE :
    //        ui->btn_RAxis->setChecked(true);
    //        ui->btn_linear->setChecked(false);
    //
    //        //240502 jylee Add rTheta
    //        ui->btn_low_RTheta_Calculator->setEnabled(true);
    //        ui->btn_up_RTheta_Calculator->setEnabled(true);
    //
    //        break;
    //    case LINEAR_TYPE :
    //        ui->btn_linear->setChecked(true);
    //        ui->btn_RAxis->setChecked(false);
    //
    //        //240502 jylee Add rTheta
    //        ui->btn_low_RTheta_Calculator->setEnabled(false);
    //        ui->btn_up_RTheta_Calculator->setEnabled(false);
    //
    //        break;
    //    default :
    //        ui->btn_RAxis->setChecked(true);
    //        ui->btn_linear->setChecked(false);
    //
    //         //240502 jylee Add rTheta
    //        ui->btn_low_RTheta_Calculator->setEnabled(false);
    //        ui->btn_up_RTheta_Calculator->setEnabled(false);
    //
    //        break;
    //}
}

void job_test_station::updateHintType(int hinttype){

    //switch(hinttype){
    //    case HINT_RELATIVE_TYPE :
    //        ui->btn_hint_relative->setChecked(true);
    //        ui->btn_hint_linear->setChecked(false);
    //        break;
    //    case HINT_LINEAR_TYPE :
    //        ui->btn_hint_linear->setChecked(true);
    //        ui->btn_hint_relative->setChecked(false);
    //        break;
    //    default :
    //        ui->btn_hint_linear->setChecked(true);
    //        ui->btn_hint_relative->setChecked(false);
    //        break;
    //}
}

void job_test_station::updateView(){

    int size = axisList[0].size();

    //teaching data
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

    ///param1
    //setStationUse(stnprm.bUsed);    //2024_11_18_shha
    //ui->line_numslot->setText(paramToString(stnprm.numSlot));
    //ui->line_speed->setText(paramToString(stnprm.speed));
    //ui->line_pitch->setText(paramToString(stnprm.pitch));
    //ui->line_di->setText(paramToString(stnprm.doorIn));
    //
    ////param2
    //ui->line_upstr->setText(paramToString(stnprm.upStroke));
    //ui->line_downstr->setText(paramToString(stnprm.downStroke));
    //ui->line_upspeed->setText(paramToString(stnprm.upSpeed));
    //ui->line_downspeed->setText(paramToString(stnprm.downSpeed));
    //ui->line_do->setText(paramToString(stnprm.doorOut));
    //
    ////param3
    //ui->line_edge_idt->setText(paramToString(stnprm.EdgeIdt));
    //ui->line_ElevatorOffset->setText(paramToString(stnprm.ElevatorOffset));
    //ui->line_PlaceOffset->setText(paramToString(stnprm.PlaceOffset));
    //ui->line_GripDetectCheckTime->setText(paramToString(stnprm.GripDetectChkTime));
    //ui->line_WaferDetectCheckTime->setText(paramToString(stnprm.WaferDetectChkTime));
    //setPitchMotionEnable(stnprm.bPitchMotionEnable);
    //ui->lineEdit_PitchSensorDelayTime->setText(paramToString(stnprm.dPitchSensorDelayTime));
    //
    ////param4
    //ui->line_rtcdtc->setText(paramToString(stnprm.rtcDtc));
    //ui->line_rtcdegree->setText(paramToString(stnprm.rtcDegree));
    //setIntermediateEnable(stnprm.isIntermediateEnable);
    //ui->line_intermediateOffsetX->setText(paramToString(stnprm.intermediateOffsetX));
    //ui->line_intermediateOffsetY->setText(paramToString(stnprm.intermediateOffsetY));
    //
    ////param5
    //updateMotionType(stnprm.motion);
    //updateElbowType(stnprm.elbow);
    ////updateWristType(stnprm.wrist);
    //updateHintType(stnprm.hint);
    //ui->line_waitoffset->setText(paramToString(stnprm.waitoffset));
    //
    ////param6
    //setcolliFree1stEnable(stnprm.collisionFree1stEnbale);
    //ui->line_waitRearOffset_1st->setText(paramToString(stnprm.collisionFree1stOffset));
    //setcolliFree2ndEnable(stnprm.collisionFree2ndEnbale);
    //ui->line_waitRearOffset_2nd->setText(paramToString(stnprm.collisionFree2ndOffset));
    ////setAwcEnable(stnprm.isAwcEnable);
    //
    ////param7
    //setAwcSensorLocation((int)stnprm.sel_awc_sen);
    //ui->lineAwc_sen_channel->setText(paramToString(stnprm.awcSenChannel));
    //ui->lineAwcLim_Min_X->setText(paramToString(stnprm.awcLimMinX));
    //ui->lineAwcLim_Min_Y->setText(paramToString(stnprm.awcLimMinY));
    //ui->lineAwcLim_Max_X->setText(paramToString(stnprm.awcLimMaxX));
    //ui->lineAwcLim_Max_Y->setText(paramToString(stnprm.awcLimMaxY));
    //
    ////param8
    //setMappingUse(stnprm.bMappingUsed);//2024_11_18_shha
    //setMappingAlarmUse(stnprm.bMappingAlarmUsed);//2024_11_22_shha
    //ui->lineEdit_MappingSpeed->setText(paramToString(stnprm.fMappingSpeed));
    //ui->lineEdit_ThicknessOffset_1->setText(paramToString(stnprm.fThicknessOffset_1));
    //ui->lineEdit_ThicknessOffset_2->setText(paramToString(stnprm.fThicknessOffset_2));
    //ui->lineEdit_AreaOffsetDn->setText(paramToString(stnprm.fAreaOffsetDn));
    //ui->lineEdit_AreaOffsetUp->setText(paramToString(stnprm.fAreaOffsetUp));
    //ui->lineEdit_MapOffsetZDn->setText(paramToString(stnprm.fMapOffsetZDn));
    //ui->lineEdit_MapOffsetZUp->setText(paramToString(stnprm.fMapOffsetZUp));
    //
    ////param9
    //setMapSafeCount(stnprm.fMapSafeCount);
    //ui->lineEdit_MapDistDetect->setText(paramToString(stnprm.fMapDistDetect));
    //ui->lineEdit_MapSafe1_Dist->setText(paramToString(stnprm.fMapSafe1_Dist));
    //ui->lineEdit_MapSafe2_Dist->setText(paramToString(stnprm.fMapSafe2_Dist));
    //ui->lineEdit_MapWtoW_Min->setText(paramToString(stnprm.fMapWtoW_Min));
    //ui->lineEdit_MapWtoW_Max->setText(paramToString(stnprm.fMapWtoW_Max));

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

bool job_test_station::isChanged()
{

    int size = axisList[0].size();
    int stnNo = curStationNo - 1;

    if(stnNo < 0) stnNo = 0;


        //qDebug(">>>>> %s case %d >>>>>>>>>>>>>>>>", Q_FUNC_INFO, stnNo);



    for(int i=0; i<size; i++)
    {
        if(i < 3)
        {
            if((stnprm.trans_low.p[i] != oldParam[stnNo].trans_low.p[i]) && !isnan(stnprm.trans_low.p[i]))
            {
               return true;
            }

            if((stnprm.trans_up.p[i] != oldParam[stnNo].trans_up.p[i]) && !isnan(stnprm.trans_up.p[i]))
            {
               return true;
            }
        }
        else if(i < 6)
        {
            if((stnprm.trans_low.eu[i-3] != oldParam[stnNo].trans_low.eu[i-3]) && !isnan(stnprm.trans_low.eu[i-3]))
            {
               return true;
            }

            if((stnprm.trans_up.eu[i-3] != oldParam[stnNo].trans_up.eu[i-3]) && !isnan(stnprm.trans_up.eu[i-3]))
            {
               return true;
            }
        }

        if((stnprm.joint.joint[i] != oldParam[stnNo].joint.joint[i]) && !isnan(stnprm.joint.joint[i]))
        {
           return true;
        }
    }

    //2024-12-03 psy
    return m_pTabWidget->isChanged();

#if 0
    //param1
    if(stnprm.bUsed != oldParam[stnNo].bUsed)   return true;    //2024_11_18_shha
    if(stnprm.numSlot != oldParam[stnNo].numSlot) {
       return true;
    }
    if(stnprm.speed != oldParam[stnNo].speed) {
       return true;
    }
    if((stnprm.pitch != oldParam[stnNo].pitch) && !isnan(stnprm.pitch)) {
       return true;
    }
    if(stnprm.doorIn != oldParam[stnNo].doorIn) {
       return true;
    }

    //param2
    if((stnprm.upStroke != oldParam[stnNo].upStroke) && !isnan(stnprm.upStroke))
    {
       return true;
    }
    if((stnprm.downStroke != oldParam[stnNo].downStroke) && !isnan(stnprm.downStroke))
    {
       return true;
    }

    if((stnprm.upSpeed != oldParam[stnNo].upSpeed) && !isnan(stnprm.upSpeed))
    {
       return true;
    }

    if((stnprm.downSpeed != oldParam[stnNo].downSpeed) && !isnan(stnprm.downSpeed))
    {
       return true;
    }

    if(stnprm.doorOut != oldParam[stnNo].doorOut) {
       return true;
    }

    //param3
    if((stnprm.EdgeIdt != oldParam[stnNo].EdgeIdt) && !isnan(stnprm.EdgeIdt))
    {
       return true;
    }

    if((stnprm.ElevatorOffset != oldParam[stnNo].ElevatorOffset) && !isnan(stnprm.ElevatorOffset))
    {
       return true;
    }

    if((stnprm.PlaceOffset != oldParam[stnNo].PlaceOffset) && !isnan(stnprm.PlaceOffset))
    {
       return true;
    }

    if((stnprm.GripDetectChkTime != oldParam[stnNo].GripDetectChkTime) && !isnan(stnprm.GripDetectChkTime))
    {
       return true;
    }

    if((stnprm.WaferDetectChkTime != oldParam[stnNo].WaferDetectChkTime) && !isnan(stnprm.WaferDetectChkTime))
    {
       return true;
    }

    if(stnprm.bPitchMotionEnable != oldParam[stnNo].bPitchMotionEnable)
    {
       return true;
    }

    if((stnprm.dPitchSensorDelayTime != oldParam[stnNo].dPitchSensorDelayTime) && !isnan(stnprm.dPitchSensorDelayTime))
    {
       return true;
    }

    //param4
    if((stnprm.rtcDtc != oldParam[stnNo].rtcDtc) && !isnan(stnprm.rtcDtc))
    {
       return true;
    }

    if((stnprm.rtcDegree != oldParam[stnNo].rtcDegree) && !isnan(stnprm.rtcDegree))
    {
       return true;
    }

    if(stnprm.isIntermediateEnable != oldParam[stnNo].isIntermediateEnable)
    {
       return true;
    }

    if((stnprm.intermediateOffsetX != oldParam[stnNo].intermediateOffsetX) && !isnan(stnprm.intermediateOffsetX))
    {
       return true;
    }

    if((stnprm.intermediateOffsetY != oldParam[stnNo].intermediateOffsetY) && !isnan(stnprm.intermediateOffsetY))
    {
       return true;
    }

    //param5
    if((stnprm.motion != oldParam[stnNo].motion) && !isnan(stnprm.motion)) {
       return true;
    }
    if((stnprm.elbow != oldParam[stnNo].elbow) && !isnan(stnprm.elbow))    {
       return true;
    }
    if((stnprm.wrist != oldParam[stnNo].wrist) && !isnan(stnprm.wrist))    {
       return true;
    }
    if((stnprm.hint != oldParam[stnNo].hint) && !isnan(stnprm.hint))       {
       return true;
    }
    if((stnprm.waitoffset != oldParam[stnNo].waitoffset) && !isnan(stnprm.waitoffset)){
       return true;
    }

    //param6
    if((stnprm.collisionFree1stEnbale != oldParam[stnNo].collisionFree1stEnbale) && !isnan(stnprm.collisionFree1stEnbale))
    {
       return true;
    }

    if((stnprm.collisionFree1stOffset != oldParam[stnNo].collisionFree1stOffset) && !isnan(stnprm.collisionFree1stOffset))
    {
       return true;
    }

    if((stnprm.collisionFree2ndEnbale != oldParam[stnNo].collisionFree2ndEnbale) && !isnan(stnprm.collisionFree2ndEnbale))
    {
       return true;
    }

    if((stnprm.collisionFree2ndOffset != oldParam[stnNo].collisionFree2ndOffset) && !isnan(stnprm.collisionFree2ndOffset))
    {
       return true;
    }

    if(stnprm.isAwcEnable != oldParam[stnNo].isAwcEnable) {
       return true;
    }

    //param7
    if(stnprm.sel_awc_sen != oldParam[stnNo].sel_awc_sen) {
       return true;
    }
    if((stnprm.awcSenChannel != oldParam[stnNo].awcSenChannel)  && !isnan(stnprm.awcSenChannel))
    {
       return true;
    }

    if((stnprm.awcLimMinX != oldParam[stnNo].awcLimMinX) && !isnan(stnprm.awcLimMinX))
    {
       return true;
    }

    if((stnprm.awcLimMinY != oldParam[stnNo].awcLimMinY) && !isnan(stnprm.awcLimMinY))
    {
       return true;
    }

    if((stnprm.awcLimMaxX != oldParam[stnNo].awcLimMaxX) && !isnan(stnprm.awcLimMaxX))
    {
       return true;
    }

    if((stnprm.awcLimMaxY != oldParam[stnNo].awcLimMaxY) && !isnan(stnprm.awcLimMaxY))
    {
       return true;
    }

    //param8
    if(stnprm.bMappingUsed != oldParam[stnNo].bMappingUsed) return true; //2024_11_18_shha
    if( (stnprm.fMappingSpeed != oldParam[stnNo].fMappingSpeed) && !isnan(stnprm.fMappingSpeed))
    {
       return true;
    }

    if( (stnprm.fThicknessOffset != oldParam[stnNo].fThicknessOffset) && !isnan(stnprm.fThicknessOffset))
    {
       return true;
    }

    if( (stnprm.fWaferCenterAreaOffsetUp != oldParam[stnNo].fWaferCenterAreaOffsetUp) && !isnan(stnprm.fWaferCenterAreaOffsetUp))
    {
       return true;
    }

    if( (stnprm.fWaferCenterAreaOffsetDn != oldParam[stnNo].fWaferCenterAreaOffsetDn) && !isnan(stnprm.fWaferCenterAreaOffsetDn))
    {
       return true;
    }

    //param9
    if( (stnprm.fMapSafeCount != oldParam[stnNo].fMapSafeCount) && !isnan(stnprm.fMapSafeCount))
       return true;

    if( (stnprm.fMapDistDetect != oldParam[stnNo].fMapDistDetect) && !isnan(stnprm.fMapDistDetect))
    {
       return true;
    }

    if( (stnprm.fMapDistSafe1 != oldParam[stnNo].fMapDistSafe1) && !isnan(stnprm.fMapDistSafe1))
    {
       return true;
    }

    if( (stnprm.fMapDistSafe2 != oldParam[stnNo].fMapDistSafe2) && !isnan(stnprm.fMapDistSafe2))
    {
       return true;
    }

    if( (stnprm.fMapOffsetZUp != oldParam[stnNo].fMapOffsetZUp) && !isnan(stnprm.fMapOffsetZUp))
    {
       return true;
    }

    if( (stnprm.fMapOffsetZDn != oldParam[stnNo].fMapOffsetZDn) && !isnan(stnprm.fMapOffsetZDn))
    {
       return true;
    }

    //?
    if(stnprm.bMotionZ2StepEnable != oldParam[stnNo].bMotionZ2StepEnable)
    {
        return true;
    }
#endif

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

    if(numDlg.exec() == dlg_number::Accepted)
    {

        float value = numDlg.getFValue();

//        if(value < 0){
//            msg.msgInfo(MSG_FORBID, "critical",
//                                "Please enter the positive value!");
//            msg.exec();
//            return;
//        }

#if 0
        //edit param1
        if(edit == ui->line_numslot)
        {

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
        else if(edit == ui->line_speed)
        {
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
        else if(edit == ui->line_pitch)
        {
            stnprm.pitch = value;
        }
        else if(edit == ui->line_di)
        {
            if(value != (int)value){
                msg.msgInfo(MSG_FORBID, "critical",
                                "Please enter the intager");
                msg.exec();
                return;
            }

            stnprm.doorIn = value;
        }
        //edit param2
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
        //edit param3
        else if(edit == ui->line_edge_idt){
            stnprm.EdgeIdt = value;
        }
        else if(edit == ui->line_ElevatorOffset)
        {
            stnprm.ElevatorOffset = value;
        }
        else if(edit == ui->line_PlaceOffset)
        {
            stnprm.PlaceOffset = value;
        }
        else if(edit == ui->line_GripDetectCheckTime)
        {
            stnprm.GripDetectChkTime = value;
        }
        else if(edit == ui->line_WaferDetectCheckTime)
        {
            if((value < 0) || (value > 5000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Delay Time :(0 ~ 5000)");
                msg.exec();
                return;
            }
            stnprm.WaferDetectChkTime = value;
        }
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
        //edit param4
        else if(edit == ui->line_rtcdtc){
            stnprm.rtcDtc = value;
        }
        else if(edit == ui->line_rtcdegree){
            stnprm.rtcDegree = value;
        }
        else if(edit == ui->line_intermediateOffsetX){
            stnprm.intermediateOffsetX = value;
        }
        else if(edit == ui->line_intermediateOffsetY){
            stnprm.intermediateOffsetY = value;
        }
        //edit param5
        else if(edit == ui->line_waitoffset){
            stnprm.waitoffset = value;
        }
        //edit param6
        else if(edit == ui->line_waitRearOffset_1st){
            stnprm.collisionFree1stOffset = value;
        }
        else if(edit == ui->line_waitRearOffset_2nd){
            stnprm.collisionFree2ndOffset = value;
        }
        //edit param7
        else if(edit == ui->lineAwc_sen_channel)
        {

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
        //edit param8
        else if(edit == ui->lineEdit_MappingSpeed)
        {
            if(value < 0)
            {
                msg.msgInfo(MSG_FORBID, "critical","Mapping speed must be bigger than 0 ");
                msg.exec();
                return;
            }
            stnprm.fMappingSpeed = value;
        }
        else if(edit == ui->lineEdit_ThicknessOffset)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Thickness Offset :(0 ~ 1000)");
                msg.exec();
                return;
            }
            stnprm.fThicknessOffset = value;
        }
        else if(edit == ui->lineEdit_WaferCenterAreaOffsetUp)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Wafer Center Area Up Offset :(0 ~ 1000)");
                msg.exec();
                return;
            }
            stnprm.fWaferCenterAreaOffsetUp = value;
        }
        else if(edit == ui->lineEdit_WaferCenterAreaOffsetDn)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Wafer Center Area Down Offset :(0 ~ 1000)");
                msg.exec();
                return;
            }
            stnprm.fWaferCenterAreaOffsetDn = value;
        }   //end 2024_06_13_shha ATRA-SV param8
        //
        //2024_06_13_shha ATRA-SV param9
        else if(edit == ui->lineEdit_MapDistDetect)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Map Dist Detect :(0 ~ 100)");
                msg.exec();
                return;
            }
            stnprm.fMapDistDetect = value;
        }
        else if(edit == ui->lineEdit_MapDistSafe1)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Map Dist Safe1 :(0 ~ 100)");
                msg.exec();
                return;
            }
            stnprm.fMapDistSafe1 = value;
        }
        else if(edit == ui->lineEdit_MapDistSafe2)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Map Dist Safe2 :(0 ~ 100)");
                msg.exec();
                return;
            }
            stnprm.fMapDistSafe2 = value;
        }
        else if(edit == ui->lineEdit_MapOffsetZUp)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Map Offset Z Up :(0 ~ 1000)");
                msg.exec();
                return;
            }
            stnprm.fMapOffsetZUp = value;
        }
        else if(edit == ui->lineEdit_MapOffsetZDn)
        {
            if((value < 0) || (value > 1000))
            {
                msg.msgInfo(MSG_FORBID, "critical","Map Offset Z Down :(0 ~ 1000)");
                msg.exec();
                return;
            }
            stnprm.fMapOffsetZDn = value;
        }//end 2024_06_13_shha ATRA-SV param9
#endif
        //240502 jylee Add rTheta
        if( (edit == ui->line_low_dx_RTheta) || (edit == ui->line_low_dy_RTheta) || (edit == ui->line_up_dx_RTheta) || (edit == ui->line_up_dy_RTheta) ||
                    (edit == ui->line_low_Aligner_dx) || (edit == ui->line_low_Aligner_dy) || (edit == ui->line_up_Aligner_dx) || (edit == ui->line_up_Aligner_dy) )
         {
             //R-Theta Calculator
             if((fabs(value) <= 5) )
             {
                 edit->setText(paramToString(value));
             }
             else
             {
                 msg.msgInfo(MSG_FORBID,"critical",tr("Invalid value\nOR the value is so big."));
                 msg.exec();
                 return;
             }
         }

        updateView();
    }
}

void job_test_station::onClearStn()
{
    //teaching data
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

    m_pTabWidget->clearTable();

#if 0
    //param6
    stnprm.collisionFree1stEnbale = false;
    stnprm.collisionFree1stOffset = 0.0;
    stnprm.collisionFree2ndEnbale = false;
    stnprm.collisionFree2ndOffset = 0.0;
    stnprm.isAwcEnable = false;

    //param7
    stnprm.sel_awc_sen = SEL_NONE;
    stnprm.awcSenChannel = 0.0f;
    stnprm.awcLimMinX = 0.0;
    stnprm.awcLimMinY = 0.0;
    stnprm.awcLimMaxX = 0.0;
    stnprm.awcLimMaxY = 0.0;
    stnprm.bMotionZ2StepEnable = false; //????

    //init param8
    stnprm.bMappingUsed = false;//2024_11_18_shha
    stnprm.fMappingSpeed = 0;
    stnprm.fThicknessOffset = 0;
    stnprm.fWaferCenterAreaOffsetUp=0;
    stnprm.fWaferCenterAreaOffsetDn=0;

    //param9
    stnprm.fMapSafeCount = 0.0;
    stnprm.fMapDistDetect = 0.0;
    stnprm.fMapDistSafe1 = 0.0;
    stnprm.fMapDistSafe2 = 0.0;
    stnprm.fMapOffsetZUp = 0.0;
    stnprm.fMapOffsetZDn = 0.0;
#endif

    updateView();
}

//2024_06_13_Shha ATRA-SV param9
void job_test_station::setMapSafeCount(int count)
{
    //bool check1=false, check2=false;
    //QString on1="OFF", on2="OFF";
    //
    //switch (count)
    //{
    //    case 1: check1=true; on1 = "ON";    break;
    //    case 2: check1=true; on1 = "ON";
    //            check2=true; on2 = "ON";   break;
    //}
    //
    //ui->btn_MapSafeCount_1->setText(on1);
    //ui->btn_MapSafeCount_2->setText(on2);
    //ui->btn_MapSafeCount_1->setChecked(check1);
    //ui->btn_MapSafeCount_2->setChecked(check2);
}

//240502 jylee Add rTheta
cn_trans job_test_station::dxdyRthetaconvert(const cn_trans inputTrans, bool &isErr){

    float cvtTheta = 0;
    float inputTheta = 0;

    cn_trans cvt_Trans = inputTrans;
    cvt_Trans = inputTrans;


    //calculate trans_T using x,y
    cvtTheta = xyToDegreeT(inputTrans.p[0],inputTrans.p[1]);
    inputTheta = inputTrans.eu[0];

    if(fabs(fmod(cvtTheta+360,360)-fmod(inputTheta+360,360)) > 0.1)
    {
        isErr = true;
        cvt_Trans.eu[0] = cvtTheta;
    }
    else
    {
        isErr = false;
        cvt_Trans.eu[0] = cvtTheta;
    }

    return cvt_Trans;
}
void job_test_station::setAwcSensorLocation(int location)
{
    //if(location==SEL_BOTH)
    //{
    //    ui->btn_awc_sensor_none->setChecked(false);
    //    ui->btn_awc_sensor_left->setChecked(false);
    //    ui->btn_awc_sensor_right->setChecked(false);
    //    ui->btn_awc_sensor_both->setChecked(true);
    //}
    //else if(location==SEL_LEFT)
    //{
    //    ui->btn_awc_sensor_none->setChecked(false);
    //    ui->btn_awc_sensor_left->setChecked(true);
    //    ui->btn_awc_sensor_right->setChecked(false);
    //    ui->btn_awc_sensor_both->setChecked(false);
    //}
    //else if(location==SEL_RIGHT)
    //{
    //    ui->btn_awc_sensor_none->setChecked(false);
    //    ui->btn_awc_sensor_left->setChecked(false);
    //    ui->btn_awc_sensor_right->setChecked(true);
    //    ui->btn_awc_sensor_both->setChecked(false);
    //}
    //else//NONE (stnprm.sel_awc_sen==SEL_BOTH)
    //{
    //    ui->btn_awc_sensor_none->setChecked(true);
    //    ui->btn_awc_sensor_both->setChecked(false);
    //    ui->btn_awc_sensor_left->setChecked(false);
    //    ui->btn_awc_sensor_right->setChecked(false);
    //}
}

//2024_11_18_Shha param8
void job_test_station::setMappingUse(bool isEnable)
{
    //ui->btn_MappingUse->setChecked(isEnable);
    //
    //
    //if(isEnable)
    //    ui->btn_MappingUse->setText("Mapping ON");
    //else
    //    ui->btn_MappingUse->setText("Mapping OFF");

}

//2024_11_22_Shha param8
void job_test_station::setMappingAlarmUse(bool isEnable)
{
    //ui->btn_MappingAlarmUse->setChecked(isEnable);
    //
    //if(isEnable)
    //    ui->btn_MappingAlarmUse->setText("Alarm ON");
    //else
    //    ui->btn_MappingAlarmUse->setText("Alarm OFF");

}

void job_test_station::showPageBtn(bool bShow)
{
    if(bShow)
    {
        ui->btn_page_up->show();
        ui->btn_page_down->show();
    }
    else
    {
        ui->btn_page_up->hide();
        ui->btn_page_down->hide();
    }
}

void job_test_station::showTab(bool bShow)
{
    if(bShow)
    {
        m_pTabWidget->Move(10, 410);
        if(m_bShowPageBtn)
            showPageBtn(false);
    }
    else
    {
        m_pTabWidget->Move(10, 70);
        if(m_bShowPageBtn)
            showPageBtn(true);
    }
}

//240502 jylee Add rTheta
float job_test_station::xyToDegreeT(float x, float y)
{
    float degreeT;

    degreeT = atan2(y, x);
    degreeT = (degreeT*RTOD)-90;
    degreeT = fmod(degreeT+180+360,360);
    if(degreeT < 0){
        degreeT + 360;
    }
    degreeT = degreeT - 180;
    return degreeT;
}
