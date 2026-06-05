#include <math.h>
#include <QDebug>

#include "awc_teaching_data.h"
#include "ui_awc_teaching_data.h"
#include "clickablewidgets.h"
#include "dlg_number.h"
#include "dlg_awcteach_static.h"
#include "dlg_messagebox.h"

awc_teaching_data* awc_teaching_data::instance = NULL;

awc_teaching_data* awc_teaching_data::getInstance(){
    if(instance == NULL){
        instance = new awc_teaching_data();
    }

    return instance;
}

awc_teaching_data::awc_teaching_data(QWidget *parent) : QWidget(parent),
        ui(new Ui::awc_teaching_data),
        system(SystemStatus::getInstance()){

    ui->setupUi(this);

    initWidgets();
    initBtns();

    setCurCycle(0);

    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                this, SLOT(onRunStChange(MACRO_STATUS)));
}

awc_teaching_data::~awc_teaching_data(){
    delete ui;
}

void awc_teaching_data::initBtns(){

    ui->pbStnUp->setIcon(QIcon(":/icon/resource/up.png"));
    ui->pbStnDown->setIcon(QIcon(":/icon/resource/down.png"));
    ui->pbSlotUp->setIcon(QIcon(":/icon/resource/up.png"));
    ui->pbSlotDown->setIcon(QIcon(":/icon/resource/down.png"));

    connect(ui->pbStnUp, SIGNAL(clicked(bool)), this, SLOT(onBtnClicked()));
    connect(ui->pbStnDown, SIGNAL(clicked(bool)), this, SLOT(onBtnClicked()));
    connect(ui->pbSlotUp, SIGNAL(clicked(bool)), this, SLOT(onBtnClicked()));
    connect(ui->pbSlotDown, SIGNAL(clicked(bool)), this, SLOT(onBtnClicked()));

    connect(ui->btn_teachstart, SIGNAL(clicked(bool)),
                this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_stop, SIGNAL(clicked(bool)),
                this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_static, SIGNAL(clicked(bool)),
                this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_extend_ltou, SIGNAL(clicked(bool)),
                this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_extend_utol, SIGNAL(clicked(bool)),
                this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_retract_ltou, SIGNAL(clicked(bool)),
                this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_retract_utol, SIGNAL(clicked(bool)),
                this, SLOT(onTeachBtnClicked()));
}

void awc_teaching_data::initWidgets(){

    addEdit(&ui->lcdStnNo);
    addEdit(&ui->lcdSlotNo);
    addEdit(&ui->line_cycle);

    connect(this, SIGNAL(stnChanged()), this, SLOT(updateData()));
    connect(this, SIGNAL(stnChanged()), this, SLOT(updateSettingData()));

    setStnNo(1);
}

void awc_teaching_data::addEdit(QLineEdit **body){
    addClickable(body);

    connect((*body), SIGNAL(clicked()), this, SLOT(onNumEdit()));
}

void awc_teaching_data::addEdit(QLCDNumber **body){
    addClickable(body);

    connect((*body), SIGNAL(clicked()), this, SLOT(onNumEdit()));
}

void awc_teaching_data::onNumEdit(){

    QWidget* widget = qobject_cast<QWidget*>(sender());
    QLineEdit* edit = qobject_cast<QLineEdit*>(widget);
    dlg_number numDlg(this);

    numDlg.setModal(true);
    numDlg.autoPosition(widget);

    if(numDlg.exec() == QDialog::Accepted){
        float fValue = numDlg.getFValue();
        int iValue = fValue;

        if(widget == ui->lcdStnNo){
            setStnNo(iValue);
        }
        else if(widget == ui->lcdSlotNo){
            setSlotNo(iValue);
        }
        else if(widget == ui->line_cycle){
            ui->line_cycle->setText(QString::number(iValue));
        }
        else if(edit){
            edit->setText(floatFormString(fValue));
        }
    }
}

void awc_teaching_data::setStnNo(int stnNo){

    if(stnNo > DEF_MAX_NUM_STATION){
        stnNo = DEF_MAX_NUM_STATION;
    }

    if(stnNo < 1){
        stnNo = 1;
    }

    curStn = stnNo;

    ui->lcdStnNo->display(curStn);

    emit stnChanged();
}

void awc_teaching_data::setSlotNo(int slotNo){
    if(slotNo > maxSlotNo){
        slotNo = maxSlotNo;
    }

    if(slotNo < 1){
        slotNo = 1;
    }

    curSlot = slotNo;

    ui->lcdSlotNo->display(curSlot);
}

void awc_teaching_data::onBtnClicked(){
    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->pbStnDown){
        setStnNo(--curStn);
    }
    else if(btn == ui->pbStnUp){
        setStnNo(++curStn);
    }
    else if(btn == ui->pbSlotDown){
        setSlotNo(--curSlot);
    }
    else if(btn == ui->pbSlotUp){
        setSlotNo(++curSlot);
    }
}

QString awc_teaching_data::floatFormString(float num){
    QString retVal;

    return retVal.sprintf("%.3f", num);
}

void awc_teaching_data::updateData(bool initSlot){

    QStringList valNames;
    QList<cn_variant> values;

    valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LL).arg(curStn));
    valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LL).arg(curStn));
    valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LR).arg(curStn));
    valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LR).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LL).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LL).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LR).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LR).arg(curStn));
    valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UL).arg(curStn));
    valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UL).arg(curStn));
    valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UR).arg(curStn));
    valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UR).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UL).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UL).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UR).arg(curStn));
    valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UR).arg(curStn));

    valNames.append(VAR_AWCTEACH_COUNT);
    valNames.append(tr(VAR_STNPARAM_NUMSLOT).arg(curStn));

    nrobo->getVariables(valNames, values);

    if(values.size() == valNames.size()){
        ui->line_atob_extend_ll->setText(valueToString(2, values[0]));
        ui->line_ctod_extend_ll->setText(valueToString(2, values[1]));
        ui->line_atob_extend_lr->setText(valueToString(2, values[2]));
        ui->line_ctod_extend_lr->setText(valueToString(2, values[3]));
        ui->line_atob_retract_ll->setText(valueToString(2, values[4]));
        ui->line_ctod_retract_ll->setText(valueToString(2, values[5]));
        ui->line_atob_retract_lr->setText(valueToString(2, values[6]));
        ui->line_ctod_retract_lr->setText(valueToString(2, values[7]));
        ui->line_atob_extend_ul->setText(valueToString(2, values[8]));
        ui->line_ctod_extend_ul->setText(valueToString(2, values[9]));
        ui->line_atob_extend_ur->setText(valueToString(2, values[10]));
        ui->line_ctod_extend_ur->setText(valueToString(2, values[11]));
        ui->line_atob_retract_ul->setText(valueToString(2, values[12]));
        ui->line_ctod_retract_ul->setText(valueToString(2, values[13]));
        ui->line_atob_retract_ur->setText(valueToString(2, values[14]));
        ui->line_ctod_retract_ur->setText(valueToString(2, values[15]));

        ui->line_cycle->setText(valueToString(3, values[16]));
        maxSlotNo = valueToString(3, values[17]).toInt();
    }

    if(initSlot){
        setSlotNo(1);
    }
}

QString awc_teaching_data::valueToString(int mode, cn_variant value){
    QString retVal = "-";

    switch(mode){
        case 0:
            if(value.type == CNVAR_TRANS){
                retVal = floatFormString(value.val.trans.p[0]);
            }
            break;

        case 1:
            if(value.type == CNVAR_TRANS){
                retVal = floatFormString(value.val.trans.p[1]);
            }
            break;

        case 2:
            if((value.type == CNVAR_FLOAT) && (!isnan(value.val.f32))){
                retVal = floatFormString(value.val.f32);
            }
            break;

        case 3:
            if((value.type == CNVAR_FLOAT) && (!isnan(value.val.f32))){
                retVal = QString::number((int)value.val.f32);
            }
            break;

        default:
            break;
    }

    return retVal;
}

void awc_teaching_data::updateCurCycle(){

    QString valName = VAR_AWCTEACH_CURCOUNT;
    cn_variant value;

    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    value.val.f32 -= 1;

    ui->line_curcycle->setText(valueToString(3, value));
}

void awc_teaching_data::showEvent(QShowEvent *){
    updateCurCycle();
    updateMasterArm();
}

void awc_teaching_data::updateMasterArm(){

    QString valName = VAL_MOTION_CURRENTARM;
    cn_variant val;

    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&val);

    if(val.val.f32 < 1.0f){
        ui->label_current_Arm->setText("LOWER ARM");
    }
    else{
        ui->label_current_Arm->setText("UPPER ARM");
    }
}

void awc_teaching_data::onTeachBtnClicked(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    dlg_messagebox msg;
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;
    QList<cn_variant> loadValues;

    if(btn == ui->btn_teachstart){
        QString progName = DEF_MACRO_AWCTEACH;

        if((system->getMode() != TEACH_AUTO))
        {
            msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
            msg.exec();
            return;
        }

        if(!system->isServo()){
            msg.msgInfo(MSG_FORBID, "critical", "Servo is turned off");
            msg.exec();
            return;
        }

        switch(system->getMacroSt()){
            case MACRO_READY:
                if(setTeachParams()){
                    nrobo->saveVariable();
                }
                else{
                    msg.msgInfo(MSG_FORBID, "critical", "Illegal parameter");
                    msg.exec();
                    return;
                }

                nrobo->executeProgram(0, progName, 1);
                break;

            case MACRO_RUNNING:
                nrobo->holdProgram(0);
                break;

            case MACRO_PAUSE:
                nrobo->continueProgram(0);
                break;

            default:
                return;
        }
    }
    else if(btn == ui->btn_stop){
        coreProgStop(0);
    }
    else if(btn == ui->btn_static){

        int cycle;

        cycle = ui->line_cycle->text().toInt();

        dlg_awcteach_static statistic(this, curStn,cycle);

        statistic.exec();
    }
    else if(btn == ui->btn_extend_ltou){

        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LL).arg(curStn));
        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LL).arg(curStn));
        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LR).arg(curStn));
        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LR).arg(curStn));

        if(nrobo->getVariables(valNames, loadValues)){
            msg.msgInfo(MSG_FORBID, "variable save", "AWC Teaching Data is not exist!");
            msg.exec();
            return;
        }

        msg.msgInfo(MSG_QUESTION, "variable save", "AWC Data will be copied.\nDo you want to continue?");

        if(msg.exec() == dlg_messagebox::Accepted){
            valNames.clear();

            valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[0].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[1].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[2].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[3].val.f32;
            values.append(value);

            if(nrobo->setVariables(valNames, values)){
                msg.msgInfo(MSG_FORBID, "variable save", "Save Failed..");
                msg.exec();
                return;
            }

            msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
            msg.exec();

            nrobo->saveVariable();
        }
    }
    else if(btn == ui->btn_extend_utol){

        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UL).arg(curStn));
        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UL).arg(curStn));
        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UR).arg(curStn));
        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UR).arg(curStn));

        if(nrobo->getVariables(valNames, loadValues)){
            msg.msgInfo(MSG_FORBID, "variable save", "AWC Teaching Data is not exist!");
            msg.exec();
            return;
        }

        msg.msgInfo(MSG_QUESTION, "variable save", "AWC Data will be copied.\nDo you want to continue?");

        if(msg.exec() == dlg_messagebox::Accepted){
            valNames.clear();

            valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[0].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[1].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[2].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[3].val.f32;
            values.append(value);

            if(nrobo->setVariables(valNames, values)){
                msg.msgInfo(MSG_FORBID, "variable save", "Save Failed..");
                msg.exec();
                return;
            }

            msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
            msg.exec();

            nrobo->saveVariable();
        }

    }
    else if(btn == ui->btn_retract_ltou){

        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LL).arg(curStn));
        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LL).arg(curStn));
        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LR).arg(curStn));
        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LR).arg(curStn));

        if(nrobo->getVariables(valNames, loadValues)){
            msg.msgInfo(MSG_FORBID, "variable save", "AWC Teaching Data is not exist!");
            msg.exec();
            return;
        }

        msg.msgInfo(MSG_QUESTION, "variable save", "AWC Data will be copied.\nDo you want to continue?");

        if(msg.exec() == dlg_messagebox::Accepted){
            valNames.clear();

            valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[0].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[1].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[2].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[3].val.f32;
            values.append(value);

            if(nrobo->setVariables(valNames, values)){
                msg.msgInfo(MSG_FORBID, "variable save", "Save Failed..");
                msg.exec();
                return;
            }

            msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
            msg.exec();

            nrobo->saveVariable();
        }
    }
    else if(btn == ui->btn_retract_utol){

        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UL).arg(curStn));
        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UL).arg(curStn));
        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UR).arg(curStn));
        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UR).arg(curStn));

        if(nrobo->getVariables(valNames, loadValues)){
            msg.msgInfo(MSG_FORBID, "variable save", "AWC Teaching Data is not exist!");
            msg.exec();
            return;
        }

        msg.msgInfo(MSG_QUESTION, "variable save", "AWC Data will be copied.\nDo you want to continue?");

        if(msg.exec() == dlg_messagebox::Accepted){

            valNames.clear();

            valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[0].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LL).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[1].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[2].val.f32;
            values.append(value);

            valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LR).arg(curStn));
            value.type = CNVAR_FLOAT;
            value.val.f32 = loadValues[3].val.f32;
            values.append(value);


            if(nrobo->setVariables(valNames, values)){
                msg.msgInfo(MSG_FORBID, "variable save", "Save Failed..");
                msg.exec();
                return;
            }

            msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
            msg.exec();

            nrobo->saveVariable();
        }
    }
}

void awc_teaching_data::timerEvent(QTimerEvent *event){
    if(event->timerId() == timerId){
        updateCurCycle();
    }
}

void awc_teaching_data::setCurCycle(int curCycle){

    QString valName = VAR_AWCTEACH_CURCOUNT;
    cn_variant value;

    value.val.f32 = curCycle + 1;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

    updateCurCycle();
}

void awc_teaching_data::onRunStChange(const MACRO_STATUS &macro){
    QStringList programStack;

    nrobo->getCurProgramStack(0, programStack);

    switch(macro){
        case MACRO_RUNNING:
            ui->btn_teachstart->setText("PAUSE");

            if(!programStack.isEmpty()){
                if(programStack.first() == DEF_MACRO_AWCTEACH){
                    timerId = startTimer(500);
                }
            }
            break;

        default:
            ui->btn_teachstart->setText("START");

            killTimer(timerId);
            break;
    }
}

bool awc_teaching_data::setTeachParams(){

    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;
    bool isOk;

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = ui->lcdStnNo->value();
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = ui->lcdSlotNo->value();
    values.append(value);

    valNames.append(VAR_AWCTEACH_COUNT);
    value.type = CNVAR_FLOAT;
    value.val.f32 = ui->line_cycle->text().toInt(&isOk);

    if(!isOk){
        return false;
    }
    values.append(value);

    nrobo->setVariables(valNames, values);

    updateData(false);

    return true;
}
