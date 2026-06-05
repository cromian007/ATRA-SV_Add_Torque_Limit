#include "generalmotion.h"
#include "ui_generalmotion.h"
#include "clickablewidgets.h"
#include "dlg_numpad.h"
#include "dlg_messagebox.h"
#include "dlg_open.h"
#include "dlg_save.h"
#include <QDir>
#include <QDebug>
#include <QMessageBox>

GeneralMotion::GeneralMotion(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::GeneralMotion),
    login(dlg_login :: getInstance()),
    system( SystemStatus::getInstance() ) //2025_01_23_shha SpeedTable
{
    ui->setupUi(this);
    Initialize();
}

GeneralMotion::~GeneralMotion()
{
    delete ui;
}

void GeneralMotion::showEvent(QShowEvent *event)
{
    //2025_01_14_shha
    cn_variant value;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, VAR_GENERAL_FIX_Z_FLAG, &value);
    if(value.val.f32 >= 1.0)
    {
        ui->btn_fix_z->setChecked(true);
    }
    else
    {
        ui->btn_fix_z->setChecked(false);
    }//end 2025_01_14_shha

    m_pTimer->start(500);

    //2025_01_14_shha
    QWidget :: showEvent(event);
}

void GeneralMotion::hideEvent(QHideEvent *event)
{
    //2025_01_14_shha
    QMessageBox Msg;
    if(login->getCurLevel()>=LEVEL_1)
    {
        cn_variant value;
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, VAR_GENERAL_FIX_Z_FLAG, &value);
        if(value.val.f32 > 0.0)
        {
            Msg.addButton(QMessageBox::Yes);
            Msg.addButton(QMessageBox::No);
            Msg.setText("Do you want to OFF the FIX Z?");
            if(Msg.exec() == QMessageBox :: Yes)
                offFixZ();
        }
    }//end 2025_01_14_shha

    m_pTimer->stop();
    QWidget :: hideEvent(event);
}

void GeneralMotion::Initialize()
{
    initStruct();
    initButton();
    initWidget();
    initConnect();
}

void GeneralMotion::initButton()
{
    ui->btn_run->setIcon(QIcon(":/icon/resource/play.png"));
    ui->btn_run->setIconSize(QSize(25, 25));
    ui->btn_stop->setIcon(QIcon(":/icon/resource/stop.png"));
    ui->btn_stop->setIconSize(QSize(25, 25));
    ui->btn_list_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_list_up->setIconSize(QSize(20, 20));
    ui->btn_list_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_list_down->setIconSize(QSize(20, 20));
}

void GeneralMotion::initWidget()
{
    m_pTimer = new QTimer(this);

    addClickable(&ui->line_destination_cycle);
    addClickable(&ui->line_fix_z);
    ui->line_fix_z->setText("0");
    ui->line_destination_cycle->setText("1");
    setFileName(" ");

    dlgMotionSelect = new Dlg_Motion_Select();
}

void GeneralMotion::initConnect()
{
    bool ret;
    QList<QPushButton*> buttons = findChildren<QPushButton*>();
    for(QPushButton* button : buttons)
    {
        connect(button, SIGNAL(clicked()), this, SLOT(onHandleButton()));
    }

    ui->btn_fix_z->setCheckable(true);

    connect(ui->line_destination_cycle, SIGNAL(clicked()), this, SLOT(onClickedEdit()));
    connect(ui->line_fix_z, SIGNAL(clicked()), this, SLOT(onClickedEdit()));
    connect(ui->listWidget, SIGNAL(itemClicked(QListWidgetItem*)), this, SLOT(itemChanged(QListWidgetItem*)));
    connect(m_pTimer, SIGNAL(timeout()), this, SLOT(onTimer()));
    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)), this, SLOT(updatestatus(MACRO_STATUS)));
    //connect(SystemStatus::getInstance(), SIGNAL(macroStChanged(MACRO_STATUS)), this, SLOT(updateStatus(MACRO_STATUS)));

}

void GeneralMotion::initStruct()
{
    m_stCurGmSetting.bAdd = false;
}

bool GeneralMotion::ckIsMoveable()
{
    dlg_messagebox msg;

    //2024_10_31_shha
    //if(!SystemStatus::getInstance()->isHome())
    if(!system->isHome())
    {
        msg.msgInfo(MSG_FORBID, "error","Move to Home\nbefore run..");
        msg.exec();
        return false;
    }

    if(!system->isLock())
    {
        msg.msgInfo(MSG_FORBID,"critical","Unauthorized..");
        msg.exec();

        return false;
    }

    if((system->getMode() != TEACH_AUTO))
    {
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
        msg.exec();

        return false;
    }

    if(!system->isServo())
    {
        msg.msgInfo(MSG_FORBID, "critical", "Servo is turned off..");
        msg.exec();

        return false;
    }

    return true;
}

void GeneralMotion::setAdd()
{
    QString setMsg;
    QString motion, cur_cmd, station, slot, arm, dual, delay, off_z, off_t, fix_z;
    Dlg_Motion_Select dlg;

    if(m_stCurGmSetting.bAdd)
    {
        m_listGmSetting.append(m_stCurGmSetting.stGMSetting);
        m_stCurGmSetting.bAdd = false;

        if(m_stCurGmSetting.stGMSetting.nMotion >= GM_PICK && m_stCurGmSetting.stGMSetting.nMotion<=GM_MAP)
        {
            motion = getCommand(m_stCurGmSetting.stGMSetting.nMotion);
            cur_cmd = "cur_cmd: " + QString :: number(m_stCurGmSetting.stGMSetting.nCmd);
            station = "Station: " + QString::number(m_stCurGmSetting.stGMSetting.nStation);
            slot = "Slot: " + QString::number(m_stCurGmSetting.stGMSetting.nSlot);
            arm = dlg.ArmToString(m_stCurGmSetting.stGMSetting.nArm);
            dual = dlg.DualToString(m_stCurGmSetting.stGMSetting.nDual);

            setMsg = motion + ", "+ cur_cmd + ", " + station + ", " + slot + ", " + arm + ", " + dual;
        }
        else if(m_stCurGmSetting.stGMSetting.nMotion == GM_HOME || m_stCurGmSetting.stGMSetting.nMotion == GM_READY || m_stCurGmSetting.stGMSetting.nMotion == GM_VISION)
        {
            setMsg = getCommand(m_stCurGmSetting.stGMSetting.nMotion);
        }
        else if(m_stCurGmSetting.stGMSetting.nMotion == GM_DELAY)
        {
            setMsg = "DELAY " + QString::number(m_stCurGmSetting.stGMSetting.nDelay);
        }
        else if(m_stCurGmSetting.stGMSetting.nMotion == GM_OFFSET)
        {
            if(m_stCurGmSetting.stGMSetting.dOffT != 0.0f)
            {
                off_t = "T OFFSET: " + QString :: number(m_stCurGmSetting.stGMSetting.dOffT);
            }

            if(m_stCurGmSetting.stGMSetting.dOffZ != 0.0f)
            {
                off_z = "Z OFFSET: " + QString :: number(m_stCurGmSetting.stGMSetting.dOffZ);
            }
            setMsg = off_t + " " + off_z;
        }

        ui->listWidget->addItem(setMsg);

        //ui->listWidget->addItem(getCommand(m_stCurGmSetting.stGMSetting.nMotion));
        ui->listWidget->clearSelection();
        initLabel();
    }
    else
    {
        dlg_messagebox message;
        message.msgInfo(MSG_FORBID, "SETTING", "Please check SETTING");
        message.exec();
        return;
    }
}

void GeneralMotion::setMacro()
{
    dlg_messagebox message;
    QStringList listMacroString;
    GM_SETTING stSetting;
    int listSize = m_listGmSetting.size();

    if(listSize <= 0)
    {
        message.msgInfo(MSG_FORBID, "macro", "There is no macro content.");
        message.exec();
        return;
    }

    for(int i = 0; i < listSize; i++)
    {
        stSetting = m_listGmSetting[i];

        if(stSetting.nMotion == GM_DELAY)
        {
            listMacroString.append(tr("; =================> DELAY SETTING"));
            listMacroString.append(tr("WaitTime %1").arg(stSetting.nDelay));
        }
        else if(stSetting.nMotion == GM_OFFSET)
        {
            listMacroString.append(tr("; =================> OFFSET SETTING"));
            listMacroString.append(tr("Break"));
            listMacroString.append(tr("Brake"));
            listMacroString.append(tr("Point #ui_j_point_here = #Here+Joint(%1,%2,0,0,0)").arg(stSetting.dOffZ).arg(stSetting.dOffT));
            listMacroString.append(tr("MoveJ #ui_j_point_here"));
            listMacroString.append(tr("Break"));
            listMacroString.append(tr("Brake"));
        }
        else if(stSetting.nMotion == GM_VISION)
        {
            listMacroString.append(tr("; =================> MEASURE VISION"));
            listMacroString.append(tr("Call %1").arg(DEF_MACRO_VISION));
        }
        else if(stSetting.nMotion == GM_HOME)
        {
            listMacroString.append(tr("; =================> MOVE HOME"));
            listMacroString.append(tr("Call %1").arg(DEF_MACRO_HOME));
        }
        else if(stSetting.nMotion == GM_READY)
        {
            listMacroString.append(tr("; =================> MOVE SAFE POSE"));
            listMacroString.append(tr("Call %1").arg(DEF_MACRO_SAFEPOSE));
        }
        else if(stSetting.nMotion == GM_PICK || stSetting.nMotion == GM_PLACE
                || stSetting.nMotion == GM_WAIT || stSetting.nMotion == GM_EXT
                || stSetting.nMotion == GM_RET || stSetting.nMotion == GM_UP
                || stSetting.nMotion == GM_DOWN || stSetting.nMotion == GM_TEACH
                || stSetting.nMotion == GM_MAP)

        {
            listMacroString.append(tr("; =================> MOVE GOTO %1").arg(getCommand(stSetting.nMotion)));
            listMacroString.append(tr("%1 = %2 ; STATION NUBER").arg(VAR_STNPARAM_STNNO).arg(stSetting.nStation));
            listMacroString.append(tr("%1 = %2 ; SLOT NUMBER").arg(VAR_MOTION_SLOTNUM).arg(stSetting.nSlot));
            listMacroString.append(tr("%1 = %2 ; 0:LOWER, 1:UPPER").arg(VAL_MOTION_CURRENTARM).arg((int)stSetting.nArm));
            listMacroString.append(tr("%1 = %2 ; 0:SINGLE, 1:DUAL").arg(VAR_MOTION_CURRENTDUAL).arg((int)stSetting.nDual));
            listMacroString.append(tr("%1 = %2 ; 0:PICK, 1:PLACE").arg(VAR_MOTION_CURRENTCMD).arg(stSetting.nCmd));

            if(stSetting.nMotion == GM_PICK)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_PICK));
            }
            else if(stSetting.nMotion == GM_PLACE)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_PLACE));
            }
            else if(stSetting.nMotion == GM_WAIT)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_WAITPOS));
            }
            else if(stSetting.nMotion == GM_EXT)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_EXTEND));
            }
            else if(stSetting.nMotion == GM_UP)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_UP));
            }
            else if(stSetting.nMotion == GM_DOWN)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_DOWN));
            }
            else if(stSetting.nMotion == GM_RET)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_RETRACT));
            }
            else if(stSetting.nMotion == GM_TEACH)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_TEACH));
            }
            else if(stSetting.nMotion == GM_MAP)
            {
                listMacroString.append(tr("Call %1").arg(DEF_MACRO_MAP));
            }
        }
    }

    if(nrobo->setProgramSteps(DEF_MACRO_GENERALMOTION, listMacroString) == 0)
    {
        nrobo->saveProgram(DEF_MACRO_GENERALMOTION);

        message.msgInfo(MSG_INFORM, "variable save", "Save Completed");
        message.exec();
    }
}

void GeneralMotion::setCurSetting()
{
    QString strTemp;

    initLabel();
    ui->label_comm->setText(getCommand(m_stCurGmSetting.stGMSetting.nMotion));
    if(m_stCurGmSetting.stGMSetting.nMotion==GM_DELAY && m_stCurGmSetting.stGMSetting.nDelay > 0)
    {
        ui->label_delay->setText(QString::number(m_stCurGmSetting.stGMSetting.nDelay));
        return;
    }
    else if(m_stCurGmSetting.stGMSetting.nMotion==GM_VISION)
    {
        ui->label_comm->setText(getCommand(m_stCurGmSetting.stGMSetting.nMotion));        
        return;
    }
    else if((m_stCurGmSetting.stGMSetting.nMotion==GM_OFFSET) && (m_stCurGmSetting.stGMSetting.dOffZ != 0.0f || m_stCurGmSetting.stGMSetting.dOffT != 0.0f))
    {
        if(m_stCurGmSetting.stGMSetting.dOffZ != 0.0f)
        {
            strTemp = QString("%1 mm").arg(m_stCurGmSetting.stGMSetting.dOffZ);
            ui->label_offset_z->setText(strTemp);
        }
        if(m_stCurGmSetting.stGMSetting.dOffT != 0.0f)
        {
            strTemp = QString("%1 deg").arg(m_stCurGmSetting.stGMSetting.dOffT);
            ui->label_offset_t->setText(strTemp);
        }
        return;
    }

    ui->label_stn->setText(QString::number(m_stCurGmSetting.stGMSetting.nStation));
    ui->label_slot->setText(QString::number(m_stCurGmSetting.stGMSetting.nSlot));   

    if(m_stCurGmSetting.stGMSetting.nDual ==  GM_DUAL)
        ui->label_dual->setText("DUAL");
    else
        ui->label_dual->setText("SINGLE");

    if(m_stCurGmSetting.stGMSetting.nArm == GM_UPPER)
        ui->label_arm->setText("UPPER");
    else
        ui->label_arm->setText("LOWER");

    ui->label_cur_cmd->setText(QString::number(m_stCurGmSetting.stGMSetting.nCmd));

}

void GeneralMotion::setFixZ()
{
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    if(ui->btn_fix_z->isChecked())
    {
        ui->btn_fix_z->setText("ON");

        value.type = CNVAR_FLOAT;
        value.val.f32 = true;
        values.append(value);
    }
    else
    {
        ui->btn_fix_z->setText("OFF");

        value.type = CNVAR_FLOAT;
        value.val.f32 = false;
        values.append(value);
    }

    valNames.append(VAR_GENERAL_FIX_Z_FLAG);
    valNames.append(VAR_GENERAL_FIX_Z_VALUE);

    value.type = CNVAR_FLOAT;
    value.val.f32 = ui->line_fix_z->text().toDouble();
    values.append(value);

    nrobo->setVariables(valNames, values);
}

void GeneralMotion::setFileName(QString strName)
{
    ui->label_motion->setText("Load File : " + strName);
}

void GeneralMotion::setSave(QString strPath, QString strName)
{
    QStringList listSetting;
    QFile file(strPath);
    if(!file.open(QFile::WriteOnly | QFile::Text))
        return;

    QTextStream out(&file);

    listSetting = getCombineSaveSetting();

    for(int i = 0; i < listSetting.size(); i++)
        out << listSetting[i] + "\n";

    file.flush();

    file.close();

    setFileName(strName);

    dlg_messagebox message;
    message.msgInfo(MSG_INFORM, "save", "Motion save complete");
    message.exec();
}

void GeneralMotion::setOpen(QString strPath, QString strName)
{
    QStringList listOpen;
    QFile file(strPath);
    if(!file.open(QFile::ReadOnly | QFile::Text))
        return;

    QString lineStr = "";
    while(!file.atEnd())
    {
        lineStr = file.readLine();

        if(lineStr.trimmed().size() > 0)
            listOpen.append(lineStr.trimmed());
    }

    setCombineSetting(listOpen);

    updateList();
    setMacro();

    setFileName(strName);
}

void GeneralMotion::setCombineSetting(QStringList list)
{
    GM_SETTING stGmSetting;
    int size = list.size();

    if(size > 0)
    {
        m_listGmSetting.clear();
        for(int i = 0; i < size; i++)
        {
            QString strTemp = list[i].mid(list[i].lastIndexOf(":") + 2);

            if(list[i].contains("STATION"))
            {
                stGmSetting.nStation = strTemp.toInt();
            }
            else if(list[i].contains("SLOT"))
            {
                stGmSetting.nSlot = strTemp.toInt();
            }
            else if(list[i].contains("DUAL"))
            {
                stGmSetting.nDual = (GM_DUALARM)strTemp.toInt();
            }
            else if(list[i].contains("ARM"))
            {
                stGmSetting.nArm = (GM_ARM)strTemp.toInt();
            }
            else if(list[i].contains("CMD"))
            {
                stGmSetting.nCmd = strTemp.toInt();
            }
            else if(list[i].contains("MOTION"))
            {
                stGmSetting.nMotion = (GM_MOTION)strTemp.toInt();
            }
            else if(list[i].contains("DELAY"))
            {
                stGmSetting.nDelay = strTemp.toInt();
            }
            else if(list[i].contains("OFFZ"))
            {
                stGmSetting.dOffZ = strTemp.toDouble();
            }
            else if(list[i].contains("OFFT"))
            {
                stGmSetting.dOffT = strTemp.toDouble();
            }
            else if(list[i].contains(";"))
            {
                m_listGmSetting.append(stGmSetting);
            }
        }
    }
}

QStringList GeneralMotion::getCombineSaveSetting()
{
    QStringList retList;
    QString strTemp;

    for(int i = 0; i < m_listGmSetting.size(); i++)
    {
        strTemp = QString("STATION : %1").arg(m_listGmSetting[i].nStation);
        retList.append(strTemp);

        strTemp = QString("SLOT : %1").arg(m_listGmSetting[i].nSlot);
        retList.append(strTemp);

        strTemp = QString("DUAL : %1").arg(m_listGmSetting[i].nDual);
        retList.append(strTemp);

        strTemp = QString("ARM : %1").arg(m_listGmSetting[i].nArm);
        retList.append(strTemp);

        strTemp = QString("CMD : %1").arg(m_listGmSetting[i].nCmd);
        retList.append(strTemp);

        strTemp = QString("MOTION : %1").arg(m_listGmSetting[i].nMotion);
        retList.append(strTemp);

        strTemp = QString("DELAY : %1").arg(m_listGmSetting[i].nDelay);
        retList.append(strTemp);

        strTemp = QString("OFFZ : %1").arg(m_listGmSetting[i].dOffZ);
        retList.append(strTemp);

        strTemp = QString("OFFT : %1").arg(m_listGmSetting[i].dOffT);
        retList.append(strTemp);

        strTemp = QString(";");
        retList.append(strTemp);
    }

    return retList;
}

QString GeneralMotion::getCommand(GM_MOTION idx)
{
    QString strTemp;
    switch(idx)
    {
        case GM_HOME:
            strTemp = "HOME";
        break;

        case GM_READY:
            strTemp = "READY";
        break;

        case GM_PICK:
            strTemp = "PICK";
        break;

        case GM_PLACE:
            strTemp = "PLACE";
        break;

        case GM_WAIT:
            strTemp = "WAIT";
        break;

        case GM_EXT:
            strTemp = "EXTEND";
        break;

        case GM_RET:
            strTemp = "RETRACT";
        break;

        case GM_UP:
            strTemp = "UP";
        break;

        case GM_DOWN:
            strTemp = "DOWN";
        break;

        case GM_TEACH:
            strTemp = "TEACH";
        break;

        case GM_MAP:
            strTemp = "MAP";
        break;

        case GM_VISION:
            strTemp = "VISION";
        break;

        case GM_DELAY:
            strTemp = "DELAY";
        break;

        case GM_OFFSET:
            strTemp = "OFFSET";
        break;

        default:
            strTemp = " ";
        break;
    }

    return strTemp;
}

void GeneralMotion::setRun()
{
    dlg_messagebox msg;

    QString prgName = DEF_MACRO_GENERALMOTION;
    int cycle = 1;

    switch(system->getMacroSt())
    {

        case MACRO_READY:
        case MACRO_PAUSE:
            if(!ckIsMoveable()){
                return;
            }

            if(!system->isSafePose())
            {
                msg.msgInfo(MSG_FORBID, "error",
                                "Move to safe position\nbefore run..");
                msg.exec();
                return;
            }

            cycle = ui->line_destination_cycle->text().toInt();

            if(cycle < 1){
                cycle = -1;
            }

            nrobo->executeProgram(0,prgName,cycle);
            break;

        case MACRO_RUNNING:
            nrobo->holdProgram(0);
            break;

        //case MACRO_PAUSE:
        //    nrobo->continueProgram(0);
        //    break;

        default:
            msg.msgInfo(MSG_FORBID, "critical", "Check connection or login");
            msg.exec();
        break;
    }
}

void GeneralMotion::updateList()
{
    QString setMsg;
    QString motion, cur_cmd, station, slot, arm, dual, delay, off_z, off_t, fix_z;
    Dlg_Motion_Select dlg;

    ui->listWidget->clear();

    for(int i = 0; i < m_listGmSetting.size(); i++)
    {
        setMsg.clear();
        if( (m_listGmSetting[i].nMotion >= GM_PICK) && (m_listGmSetting[i].nMotion <= GM_MAP) )
        {
            qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>> case 1";
            motion = getCommand(m_listGmSetting[i].nMotion);
            cur_cmd = "cur_cmd: " + QString :: number(m_listGmSetting[i].nCmd);
            station = "Station: " + QString::number(m_listGmSetting[i].nStation);
            slot = "Slot: " + QString::number(m_listGmSetting[i].nSlot);
            arm = dlg.ArmToString(m_listGmSetting[i].nArm);
            dual = dlg.DualToString(m_listGmSetting[i].nDual);

            setMsg = motion + ", " + cur_cmd + ", " + station + ", " + slot + ", " + arm + ", " + dual;
        }        
        else if(m_listGmSetting[i].nMotion == GM_HOME || m_listGmSetting[i].nMotion == GM_READY || m_listGmSetting[i].nMotion == GM_VISION )
        {
            qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>> case 2";
            setMsg = getCommand(m_listGmSetting[i].nMotion);
        }
        else if(m_listGmSetting[i].nMotion == GM_DELAY)
        {
            qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>> case 3";
            setMsg = "DELAY " + QString::number(m_listGmSetting[i].nDelay);
        }
        else if(m_listGmSetting[i].nMotion == GM_OFFSET)
        {
            qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>> case 4";
            if(m_listGmSetting[i].dOffT != 0.0f)
            {
                off_t = "T OFFSET: " + QString :: number(m_listGmSetting[i].dOffT);
            }

            if(m_listGmSetting[i].dOffZ != 0.0f)
            {
                off_z = "Z OFFSET: " + QString :: number(m_listGmSetting[i].dOffZ);
            }
            setMsg = off_t + " " + off_z;
        }

        ui->listWidget->addItem(setMsg);
        //ui->listWidget->addItem(getCommand(m_listGmSetting[i].nMotion));
    }
}

void GeneralMotion::onClickedEdit()
{
    if(QWidget* widget = qobject_cast<QWidget*>(sender()))
    {
        Dlg_Numpad numpad;
        if(widget == ui->line_destination_cycle)
        {
            numpad.setMinMaxValue(-1, 999);
            numpad.setPrevValue(ui->line_destination_cycle->text());

            if(numpad.exec() == QDialog::Accepted)
            {
                ui->line_destination_cycle->setText(QString::number((int)numpad.getFValue()));
            }
        }
        else if(widget == ui->line_fix_z)
        {
            numpad.setPrevValue(ui->line_fix_z->text());

            if(numpad.exec() == QDialog::Accepted)
            {
                ui->line_fix_z->setText(QString::number(numpad.getFValue()));
            }
        }
    }
}

void GeneralMotion::onHandleButton()
{
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender()))
    {
        if(btn == ui->btn_list_up)
        {
            int cur_index;
            cur_index = ui->listWidget->currentRow();

            if(cur_index == 0 || cur_index < 0){
                return;
            }

            m_listGmSetting.swap(cur_index,cur_index-1);

            updateList();
            setFileName(" ");
        }
        else if(btn == ui->btn_list_down)
        {
            int cur_index;
            cur_index = ui->listWidget->currentRow();

            if(cur_index >= (ui->listWidget->count()-1) || cur_index < 0){
                return;
            }

            m_listGmSetting.swap(cur_index,cur_index+1);

            updateList();
            setFileName(" ");
        }
        else if(btn == ui->btn_remove)
        {
            int cur_index;
            if(ui->listWidget && ui->listWidget->count() > 0)
            {
                cur_index = ui->listWidget->currentRow();
                if(cur_index == -1)
                {
                    return;
                }
                else
                {
                    m_listGmSetting.removeAt(cur_index);
                }

                updateList();
                setFileName(" ");
            }
        }
        else if(btn == ui->btn_clear)
        {
            m_listGmSetting.clear();
            ui->listWidget->clear();
            setFileName(" ");
        }
        else if(btn == ui->btn_run)
        {
            setRun();
        }
        else if(btn == ui->btn_stop)
        {
            coreProgStop(0);
        }
        else if(btn == ui->btn_add)
        {
            setAdd();
            setFileName(" ");
        }
        else if(btn == ui->btn_set)
        {
            setMacro();
        }
        else if(btn == ui->btn_load)
        {
            QString strPath = QCoreApplication::applicationDirPath() + "/RaonTec/Motion";
            QDir dir(strPath);
            if(!dir.exists())
                dir.mkdir(strPath);

            Dlg_Open dlg(strPath);
            if(dlg.exec() == QDialog::Accepted)
            {
                QString motionName = dlg.GetSelectedMotion();

                QString strFullPath = strPath + "/" + motionName;
                setOpen(strFullPath, motionName);
            }
        }
        else if(btn == ui->btn_save)
        {
            QString strPath = QCoreApplication::applicationDirPath() + "/RaonTec/Motion";
            QDir dir(strPath);
            if(!dir.exists())
                dir.mkdir(strPath);

            Dlg_Save dlg(strPath);
            if(dlg.exec() == QDialog::Accepted)
            {
                QString saveName;
                saveName = dlg.GetSaveMotion();
                QString strFullPath = strPath + "/" + saveName;
                setSave(strFullPath, saveName);
            }
        }
        else if(btn == ui->btn_fix_z)
        {
            setFixZ();
        }
        else if(btn == ui->btn_setting)
        {
#if 0

            Dlg_Motion_Select dlg;
            if(dlg.exec() == QDialog::Accepted)
            {
                m_stCurGmSetting.bAdd = true;
                m_stCurGmSetting.stGMSetting = dlg.getSetting();
                setCurSetting();
                dlg.deleteLater();
            }
#else
            if(dlgMotionSelect->exec() == QDialog :: Accepted)
            {
                m_stCurGmSetting.bAdd = true;
                m_stCurGmSetting.stGMSetting = dlgMotionSelect->getSetting();
                setCurSetting();
            }
#endif
        }
    }
}

void GeneralMotion::itemChanged(QListWidgetItem* itm)
{
    int nIdx = ui->listWidget->row(itm);
    m_stCurGmSetting.bAdd = false;
    m_stCurGmSetting.stGMSetting = m_listGmSetting[nIdx];

    setCurSetting();
}

void GeneralMotion::onTimer()
{
    ui->line_cur_cycle->setText(QString::number(nrobo->getCurProgramCycle(0)));
}

void GeneralMotion :: initLabel()
{
#if 1
    ui->label_stn->clear();
    ui->label_slot->clear();
    ui->label_dual->clear();
    ui->label_arm->clear();
    ui->label_comm->clear();
    ui->label_delay->clear();
    ui->label_offset_z->clear();
    ui->label_offset_t->clear();
#else
    ui->label_stn->setText("");
    ui->label_slot->setText("");
    ui->label_dual->setText("");
    ui->label_arm->setText("");
    ui->label_comm->setText("");
    ui->label_delay->setText("");
    ui->label_offset_z->setText("");
    ui->label_offset_t->setText("");
#endif
}

void GeneralMotion :: offFixZ()
{
    cn_variant value;

    value.type = CNVAR_FLOAT;
    value.val.f32 = false;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, VAR_GENERAL_FIX_Z_FLAG, value, true);
}

//2025_01_23_shha SpeedTable
void GeneralMotion :: updatestatus(const MACRO_STATUS &macroStatus)
{
    //qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>>>>>>>";
    switch(macroStatus)
    {
        case MACRO_RUNNING:
            ui->btn_run->setIcon(QIcon(":/icon/resource/pause.png"));
            break;

        default:
            ui->btn_run->setIcon(QIcon(":/icon/resource/play.png"));
    }

    ui->btn_run->setIconSize(QSize(25, 25));
}
