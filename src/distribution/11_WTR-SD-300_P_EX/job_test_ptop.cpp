#include "job_test_ptop.h"
#include "ui_job_test_ptop.h"
#include "dlg_number.h"
#include "mainwindow.h"
#include "dlg_messagebox.h"
#include "define_default.h"

#include <QDebug>
#include <QMessageBox>
#include <QLineEdit>
#include <math.h>

job_test_ptop* job_test_ptop::m_pInstance = NULL;

job_test_ptop* job_test_ptop::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_test_ptop();
    }
    return m_pInstance;   

}

job_test_ptop::job_test_ptop(QWidget *parent) :
        QWidget(parent),
        ui(new Ui::job_test_ptop),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    connect(system, SIGNAL(robotConfigLoaded(bool)),
            this, SLOT(initAxis(bool)));

    ui->btn_stop->setIcon(QIcon(":/icon/resource/stop.png"));
    ui->btn_start_n_pause->setIcon(QIcon(":/icon/resource/play.png"));

    ui->btn_stop->setIconSize(QSize(25, 25));
    ui->btn_start_n_pause->setIconSize(QSize(25, 25));

    ui->label_num_of_run_->setText("Number\nof Runs");
    ui->btn_getcurloca_from->setText("GET Pt1\nCur.Loca");
    ui->btn_getcurloca_to->setText("GET Pt2\nCur.Loca");

    ui->lin_exec->setText("0");
    ui->lin_cycle->setText("1");
    ui->btn_coordi->setText("JOINT");

    connect(ui->pushButton_edit_delay,SIGNAL(clicked()),
            this,SLOT(EditAxisNParam()));
    connect(ui->pushButton_edit_cycle,SIGNAL(clicked()),
            this,SLOT(EditAxisNParam()));

    connect(ui->btn_getcurloca_from,SIGNAL(clicked()),
            this,SLOT(getCurLoca()));
    connect(ui->btn_getcurloca_to,SIGNAL(clicked()),
            this,SLOT(getCurLoca()));

    connect(ui->btn_coordi,SIGNAL(clicked()),
            this,SLOT(coordiChange()));

    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                this, SLOT(updateStatus(MACRO_STATUS)));

    m_timer = new QTimer(this); //Timer
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimer()));

}


job_test_ptop::~job_test_ptop(){
    delete ui;
}

void job_test_ptop::showEvent(QShowEvent *){
    m_timer->start(200);
}

void job_test_ptop::hideEvent(QHideEvent *){
    m_timer->stop();
}

//====================================================================

void job_test_ptop::add(QString Name)
{
    ClickableLineEdit* linEdt_from = new ClickableLineEdit(ui->frame_lcd_from);
    ClickableLineEdit* linEdt_to = new ClickableLineEdit(ui->frame_lcd_to);
    QLineEdit* linEdt_cur = new QLineEdit(ui->frame_lcd_cur);

    QLabel* lab = new QLabel(Name);

    lab->setParent(ui->frame_btn);

    linEdt_from->setAlignment(Qt::AlignRight);
    linEdt_to->setAlignment(Qt::AlignRight);
    linEdt_cur->setAlignment(Qt::AlignRight);

    linEdt_cur->setFocusPolicy(Qt::NoFocus);
    linEdt_from->setFocusPolicy(Qt::NoFocus);
    linEdt_to->setFocusPolicy(Qt::NoFocus);

    connect(linEdt_from,SIGNAL(clicked()),
            this,SLOT(EditAxisNParam()));
    connect(linEdt_to,SIGNAL(clicked()),
            this,SLOT(EditAxisNParam()));

    lab->show();
    linEdt_from->show();
    linEdt_to->show();
    linEdt_cur->show();

    LstLabs.append(lab);
    LstLin_from.append(linEdt_from);
    LstLin_to.append(linEdt_to);
    LstLin_cur.append(linEdt_cur);
}


void job_test_ptop::align(int gap)
{
    QFrame* frame_btn = ui->frame_btn;
    QFrame* frame_lcd_from = ui->frame_lcd_from;
    QFrame* frame_lcd_to = ui->frame_lcd_to;

    int btn_NO = LstLabs.size();
    int lcd_from_NO = LstLin_from.size();
    int lcd_to_NO = LstLin_to.size();

    int width_btn = frame_btn->geometry().width() - (gap * 2);
    int width_lcdn_f = frame_lcd_from->geometry().width() - (gap * 2);
    int width_lcdn_t = frame_lcd_to->geometry().width() - (gap * 2);

    int height_btn = (frame_btn->geometry().height() - (gap * (btn_NO + 1))) / btn_NO;
    int height_lcdn_f = (frame_lcd_from->geometry().height() - (gap * (lcd_from_NO + 1))) / lcd_from_NO;
    int height_lcdn_t = (frame_lcd_to->geometry().height() - (gap * (lcd_to_NO + 1))) / lcd_to_NO;


    for(int i=0; i<btn_NO; i++)
    {
        LstLabs[i]->setGeometry(QRect(gap,
                                    gap + ((height_btn + gap) * i),
                                    width_btn, height_btn));    }

    for(int i=0; i<lcd_from_NO; i++)
    {
        LstLin_from[i]->setGeometry(QRect(gap,
                                    gap + ((height_lcdn_f + gap) * i),
                                    width_lcdn_f, height_lcdn_f));
    }

    for(int i=0; i<lcd_to_NO; i++)
    {
        LstLin_to[i]->setGeometry(QRect(gap,
                                    gap + ((height_lcdn_t + gap) * i),
                                    width_lcdn_t, height_lcdn_t));
    }

    for(int i=0; i<lcd_to_NO; i++)
    {
        LstLin_cur[i]->setGeometry(QRect(gap,
                                    gap + ((height_lcdn_t + gap) * i),
                                    width_lcdn_t, height_lcdn_t));
    }
}



void job_test_ptop::updateStatus(const MACRO_STATUS &macro){

    switch (macro) {
    case MACRO_READY:
        ui->btn_start_n_pause->setIcon(QIcon(":/icon/resource/play.png"));
        ui->btn_start_n_pause->setIconSize(QSize(25, 25));

        foreach (QObject* obj, this->children()) {
            if(QPushButton* btn = qobject_cast<QPushButton*>(obj))
            {
                btn->setEnabled(true);
            }
        }
        break;
    case MACRO_RUNNING:
        ui->btn_start_n_pause->setIcon(QIcon(":/icon/resource/pause.png"));
        ui->btn_start_n_pause->setIconSize(QSize(25, 25));

        foreach (QObject* obj, this->children()) {

            if(QPushButton* btn = qobject_cast<QPushButton*>(obj))
            {
                if(btn == ui->btn_start_n_pause)
                    btn->setEnabled(true);
                else if(btn == ui->btn_stop)
                    btn->setEnabled(true);
                else
                    btn->setEnabled(false);
            }
        }
        break;
    case MACRO_PAUSE:
        ui->btn_start_n_pause->setIcon(QIcon(":/icon/resource/play.png"));
        ui->btn_start_n_pause->setIconSize(QSize(25, 25));

        foreach (QObject* obj, this->children()){
            if(QPushButton* btn = qobject_cast<QPushButton*>(obj))
            {
                if(btn == ui->btn_start_n_pause)
                    btn->setEnabled(true);
                else if(btn == ui->btn_stop)
                    btn->setEnabled(true);
                else
                    btn->setEnabled(false);
            }
        }
        break;
    default:
        break;
    }
}

//====================================================================

void job_test_ptop::initAxis(const bool &isRobotConf){
    if(isRobotConf){
        cn_variant value;
        QString str;

        Edit = 0; //which option edit?
        Axis = 0; //which axis edit?

        cycle = 0;
        speed = 0;
        delay = 0;

        chg = 0; //Ischange setting?
        axisNum = system->getNumAxis();

        QStringList axisNames = system->getRobotConf()[DEF_CONF_AXISNAMES];

        for(int i=axisNames.size(); i<axisNum; i++){
            axisNames.append(tr("A_%1").arg(i));
        }

        for(int i=0; i<axisNum; i++){
            add(axisNames[i]);
        }

        align(2);

        //------joint from------------------------------------------------
        str = tr("#ptop_j_from");
        if(nrobo->getVariableData(1,str,&value) != 0){
            for(int i=0; i<LstLin_from.size(); i++){
                LstLin_from[i]->setText("-");
            }
        }
        else{
            for(int i=0; i<LstLin_from.size(); i++){
                str.sprintf("%8.3f",value.val.joint.joint[i]);
                LstLin_from[i]->setText(str);
            }
        }

        //-------joint to--------------------------------------------------
        str = tr("#ptop_j_to");
        if(nrobo->getVariableData(1,str,&value) != 0){
            for(int i=0; i<LstLin_to.size(); i++){
                LstLin_to[i]->setText("-");
            }
        }
        else{
            for(int i=0; i<LstLin_to.size(); i++){
                str.sprintf("%8.3f",value.val.joint.joint[i]);
                LstLin_to[i]->setText(str);
            }
        }

        //-------delay-----------------------------------------------
        str = tr("ptop_delay");
        if(nrobo->getVariableData(3,str,&value) != 0)
            ui->lin_delay->setText("-");
        else
            ui->lin_delay->setText(QString::number(value.val.f32));
    }
}


//===============================================================

void job_test_ptop::getCurLoca(){
    QString str;
    float* joint_from;
    float* joint_to;

    if(ui->btn_coordi->text() == "JOINT"){
        if(axisNum == 0){
            return;
        }

        joint_from = nrobo->getCurJoint();
        joint_to = nrobo->getCurJoint();

        float jointVal_from[axisNum];
        float jointVal_to[axisNum];

        for(int i=0; i<axisNum; i++)
        {
            jointVal_from[i] = joint_from[i];
            jointVal_to[i] = joint_to[i];
        }

        if(sender() == ui->btn_getcurloca_from){

            for(int i=0; i<LstLin_from.size(); i++)
            {
                str.sprintf("%8.3f",jointVal_from[i]);
                LstLin_from[i]->setText(str);
            }
        }
        else{
            for(int i=0; i<LstLin_to.size(); i++)
            {
                str.sprintf("%8.3f",jointVal_to[i]);
                LstLin_to[i]->setText(str);
            }
        }
    }
    else{
        joint_from = nrobo->getCurTrans();
        joint_to = nrobo->getCurTrans();

        float jointVal_from[axisNum];
        float jointVal_to[axisNum];

        for(int i=0; i<axisNum; i++)
        {
            jointVal_from[i] = joint_from[i];
            jointVal_to[i] = joint_to[i];
        }

        if(sender() == ui->btn_getcurloca_from){
            str.sprintf("%8.3f",jointVal_from[0]);
            LstLin_from[1]->setText(str);
            str.sprintf("%8.3f",jointVal_from[1]);
            LstLin_from[2]->setText(str);
            str.sprintf("%8.3f",jointVal_from[2]);
            LstLin_from[0]->setText(str);
            str.sprintf("%8.3f",jointVal_from[3]);
            LstLin_from[3]->setText(str);
        }
        else{
            str.sprintf("%8.3f",jointVal_to[0]);
            LstLin_to[1]->setText(str);
            str.sprintf("%8.3f",jointVal_to[1]);
            LstLin_to[2]->setText(str);
            str.sprintf("%8.3f",jointVal_to[2]);
            LstLin_to[0]->setText(str);
            str.sprintf("%8.3f",jointVal_to[3]);
            LstLin_to[3]->setText(str);
        }
    }

    if((chg & PTOP_CHAN_AXIS_FROM) == 0)
        chg |= PTOP_CHAN_AXIS_FROM;

    if((chg & PTOP_CHAN_AXIS_TO) == 0)
        chg |= PTOP_CHAN_AXIS_TO;
}

//===============================================================

void job_test_ptop::onTimer(){
    QString str;
    str.sprintf("%d",nrobo->getCurProgramCycle(0));
    ui->lin_exec->setText(str);

    float* loca;

    if(ui->btn_coordi->text() == "JOINT"){
        if(axisNum == 0){
            return;
        }

        loca = nrobo->getCurJoint();

        float locaVal[axisNum];

        for(int i=0; i<axisNum; i++){
            locaVal[i] = loca[i];
        }

        for(int i=0; i<LstLin_cur.size(); i++){
            str.sprintf("%8.3f", locaVal[i]);
            LstLin_cur[i]->setText(str);
        }
    }
    else{
        axisNum = 4;
        loca = nrobo->getCurTrans();

        float locaVal[axisNum];

        for(int i=0; i<axisNum; i++){
            locaVal[i] = loca[i];
        }

        str.sprintf("%8.3f",locaVal[0]);
        LstLin_cur[1]->setText(str);
        str.sprintf("%8.3f",locaVal[1]);
        LstLin_cur[2]->setText(str);
        str.sprintf("%8.3f",locaVal[2]);
        LstLin_cur[0]->setText(str);
        str.sprintf("%8.3f",locaVal[3]);
        LstLin_cur[3]->setText(str);
    }
}

//===============================================================

void job_test_ptop::on_btn_start_n_pause_clicked(){
    dlg_messagebox msg;
    QString Pgname;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_AUTO){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
        msg.exec();
        return;
    }

    switch(system->getMacroSt()){
        case MACRO_RUNNING:
            nrobo->holdProgram(0);
            break;

        case MACRO_PAUSE:
            nrobo->continueProgram(0);
            break;

        default:
            if(!system->isServo()){
                msg.msgInfo(MSG_FORBID,"critical","Servo is turned off..");
                msg.exec();
                return;
            }

            if(ui->lin_delay->text() == "-"){
                msg.msgInfo(MSG_FORBID,"critical","Set the Delay Value!!");
                msg.exec();
                return;
            }

            for(int i=0; i<LstLin_from.size(); i++){
                if((LstLin_from[i]->text() == "-") ||
                   (LstLin_to[i]->text() == "-")){
                    msg.msgInfo(MSG_FORBID,"critical","Set the Value!!");
                    msg.exec();
                    return;
                }
            }

            if(chg != 0){ //setting change but no save...
                msg.msgInfo(MSG_QUESTION, "save",
                        "Settings are edited..\nDo you want to save?");

                if(msg.exec() == dlg_messagebox::Accepted){
                    on_pushButton_save_clicked();
                }
                else{
                    return;
                }
            }

            if(ui->lin_cycle->text() == "Infinity")
                cycle = -1;
            else
                cycle = ui->lin_cycle->text().toInt();

            if(ui->btn_coordi->text() == "JOINT")
                Pgname = "ptop_joint";
            else
                Pgname = "ptop_trans";

            nrobo->executeProgram(0, Pgname, cycle);
    }
}


//===============================================================

void job_test_ptop::on_btn_stop_clicked(){
    dlg_messagebox msg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID,"critical","Unauthorized..");
        msg.exec();
        return;
    }

    switch(system->getMacroSt()){
        case MACRO_RUNNING:
        case MACRO_PAUSE:
            coreProgStop(0);
            break;

        default:
            break;
    }
}

//===============================================================

void job_test_ptop::on_pushButton_save_clicked(){
    QString valName;
    cn_variant value;

    dlg_messagebox msg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID,"critical","Unauthorized..");
        msg.exec();
        return;
    }

    if(ui->btn_coordi->text() == "JOINT"){
        // joint From --------------------------------------------------
        if((chg & PTOP_CHAN_AXIS_FROM) != 0){
            valName = tr("#ptop_j_from");

            for(int i =0; i<axisNum; i++){
                value.val.joint.joint[i] = LstLin_from[i]->text().toFloat();
            }

            nrobo->setVariableData(CN_ROBOT_VARIABLE_JOINT, valName, value, true);
        }

        // joint To --------------------------------------------------
        if((chg & PTOP_CHAN_AXIS_TO) != 0){
            valName = tr("#ptop_j_to");

            for(int i =0; i<axisNum; i++){
                value.val.joint.joint[i] = LstLin_to[i]->text().toFloat();
            }

            nrobo->setVariableData(CN_ROBOT_VARIABLE_JOINT, valName, value, true);
        }
    }
    else{
        // trans From --------------------------------------------------
        if((chg & PTOP_CHAN_AXIS_FROM) != 0){
            valName = tr("ptop_t_from");

            value.val.trans.p[0] = LstLin_from[1]->text().toFloat();
            value.val.trans.p[1] = LstLin_from[2]->text().toFloat();
            value.val.trans.p[2] = LstLin_from[0]->text().toFloat();
            value.val.trans.eu[0] = LstLin_from[3]->text().toFloat();
            value.val.trans.eu[1] = 0;
            value.val.trans.eu[2] = 0;

            nrobo->setVariableData(CN_ROBOT_VARIABLE_TRANS, valName, value, true);
        }

        // trans To --------------------------------------------------
        if((chg & PTOP_CHAN_AXIS_TO) != 0){
            valName = tr("ptop_t_to");

            value.val.trans.p[0] = LstLin_to[1]->text().toFloat();
            value.val.trans.p[1] = LstLin_to[2]->text().toFloat();
            value.val.trans.p[2] = LstLin_to[0]->text().toFloat();
            value.val.trans.eu[0] = LstLin_to[3]->text().toFloat();
            value.val.trans.eu[1] = 0;
            value.val.trans.eu[2] = 0;

            nrobo->setVariableData(CN_ROBOT_VARIABLE_TRANS, valName, value, true);
        }
    }

// delay ------------------------------------------------------
    if((chg & PTOP_CHAN_DELAY) != 0){
        valName = tr("ptop_delay");

        value.val.f32 = delay;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
    }

    chg = 0;

    nrobo->saveVariable();

    msg.msgInfo(MSG_INFORM,"save","Save Complete!");
    msg.exec();
}

//===============================================================

void job_test_ptop::EditAxisNParam(){
    dlg_messagebox msg;
    QString str;
    QStringList axisMaxLimit;
    QStringList axisMinLimit;
    QMap<QString, QStringList> robotConfig = system->getRobotConf();
    QString robotCon = robotConfig[DEF_CONF_VAXIS_ENABLE][0];

    if((robotCon == NULL) || (robotCon == "0")){
        axisMaxLimit = robotConfig[DEF_CONF_AXIS_LIMIT_PLUS];
        axisMinLimit = robotConfig[DEF_CONF_AXIS_LIMIT_MINUS];
    }
    else{
        axisMaxLimit = robotConfig[DEF_CONF_VAXIS_LIMIT_PLUS];
        axisMinLimit = robotConfig[DEF_CONF_VAXIS_LIMIT_MINUS];
    }

    QLineEdit* sendEdit = qobject_cast<QLineEdit*>(sender());
    curLocaIndex = LstLin_from.indexOf(sendEdit);
    curLocaIndex = (curLocaIndex == -1) ? LstLin_to.indexOf(sendEdit) : curLocaIndex;

    if(curLocaIndex != -1){
        dlg_number numEdit(this);

        numEdit.autoPosition(sendEdit);
        numEdit.setCurLocaFunction(curLocation);

        if(numEdit.execCurLoca() == QDialog::Accepted){
            float fVal = numEdit.getFValue();

            if((curLocaIndex < LstLin_from.size())
                    && (curLocaIndex < LstLin_to.size())
                    && (curLocaIndex < axisMaxLimit.size())
                    && (curLocaIndex < axisMinLimit.size())){
                float limVal[2] = {axisMaxLimit[curLocaIndex].toFloat(),
                                    axisMinLimit[curLocaIndex].toFloat()};

                if((fVal > limVal[0]) || (fVal < limVal[1])){
                    msg.msgInfo(MSG_FORBID, "Critical",
                            tr("Over Range!\n(%1 ~ %2)")
                                    .arg(limVal[1]).arg(limVal[0]));
                    msg.exec();
                    return;
                }

                if(LstLin_from[curLocaIndex] == sendEdit){
                    sendEdit->setText(str.sprintf("%.3f", fVal));
#if ( ( CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P || CURRENT_ROBOT == ROBOT_NO_ATRA_SV) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
    if (curLocaIndex == 3){
        LstLin_from[4]->setText(str.sprintf("%.3f", fVal));}
    else if(curLocaIndex == 4){
        LstLin_from[3]->setText(str.sprintf("%.3f", fVal));}
#endif

                    chg |= PTOP_CHAN_AXIS_FROM;

                    return;
                }

                if(LstLin_to[curLocaIndex] == sendEdit){
                    sendEdit->setText(str.sprintf("%.3f", fVal));
#if ( ( CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P || CURRENT_ROBOT == ROBOT_NO_ATRA_SV) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
    if (curLocaIndex == 3){
        LstLin_to[4]->setText(str.sprintf("%.3f", fVal));}
    else if(curLocaIndex == 4){
        LstLin_to[3]->setText(str.sprintf("%.3f", fVal));}
#endif

                    chg |= PTOP_CHAN_AXIS_TO;

                    return;
                }
            }
        }
    }

    QPushButton* sendBtn = qobject_cast<QPushButton*>(sender());

    if(sendBtn != 0){
        dlg_number dlg(this);

        dlg.autoPosition(sendBtn);

        if(dlg.exec() == QDialog::Accepted){
            float fVal = dlg.getFValue();

            if(fVal != (int)fVal){
                msg.msgInfo(MSG_FORBID, "Critical", "Enter the Intager!!");
                msg.exec();
                return;
            }

            if(sendBtn == ui->pushButton_edit_cycle){
                if(fVal == 0){
                    msg.msgInfo(MSG_FORBID, "Critical",
                            "cycle > 0 !!\n(-1 is infinite repeat)");
                    msg.exec();
                    return;
                }

                cycle = (fVal < -1) ? -1 : fVal;

                if(cycle > 0){
                    ui->lin_cycle->setText(QString::number(cycle));
                }
                else{
                    ui->lin_cycle->setText("Infinity");
                }
            }

            if(sendBtn == ui->pushButton_edit_delay){
                if(fVal < 0){
                    msg.msgInfo(MSG_FORBID, "Critical", "delay > 0 !!");
                    msg.exec();
                    return;
                }

                delay = fVal;

                ui->lin_delay->setText(QString::number(delay));

                chg |= PTOP_CHAN_DELAY;
            }
        }
    }
}

void job_test_ptop::coordiChange(){

    QMap<QString, QStringList> robotConfig = system->getRobotConf();
    QStringList axisNames;
    QString str;
    cn_variant value;

    if(ui->btn_coordi->text() == "JOINT"){
        ui->btn_coordi->setText("BASE");
        axisNames = robotConfig[DEF_CONF_TAXISNAMES];
    }
    else{
        ui->btn_coordi->setText("JOINT");
        axisNames = robotConfig[DEF_CONF_AXISNAMES];
    }
    LstLabs.clear();
    LstLin_from.clear();
    LstLin_to.clear();
    LstLin_cur.clear();

    while(QWidget* w = ui->frame_btn->findChild<QWidget*>()){
        w->~QWidget();
    }
    while(QWidget* w = ui->frame_lcd_from->findChild<QWidget*>()){
        w->~QWidget();
    }
    while(QWidget* w = ui->frame_lcd_to->findChild<QWidget*>()){
        w->~QWidget();
    }
    while(QWidget* w = ui->frame_lcd_cur->findChild<QWidget*>()){
        w->~QWidget();
    }

    foreach(QString str, axisNames){
        if(str == "B" || str == "C"){}
        else add(str);
    }

    align(2);

    if(ui->btn_coordi->text() == "JOINT"){
        //------joint from------------------------------------------------
        str = tr("#ptop_j_from");
        if(nrobo->getVariableData(1,str,&value) != 0){
            for(int i=0; i<LstLin_from.size(); i++){
                LstLin_from[i]->setText("-");
            }
        }
        else{
            for(int i=0; i<LstLin_from.size(); i++){
                str.sprintf("%8.3f",value.val.joint.joint[i]);
                LstLin_from[i]->setText(str);
            }
        }

        //-------joint to--------------------------------------------------
        str = tr("#ptop_j_to");
        if(nrobo->getVariableData(1,str,&value) != 0){
            for(int i=0; i<LstLin_to.size(); i++){
                LstLin_to[i]->setText("-");
            }
        }
        else{
            for(int i=0; i<LstLin_to.size(); i++){
                str.sprintf("%8.3f",value.val.joint.joint[i]);
                LstLin_to[i]->setText(str);
            }
        }
    }
    else{
        //------trans from------------------------------------------------
        str = tr("ptop_t_from");
        if(nrobo->getVariableData(2,str,&value) != 0){
            for(int i=0; i<LstLin_from.size(); i++){
                LstLin_from[i]->setText("-");
            }
        }
        else{
            str.sprintf("%8.3f",value.val.trans.p[0]);
            LstLin_from[1]->setText(str);
            str.sprintf("%8.3f",value.val.trans.p[1]);
            LstLin_from[2]->setText(str);
            str.sprintf("%8.3f",value.val.trans.p[2]);
            LstLin_from[0]->setText(str);
            str.sprintf("%8.3f",value.val.trans.eu[0]);
            LstLin_from[3]->setText(str);
        }

        //-------trans to--------------------------------------------------
        str = tr("ptop_t_to");
        if(nrobo->getVariableData(2,str,&value) != 0){
            for(int i=0; i<LstLin_to.size(); i++){
                LstLin_to[i]->setText("-");
            }
        }
        else{
            str.sprintf("%8.3f",value.val.trans.p[0]);
            LstLin_to[1]->setText(str);
            str.sprintf("%8.3f",value.val.trans.p[1]);
            LstLin_to[2]->setText(str);
            str.sprintf("%8.3f",value.val.trans.p[2]);
            LstLin_to[0]->setText(str);
            str.sprintf("%8.3f",value.val.trans.eu[0]);
            LstLin_to[3]->setText(str);
        }
    }

//    //-------delay-----------------------------------------------
//    str = tr("ptop_delay");
//    if(nrobo->getVariableData(3,str,&value) != 0)
//        ui->lin_delay->setText("-");
//    else
//        ui->lin_delay->setText(QString::number(value.val.f32));
}

QString job_test_ptop::curLocation(){
    job_test_ptop* p2p = job_test_ptop::getInstance();
    int index = p2p->curLocaIndex;

    if((index < 0) || (index >= p2p->LstLin_cur.size())){
        return "Error";
    }

    return p2p->LstLin_cur[index]->text();
}

