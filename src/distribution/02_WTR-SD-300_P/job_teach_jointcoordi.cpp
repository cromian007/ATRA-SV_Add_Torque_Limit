#include "job_teach_jointcoordi.h"
#include "ui_job_teach_jointcoordi.h"

#include "dlg_number.h"
#include "mainwindow.h"
#include "dlg_messagebox.h"
#include "dtphkeyfunction.h"

#include <QDebug>
#include <QMap>

job_teach_jointcoordi* job_teach_jointcoordi::m_pInstance = NULL;

job_teach_jointcoordi* job_teach_jointcoordi::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_teach_jointcoordi();
    }
    return m_pInstance;
}

job_teach_jointcoordi::job_teach_jointcoordi(QWidget *parent) : QWidget(parent),
        ui(new Ui::job_teach_jointcoordi),
        system(SystemStatus::getInstance()),
        axis(SetupJogAxis::getInstance()){
    ui->setupUi(this);
    connect(axis, SIGNAL(axisUpdate()), this, SLOT(initAxis()));

    ui->pushButton_job_jointcoordi_inch_jog_mode->setText("INCH JOG OFF");
    ui->pushButton_job_jointcoordi_errorReset->setText("ERROR\nRESET");
    ui->btn_hint->setText("Relative");
    nrobo->MA_setHint(0,(float)HINT_MODE1);

    connect(ui->pushButton_job_jointcoordi_low, SIGNAL(clicked()),
            this, SLOT(speed()));
    connect(ui->pushButton_job_jointcoordi_mid, SIGNAL(clicked()),
            this, SLOT(speed()));
    connect(ui->pushButton_job_jointcoordi_high, SIGNAL(clicked()),
            this, SLOT(speed()));

    connect(ui->btn_hint,SIGNAL(clicked()),
            this,SLOT(shiftHint()));

    connect(ui->btn_inching_edit_angle, SIGNAL(clicked()),
            this, SLOT(inchingEdit()));
    connect(ui->btn_inching_linear, SIGNAL(clicked()),
            this, SLOT(inchingEdit()));

    curSetting.armsel = LOWER_ARM;
    curSetting.hintsel = HINT_MODE0;

    updateMotionSetting(curSetting);

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(UpdateStatus()));
}

job_teach_jointcoordi::~job_teach_jointcoordi(){
    delete ui;
}

void job_teach_jointcoordi::showEvent(QShowEvent *){
    m_timer->start(200);
}

void job_teach_jointcoordi::hideEvent(QHideEvent *){
    m_timer->stop();
}

void job_teach_jointcoordi::initAxis(){
    connect(system, SIGNAL(coordinateChanged(CNR_TEACH_COORDINATE)),
            this, SLOT(updateAxis(CNR_TEACH_COORDINATE)));

    updateAxis(system->getCoordinate());
}

void job_teach_jointcoordi::updateAxis(const CNR_TEACH_COORDINATE &coordinate){
    foreach(JOGWIDGET_SET jogSet, jogSetMap.values()){
        jogSet.name->close();
        jogSet.edit->close();
        jogSet.unit->close();
        jogSet.btn[0]->close();
        jogSet.btn[1]->close();
    }

    jogSetMap.clear();

    QList<AXIS_INFO> infos;

    switch(coordinate){
        case CNR_TC_JOINT:
            infos = axis->getAxisList(0);
            break;

        default:
            infos = axis->getAxisList(1);
    }

    int gap = 3;
    int numSet = infos.size();
    int setHeight = (ui->frame_axislab->height() - (gap * (numSet - 1))) / numSet;

    foreach(AXIS_INFO info, infos){
        JOGWIDGET_SET jogSet;

        jogSet.name = new QLabel(info.name, ui->frame_axislab);
        jogSet.edit = new QLineEdit(ui->frame_lcd);
        jogSet.unit = new QLabel(info.unit, ui->frame_lab_unit);
        jogSet.btn[0] = new QPushButton(tr("%1-").arg(info.name), ui->frame_btn_minus);
        jogSet.btn[1] = new QPushButton(tr("%1+").arg(info.name), ui->frame_btn_plus);

        jogSet.name->setAlignment(Qt::AlignCenter);
        jogSet.edit->setAlignment(Qt::AlignRight);
        jogSet.edit->setFocusPolicy(Qt::NoFocus);

        connect(jogSet.btn[0], SIGNAL(pressed()), this, SLOT(onJogPressed()));
        connect(jogSet.btn[0], SIGNAL(released()), this, SLOT(onJogReleased()));
        connect(jogSet.btn[1], SIGNAL(pressed()), this, SLOT(onJogPressed()));
        connect(jogSet.btn[1], SIGNAL(released()), this, SLOT(onJogReleased()));

        int yPos = (setHeight + gap) * (info.pos - 1);

        jogSet.name->setGeometry(0, yPos, ui->frame_axislab->width(), setHeight);
        jogSet.edit->setGeometry(0, yPos, ui->frame_lcd->width(), setHeight);
        jogSet.unit->setGeometry(0, yPos, ui->frame_lab_unit->width(), setHeight);
        jogSet.btn[0]->setGeometry(0, yPos, ui->frame_btn_minus->width(), setHeight);
        jogSet.btn[1]->setGeometry(0, yPos, ui->frame_btn_plus->width(), setHeight);

        jogSet.name->show();
        jogSet.edit->show();
        jogSet.unit->show();
        jogSet.btn[0]->show();
        jogSet.btn[1]->show();

        jogSetMap.insert(info.id, jogSet);
    }
}

void job_teach_jointcoordi::onJogPressed(){
    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    unsigned int jogValue[2] = {0x0000,0x0000};
    unsigned int jogKey = 0;

    if(btn != 0){
        foreach(JOGWIDGET_SET jogSet, jogSetMap.values()){
            if(btn == jogSet.btn[0]){

                jogKey = jogSetMap.key(jogSet);

                jogValue[0] = 0x0000;
                jogValue[1] = 0x0001 << (jogKey - 1);

#if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
                if ( (jogKey == 4) || (jogKey == 5) )
                {
                    jogValue[1] = 0x0001 << (4 - 1) | 0x0001 << (5 - 1) ;
                }
#endif
                nrobo->setJogOn(jogValue[0], jogValue[1]);

                return;
            }
            else if(btn == jogSet.btn[1]){

                jogKey = jogSetMap.key(jogSet);

                jogValue[0] = 0x0001 << (jogKey - 1);
                jogValue[1] = 0x0000;

#if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
                if ( (jogKey == 4) || (jogKey == 5) )
                {
                    jogValue[0] = 0x0001 << (4 - 1) | 0x0001 << (5 - 1) ;
                }
#endif
                nrobo->setJogOn(jogValue[0], jogValue[1]);


                return;
            }
        }
    }
}

void job_teach_jointcoordi::onJogReleased(){
    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    unsigned int jogValue[2] = {0x0000,0x0000};
    unsigned int jogKey = 0;

    if(btn != 0){
        foreach(JOGWIDGET_SET jogSet, jogSetMap.values()){
            if(btn == jogSet.btn[0]){

                jogKey = jogSetMap.key(jogSet);

                jogValue[0] = 0x0000;
                jogValue[1] = 0x0001 << (jogKey - 1);

#if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
                if ( (jogKey == 4) || (jogKey == 5) )
                {
                    jogValue[1] = 0x0001 << (4 - 1) | 0x0001 << (5 - 1) ;
                }
#endif
                nrobo->setJogOff(jogValue[0], jogValue[1]);

                return;
            }
            else if(btn == jogSet.btn[1]){

                jogKey = jogSetMap.key(jogSet);

                jogValue[0] = 0x0001 << (jogKey - 1);
                jogValue[1] = 0x0000;

#if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
                if ( (jogKey == 4) || (jogKey == 5) )
                {
                    jogValue[0] = 0x0001 << (4 - 1) | 0x0001 << (5 - 1) ;
                }
#endif
                nrobo->setJogOff(jogValue[0], jogValue[1]);

                return;
            }
        }
    }
}

void job_teach_jointcoordi::UpdateStatus(){

    CNR_TEACH_COORDINATE coordi = system->getCoordinate();
    int speed = nrobo->getTeachSpeed();
    float angleStep;
    float LinearStep;
    int cur_jog_master;
    float cur_jog_hint;
    float cur_prog_master;
    QString str;
    QString valname = VAL_MOTION_CURRENTARM;
    cn_variant val;

    nrobo->getInchingStepAngular(speed, angleStep);
    nrobo->getInchingStep(speed, LinearStep);
    ui->lin_inchjoint->setText(QString::number(angleStep));
    ui->lin_inchtrans->setText(QString::number(LinearStep));

    //inching button activation
    if(nrobo->isTPInching()){
        ui->pushButton_job_jointcoordi_inch_jog_mode->setChecked(true);
        ui->pushButton_job_jointcoordi_inch_jog_mode->setText("INCHING\nJOG\nON");
    }
    else{
        ui->pushButton_job_jointcoordi_inch_jog_mode->setChecked(false);
        ui->pushButton_job_jointcoordi_inch_jog_mode->setText("INCHING\nJOG\nOFF");
    }

    // show current Hint

    if((system->getMode() == TEACH_MANUAL)){

        ui->btn_hint->setEnabled(true);

        nrobo->MA_getHint(0, cur_jog_hint);

        if(cur_jog_hint == (float)HINT_MODE1){
            ui->btn_hint->setText("Relative");
        }
        else if (cur_jog_hint == (float)HINT_MODE4){
            ui->btn_hint->setText("Linear");
        }
        else{
            ui->btn_hint->setText("Relative");
            nrobo->MA_setHint(0,(float)HINT_MODE1);
        }
    }
    else{
        ui->btn_hint->setEnabled(false);
    }

    // show current master Arm

    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valname,&val)){

        cur_prog_master = val.val.f32;
        nrobo->MA_getMasterArm(cur_jog_master);

        if(cur_jog_master == (int)LOWER_ARM){
            nrobo->MA_getMasterArm(cur_jog_master);
            ((float)cur_jog_master == cur_prog_master) ? ui->label_masterarm->setText("LOWER") : ui->label_masterarm->setText("LOWER*");
        }
        else if(cur_jog_master == (int)UPPER_ARM){
            nrobo->MA_getMasterArm(cur_jog_master);
            ((float)cur_jog_master == cur_prog_master) ? ui->label_masterarm->setText("UPPER") : ui->label_masterarm->setText("UPPER*");
        }
        else{
            ui->label_masterarm->setText("UNKNOWN");
        }

        nrobo->MA_setMasterArm((int)cur_prog_master);

        #ifdef DEF_TYPE_LIB
//            nrobo->setEnabled(true);
        #else
            nrobo->setEnabledOn(true);
        #endif
    }

    //speed status
    switch (speed) {
        case 0:
            ui->pushButton_job_jointcoordi_low->setChecked(true);
            ui->pushButton_job_jointcoordi_mid->setChecked(false);
            ui->pushButton_job_jointcoordi_high->setChecked(false);
            break;

        case 1:
            ui->pushButton_job_jointcoordi_low->setChecked(false);
            ui->pushButton_job_jointcoordi_mid->setChecked(true);
            ui->pushButton_job_jointcoordi_high->setChecked(false);
            break;

        case 2:
            ui->pushButton_job_jointcoordi_low->setChecked(false);
            ui->pushButton_job_jointcoordi_mid->setChecked(false);
            ui->pushButton_job_jointcoordi_high->setChecked(true);
            break;

        default:
            ui->pushButton_job_jointcoordi_low->setChecked(true);
            ui->pushButton_job_jointcoordi_mid->setChecked(false);
            ui->pushButton_job_jointcoordi_high->setChecked(false);
            break;
    }

    // show current position

    float* joint;

    switch(coordi){
        case CNR_TC_JOINT:
            joint = nrobo->getCurJoint();
            ui->pushButton_job_jointcoordi_coordinate->setText(tr("JOINT"));
            break;

        case CNR_TC_BASE:
            joint = nrobo->getCurTrans();
            ui->pushButton_job_jointcoordi_coordinate->setText(tr("BASE"));
            break;

        case CNR_TC_TOOL:
            joint = nrobo->getCurTrans();
            ui->pushButton_job_jointcoordi_coordinate->setText(tr("TOOL"));
            break;

        case CNR_TC_USER:
            joint = nrobo->getCurUC();
            ui->pushButton_job_jointcoordi_coordinate->setText(tr("USER"));
            break;

        default:
            return;
    }

    foreach(JOGWIDGET_SET jogSet, jogSetMap.values()){
        int i = jogSetMap.key(jogSet) - 1;
        switch(coordi){

            case CNR_TC_BASE:
            case CNR_TC_TOOL:
                switch(i){
                    case 5:
                        i = 3;
                        break;

                    default:    ;
                }
                break;

            default:    ;
        }

        str.sprintf("%.3f", joint[i]);
        jogSet.edit->setText(str);
    }
}

void job_teach_jointcoordi::speed(){
    int speed;

    if(sender() == ui->pushButton_job_jointcoordi_low){
        speed = 0;
    }
    else if(sender() == ui->pushButton_job_jointcoordi_mid){
        speed = 1;
    }
    else if(sender() == ui->pushButton_job_jointcoordi_high){
        speed = 2;
    }
    else{
        return;
    }

    nrobo->setTeachSpeed(speed);
}

void job_teach_jointcoordi::on_pushButton_job_jointcoordi_coordinate_clicked(){

    dlg_messagebox msg;

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Manual Mode!");
        msg.exec();
        return;
    }

    int coord = nrobo->getCoordinate();

    bool useUserCoord = false;
    nrobo->getUseUserCoordFlag(&useUserCoord);

    if(useUserCoord){
        if(coord == 0) coord = 3;
        else coord = 0;
    }
    else{
          // 19.06.26 Mun revision
//        coord++;
//        if(coord >= 3) coord = 0;
        if(coord == 0) coord = 2;
        else coord = 0;
    }

    nrobo->setCoordinate(coord);
}

void job_teach_jointcoordi::on_pushButton_job_jointcoordi_inch_jog_mode_clicked(){

    dlg_messagebox msg;

    if(!system->isServo()){
        msg.msgInfo(MSG_FORBID,"critical","Servo is turned off..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Manual Mode!");
        msg.exec();
        return;
    }

    if(ui->pushButton_job_jointcoordi_inch_jog_mode->isChecked())
        nrobo->setInchingOn(true);
    else
        nrobo->setInchingOn(false);

}

void job_teach_jointcoordi::inchingEdit(){

    dlg_messagebox msg;
    dlg_number dlg;
    float inchingStep;
    int speed = nrobo->getTeachSpeed();

    dlg.move(MainWindow::getInstance()->
                 mapToGlobal(QPoint(110,115)));

    if(dlg.exec() == dlg_messagebox::Accepted){
        inchingStep = dlg.getFValue();

        if(sender() == ui->btn_inching_edit_angle){
            if((-INCHING_DEG_LIMIT <= inchingStep) && (inchingStep <= INCHING_DEG_LIMIT))
            {
                nrobo->setInchingStepAngular(speed,inchingStep);
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Out of inching deg range :\n-%1~%1").arg(INCHING_DEG_LIMIT));
                msg.exec();
                return;
            }
        }
        else{
            if((-INCHING_MM_LIMIT <= inchingStep)&&(inchingStep <= INCHING_MM_LIMIT))
            {
                nrobo->setInchingStep(speed,inchingStep);
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Out of inching mm range :\n-%1~%1").arg(INCHING_MM_LIMIT));
                msg.exec();
                return;
            }
        }
    }
    else return;
}

void job_teach_jointcoordi::armselSettingChange(){
    dlg_arm_select dlg;
    QWidget* widget = qobject_cast<QWidget*>(sender());

    dlg.setModal(true);
    dlg.autoPosition(widget);
    dlg.valueSetting(curSetting);

    if(dlg.exec() == QDialog::Accepted){
        curSetting = dlg.getVlue();
        updateMotionSetting(curSetting);
    }
}

void job_teach_jointcoordi::shiftHint(){

    dlg_messagebox msg;
    QElapsedTimer timer;
    float pre_jog_hint;
    float cur_jog_hint;
    int goal_jog_hint;
    int ms_timeout = 10000;

    timer.start();

    nrobo->MA_getHint(0, pre_jog_hint);

    nrobo->setEnabled(false);

    if(pre_jog_hint == (float)HINT_MODE1){
#if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
        goal_jog_hint = HINT_MODE1;
        nrobo->MA_setHint(0,(float)HINT_MODE1);
#else
        goal_jog_hint = HINT_MODE4;
        nrobo->MA_setHint(0,(float)HINT_MODE4);
#endif
    }
    else{
        goal_jog_hint = HINT_MODE1;
        nrobo->MA_setHint(0,(float)HINT_MODE1);
    }

    nrobo->MA_getHint(0, cur_jog_hint);

    while ((!timer.hasExpired(ms_timeout))){
        nrobo->MA_setHint(0,goal_jog_hint);
        nrobo->MA_getHint(0,cur_jog_hint);

        if((float)goal_jog_hint == (float)cur_jog_hint){
            break;
        }
    }
    nrobo->setEnabled(true);

    if(timer.hasExpired(ms_timeout)){
        msg.msgInfo(MSG_INFORM, "JOG SETTING ERROR", "Time Out Error");
        msg.exec();
    }

//    if(pre_jog_hint == (float)HINT_MODE1){
//        goal_jog_hint = (float)HINT_MODE4;
//        nrobo->MA_setHint(0,goal_jog_hint);
//    }
//    else if (pre_jog_hint == (float)HINT_MODE4){
//        goal_jog_hint = (float)HINT_MODE1;
//        nrobo->MA_setHint(0,goal_jog_hint);
//    }
//    else{
//        goal_jog_hint = (float)HINT_MODE4;
//        nrobo->MA_setHint(0,goal_jog_hint);
//    }

//    nrobo->MA_getHint(0, cur_jog_hint);
//    if(goal_jog_hint != cur_jog_hint)
//    {
//        dlg_messagebox msg;
//        msg.msgInfo(MSG_INFORM, "JOG SETTING METHOD", "Please Switch to Manual Mode and \n turn off Deadman Switch for jog setting!");
//        msg.exec();
//        nrobo->MA_setHint(0,goal_jog_hint);
//        nrobo->MA_getHint(0,cur_jog_hint);
//    }

//    nrobo->setEnabled(true);
}

void job_teach_jointcoordi::updateMotionSetting(ARM_HINT_SELECT set){

//    switch(set.armsel){
//        case UPPER_ARM :
//            nrobo->MA_setMasterArm(1);
//        break;
//        case LOWER_ARM :
//            nrobo->MA_setMasterArm(0);
//        break;
//        default :
//            nrobo->MA_setMasterArm(0);
//        break;
//    }

//    switch(set.hintsel){
//        case HINT_MODE0 :
//            nrobo->MA_setHint(0,(float)HINT_MODE0);
//        break;
//        case HINT_MODE1 :
//            nrobo->MA_setHint(0,(float)HINT_MODE1);
//        break;
//        case HINT_MODE2 :
//            nrobo->MA_setHint(0,(float)HINT_MODE2);
//        break;
//        case HINT_MODE3 :
//            nrobo->MA_setHint(0,(float)HINT_MODE3);
//        break;
//        case HINT_MODE4 :
//            nrobo->MA_setHint(0,(float)HINT_MODE4);
//        break;
//        default :
//            nrobo->MA_setHint(0,(float)HINT_MODE0);
//        break;
//    }

//    QString qscurSet = QString("Master : %1\n Hint : %2").arg(set.armsel).arg(set.hintsel);

//    ui->pushButton_job_jointcoordi_master->setText(qscurSet);
}
