#include "goto_point.h"
#include "ui_goto_point.h"

#include <QDebug>
#include <QMessageBox>
#include <QLineEdit>
#include <math.h>
#include "dlg_number.h"
#include "dlg_messagebox.h"
#include "mainwindow.h"
#include "define_default.h"

goto_point* goto_point::m_pInstance = NULL;

goto_point* goto_point::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new goto_point();
    }

    return m_pInstance;
}

goto_point::goto_point(QWidget *parent) : QWidget(parent),
        ui(new Ui::goto_point),
        system(SystemStatus::getInstance()),
        axis(SetupJogAxis::getInstance()){
    ui->setupUi(this);

    ui->btn_coordi->setText("JOINT");
    ui->btn_getcurloca->setText("GET Current Location");
    ui->btn_start_n_pause->setIcon(QIcon(":/icon/resource/play.png"));
    ui->btn_stop->setIcon(QIcon(":/icon/resource/stop.png"));

    ui->btn_stop->setIconSize(QSize(40, 40));
    ui->btn_start_n_pause->setIconSize(QSize(40, 40));

    foreach (QObject* obj, this->children()) {
        if(QPushButton* btn = qobject_cast<QPushButton*>(obj)){
            connect(btn,SIGNAL(clicked()),this,SLOT(handlebutton()));
        }
    }

    connect(system, SIGNAL(robotConfigLoaded(bool)),
                this, SLOT(initAxis(bool)));

    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                this, SLOT(updateStatus(MACRO_STATUS)));

    m_timer = new QTimer(this); //Timer
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimer()));
}

goto_point::~goto_point(){
    delete ui;
}

void goto_point::showEvent(QShowEvent *){
    m_timer->start(200);
}

void goto_point::hideEvent(QHideEvent *){
    m_timer->stop();
}

void goto_point::initAxis(const bool &isRobotConf){
    if(isRobotConf){
        cn_variant value;
        QString str;

        axisNum = system->getNumAxis();

        QStringList axisNames = system->getRobotConf()[DEF_CONF_AXISNAMES];

        for(int i=axisNames.size(); i<axisNum; i++){
            axisNames.append(tr("A_%1").arg(i));
        }

        for(int i=0; i<axisNum; i++){
            add(axisNames[i]);
        }

        align(2);

        str = VAR_GOTOMOTN_DEST_JOINT;
        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_JOINT, str, &value) != 0){
            for(int i=0; i<LstLin_dest.size(); i++){
                LstLin_dest[i]->setText("-");
            }
        }
        else{
            for(int i=0; i<LstLin_dest.size(); i++){
                str.sprintf("%8.3f",value.val.joint.joint[i]);
                LstLin_dest[i]->setText(str);
            }
        }
    }
}

void goto_point::updateStatus(const MACRO_STATUS &macro){
    switch (macro) {
        case MACRO_READY:
            ui->btn_coordi->setEnabled(true);
            ui->btn_getcurloca->setEnabled(true);
        case MACRO_PAUSE:
            ui->btn_start_n_pause->setIcon(QIcon(":/icon/resource/play.png"));
            ui->btn_start_n_pause->setIconSize(QSize(40, 40));
            break;

        case MACRO_RUNNING:
            ui->btn_start_n_pause->setIcon(QIcon(":/icon/resource/pause.png"));
            ui->btn_start_n_pause->setIconSize(QSize(40, 40));
            ui->btn_coordi->setEnabled(false);
            ui->btn_getcurloca->setEnabled(false);
            break;

        default:
            break;
    }
}

void goto_point::EditAxis(){
    QLineEdit* edit = qobject_cast<QLineEdit*>(sender());

    if(edit != 0){
        dlg_number dlg(this);

        dlg.autoPosition(edit);
        dlg.setCurLocaFunction(curLocation);

        curLocaIndex = LstLin_dest.indexOf(edit);

        if(curLocaIndex < 0){
            return;
        }

        if(dlg.execCurLoca() == QDialog::Accepted){
            float fValue = dlg.getFValue();
            QString str;
            QMap<QString, QStringList> robotConfig = system->getRobotConf();
            QStringList isVAEnable = robotConfig[DEF_CONF_VAXIS_ENABLE];
            QStringList axisMaxLimit = robotConfig[DEF_CONF_AXIS_LIMIT_PLUS];
            QStringList axisMinLimit = robotConfig[DEF_CONF_AXIS_LIMIT_MINUS];

            if(!isVAEnable.isEmpty()){
                if(isVAEnable.first() == "1"){
                    axisMaxLimit = robotConfig[DEF_CONF_VAXIS_LIMIT_PLUS];
                    axisMinLimit = robotConfig[DEF_CONF_VAXIS_LIMIT_MINUS];
                }
            }

            if(ui->btn_coordi->text() == "JOINT"){
                if((curLocaIndex < axisMaxLimit.size()) &&
                            curLocaIndex < axisMinLimit.size()){
                    float max = axisMaxLimit[curLocaIndex].toFloat();
                    float min = axisMinLimit[curLocaIndex].toFloat();

                    if((fValue > max) || (fValue < min)){
                        dlg_messagebox msg(this);

                        msg.msgInfo(MSG_FORBID, "Critical",
                            tr("Over Range\n(%1 ~ %2)").arg(min).arg(max));

                        msg.exec();

                        return;
                    }
                }
            }

            edit->setText(str.sprintf("%.3f", fValue));
#if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
            if (curLocaIndex == 3){
                LstLin_dest[4]->setText(str.sprintf("%.3f", fValue));}
            else if(curLocaIndex == 4){
                LstLin_dest[3]->setText(str.sprintf("%.3f", fValue));}
#endif

        }
    }
}

QString goto_point::curLocation(){
    goto_point* gp = goto_point::getInstance();

    int index = gp->curLocaIndex;

    if( (index < 0) || (index >= gp->LstLin_dest.size()) ){
        return "Error";
    }

    return gp->LstLin_dest[index]->text();
}

void goto_point::onTimer(){
    QString str;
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
            str.sprintf("%8.3f",locaVal[i]);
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

void goto_point::add(QString Name){
    ClickableLineEdit* linEdt_dest = new ClickableLineEdit(ui->frame_lcd_destination);
    QLineEdit* linEdt_cur = new QLineEdit(ui->frame_lcd_cur);
    QLabel* lab = new QLabel(Name);

    lab->setParent(ui->frame_label);

    lab->setAlignment(Qt::AlignCenter);
    linEdt_cur->setAlignment(Qt::AlignRight);
    linEdt_dest->setAlignment(Qt::AlignRight);
    lab->setFocusPolicy(Qt::NoFocus);
    linEdt_cur->setFocusPolicy(Qt::NoFocus);
    linEdt_dest->setFocusPolicy(Qt::NoFocus);

    connect(linEdt_dest, SIGNAL(clicked()), this, SLOT(EditAxis()));

    lab->show();
    linEdt_dest->show();
    linEdt_cur->show();

    LstLabs.append(lab);
    LstLin_dest.append(linEdt_dest);
    LstLin_cur.append(linEdt_cur);
}

void goto_point::align(int gap)
{
    QFrame* frame_lab = ui->frame_label;
    QFrame* frame_lcd = ui->frame_lcd_cur;

    int lab_NO = LstLabs.size();
    int lcd_NO = LstLin_cur.size();
    int width_lab = frame_lab->geometry().width() - (gap * 2);
    int width_lcd = frame_lcd->geometry().width() - (gap * 2);
    int height_lab = (frame_lab->geometry().height() - (gap * (lab_NO + 1))) / lab_NO;
    int height_lcd = (frame_lcd->geometry().height() - (gap * (lcd_NO + 1))) / lcd_NO;


    for(int i=0; i<lab_NO; i++)
    {
        LstLabs[i]->setGeometry(QRect(gap,
                                    gap + ((height_lab + gap) * i),
                                    width_lab, height_lab));    }

    for(int i=0; i<lcd_NO; i++)
    {
        LstLin_dest[i]->setGeometry(QRect(gap,
                                    gap + ((height_lcd + gap) * i),
                                    width_lcd, height_lcd));
    }

    for(int i=0; i<lcd_NO; i++)
    {
        LstLin_cur[i]->setGeometry(QRect(gap,
                                    gap + ((height_lcd + gap) * i),
                                    width_lcd, height_lcd));
    }
}

void goto_point::handlebutton(){
    if(sender() == ui->btn_coordi){
        QMap<QString,QStringList> robotConfig = system->getRobotConf();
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
        LstLin_cur.clear();
        LstLin_dest.clear();

        while(QWidget* w = ui->frame_label->findChild<QWidget*>()){
            w->~QWidget();
        }
        while(QWidget* w = ui->frame_lcd_cur->findChild<QWidget*>()){
            w->~QWidget();
        }
        while(QWidget* w = ui->frame_lcd_destination->findChild<QWidget*>()){
            w->~QWidget();
        }

        foreach (QString str, axisNames){
            if(str == "B" || str == "C"){}
            else add(str);
        }

        align(2);

        if(ui->btn_coordi->text() == "JOINT"){
            str = tr(VAR_GOTOMOTN_DEST_JOINT);
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_JOINT,str,&value) != 0){
                for(int i=0; i<LstLin_dest.size(); i++){
                    LstLin_dest[i]->setText("-");
                }
            }
            else{
                for(int i=0; i<LstLin_dest.size(); i++){
                    str.sprintf("%8.3f",value.val.joint.joint[i]);
                    LstLin_dest[i]->setText(str);
                }
            }
        }
        else{
            str = tr(VAR_GOTOMOTN_DEST_TRANS);
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,str,&value) != 0){
                for(int i=0; i<LstLin_dest.size(); i++){
                    LstLin_dest[i]->setText("-");
                }
            }
            else{
                str.sprintf("%8.3f",value.val.trans.p[0]);
                LstLin_dest[1]->setText(str);
                str.sprintf("%8.3f",value.val.trans.p[1]);
                LstLin_dest[2]->setText(str);
                str.sprintf("%8.3f",value.val.trans.p[2]);
                LstLin_dest[0]->setText(str);
                str.sprintf("%8.3f",value.val.trans.eu[0]);
                LstLin_dest[3]->setText(str);
            }
        }

    }
    else if(sender() == ui->btn_getcurloca){

        float* loca;
        QString str;

        if(ui->btn_coordi->text() == "JOINT"){

            if(axisNum == 0){
                return;
            }

            loca = nrobo->getCurJoint();

            float locaVal[axisNum];

            for(int i=0; i<axisNum; i++){
                locaVal[i] = loca[i];
            }
            for(int i=0; i<LstLin_dest.size(); i++)
            {
                str.sprintf("%8.3f",locaVal[i]);
                LstLin_dest[i]->setText(str);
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
            LstLin_dest[1]->setText(str);
            str.sprintf("%8.3f",locaVal[1]);
            LstLin_dest[2]->setText(str);
            str.sprintf("%8.3f",locaVal[2]);
            LstLin_dest[0]->setText(str);
            str.sprintf("%8.3f",locaVal[3]);
            LstLin_dest[3]->setText(str);
        }
    }
    else if(sender() == ui->btn_start_n_pause){
        dlg_messagebox msg;
        QString Pgname;
        QString str;
        cn_variant value;

        if(!system->isLock()){
            msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
            msg.exec();
            return;
        }

        if((system->getMode() != TEACH_AUTO)){
            msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
            msg.exec();
            return;
        }

        switch (system->getMacroSt()) {
            case MACRO_READY:
                if(!system->isServo()){
                    msg.msgInfo(MSG_FORBID,"critical","Servo is turned off..");
                    msg.exec();
                    return;
                }

                for(int i=0; i<LstLin_dest.size(); i++){
                    if(LstLin_dest[i]->text() == "-"){
                        msg.msgInfo(MSG_FORBID,"critical","Set the Value!!");
                        msg.exec();
                        return;
                    }
                }

                if(ui->btn_coordi->text() == "JOINT"){
                    str = VAR_GOTOMOTN_DEST_JOINT;
                    for(int i=0; i<LstLin_dest.size(); i++){
                        value.val.joint.joint[i] = LstLin_dest[i]->text().toFloat();
                    }
                    nrobo->setVariableData(CN_ROBOT_VARIABLE_JOINT,str,value,true);
                }
                else{
                    str = VAR_GOTOMOTN_DEST_TRANS;

                    value.val.trans.p[0] = LstLin_dest[1]->text().toFloat();
                    value.val.trans.p[1] = LstLin_dest[2]->text().toFloat();
                    value.val.trans.p[2] = LstLin_dest[0]->text().toFloat();
                    value.val.trans.eu[0] = LstLin_dest[3]->text().toFloat();
                    value.val.trans.eu[1] = 0;
                    value.val.trans.eu[2] = 0;

                    nrobo->setVariableData(CN_ROBOT_VARIABLE_TRANS,str,value,true);
                }

                if(ui->btn_coordi->text() == "JOINT"){
                    Pgname = DEF_MACRO_GOTOMOTN_JOINT;
                }
                else{
                    Pgname = DEF_MACRO_GOTOMOTN_TRANS;
                }

                nrobo->executeProgram(0, Pgname, 1);

                break;
            case MACRO_PAUSE:
                nrobo->continueProgram(0);
                break;
            case MACRO_RUNNING:
                nrobo->holdProgram(0);
                break;
            default:
                break;
        }
    }
    else if(sender() == ui->btn_stop){
        coreProgStop(0);
    }
}

