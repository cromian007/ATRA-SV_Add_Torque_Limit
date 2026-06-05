#include "job_teach_mapping.h"
#include "ui_job_teach_mapping.h"

#include <math.h>
#include <QDebug>

#include "clickablewidgets.h"
#include "dlg_number.h"

job_teach_mapping* job_teach_mapping::instance = NULL;

job_teach_mapping* job_teach_mapping::getInstance(){
    if(instance == NULL){
        instance = new job_teach_mapping();
    }

    return instance;
}

job_teach_mapping::job_teach_mapping(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::job_teach_mapping), system(SystemStatus::getInstance())
{
    ui->setupUi(this);

    isMapRun=false;
    isMapTeachRun=false;

    initWidgets();

    initBtns();
    updateMapStatus();
    updateMapCalStatus();    

    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),this, SLOT(updateStatus(MACRO_STATUS)));

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(ontimer()));
}

job_teach_mapping::~job_teach_mapping()
{
    delete ui;
}

void job_teach_mapping::initBtns()
{
    ui->pbStnUp->setIcon(QIcon(":/icon/resource/up.png"));
    ui->pbStnDown->setIcon(QIcon(":/icon/resource/down.png"));

    ui->btn_mapping_start->setIcon(QIcon(":/icon/resource/play.png"));
    ui->btn_mapping_start->setIconSize(QSize(25, 25));
    ui->btn_mapping_stop->setIcon(QIcon(":/icon/resource/stop.png"));
    ui->btn_mapping_stop->setIconSize(QSize(25, 25));

    ui->btn_mapcal_start->setIcon(QIcon(":/icon/resource/play.png"));
    ui->btn_mapcal_start->setIconSize(QSize(25, 25));
    ui->btn_mapcal_stop->setIcon(QIcon(":/icon/resource/stop.png"));
    ui->btn_mapcal_stop->setIconSize(QSize(25, 25));

    connect(ui->pbStnUp, SIGNAL(clicked(bool)), this, SLOT(onBtnClicked()));
    connect(ui->pbStnDown, SIGNAL(clicked(bool)), this, SLOT(onBtnClicked()));

    //map cal
    connect(ui->btn_mapcal_start, SIGNAL(clicked(bool)), this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_mapcal_stop, SIGNAL(clicked(bool)), this, SLOT(onTeachBtnClicked()));
    connect(ui->btn_mapcal_save, SIGNAL(clicked(bool)), this, SLOT(onTeachBtnClicked()));

    //mapping
    connect(ui->btn_mapping_start, SIGNAL(clicked(bool)), this, SLOT(on_mapBtn()));
    connect(ui->btn_mapping_stop, SIGNAL(clicked(bool)), this, SLOT(on_mapBtn()));

}

void job_teach_mapping::initWidgets()
{
    addEdit(&ui->lcdStnNo);

    connect(this, SIGNAL(stnChanged()), this, SLOT(updateMapData()));
    setStnNo(1);
}

void job_teach_mapping::showEvent(QShowEvent *)
{
    m_timer->start(500);
}

void job_teach_mapping::hideEvent(QHideEvent *)
{
    m_timer->stop();
}

void job_teach_mapping::ontimer()
{
    if( (system->getMode() != TEACH_AUTO))
    {
        ui->btn_mapcal_start->setEnabled(false);
        ui->btn_mapping_start->setEnabled(false);

        ui->btn_mapcal_stop->setEnabled(false);
        ui->btn_mapping_stop->setEnabled(false);

    }
    else
    {
        ui->btn_mapcal_start->setEnabled(true);
        ui->btn_mapping_start->setEnabled(true);

        ui->btn_mapcal_stop->setEnabled(true);
        ui->btn_mapping_stop->setEnabled(true);
    }
}

void job_teach_mapping::addEdit(QLineEdit **body)
{
    addClickable(body);

    connect((*body), SIGNAL(clicked()), this, SLOT(onNumEdit()));
}

void job_teach_mapping::addEdit(QLCDNumber **body)
{
    addClickable(body);

    connect((*body), SIGNAL(clicked()), this, SLOT(onNumEdit()));
}

void job_teach_mapping::onNumEdit(){

    QWidget* widget = qobject_cast<QWidget*>(sender());
    QLineEdit* edit = qobject_cast<QLineEdit*>(widget);
    dlg_number numDlg(this);
    int cur_stn = ui->lcdStnNo->value();

    numDlg.setModal(true);
    numDlg.autoPosition(widget);

    if(numDlg.exec() == QDialog::Accepted)
    {
        float fValue = numDlg.getFValue(), display;
        int iValue = fValue;
        QString str;

        if(widget == ui->lcdStnNo)
        {
            setStnNo(iValue);
        }       
        else if(edit){
            edit->setText(floatFormString(fValue));
        }

    }
}

void job_teach_mapping::setStnNo(int stnNo){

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

void job_teach_mapping::onBtnClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    //if(system->getMode() == TEACH_REMOTE)
    //   return;

    if(btn == ui->pbStnDown)
    {
        setStnNo(--curStn);
    }
    else if(btn == ui->pbStnUp)
    {
        setStnNo(++curStn);
    }

}

void job_teach_mapping::updateMapCalStatus()
{
    QTableWidget* table = ui->tblwgt_MapCalResult;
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
    unsigned int rowSize=4;
    float numFloatParam ;
    int numIntParam ;

    int stnNo=curStn;
    dlg_messagebox msg;
    QStringList data_list;
    bool ret=false;

    columnLabel.clear();
    columnLabel.append("BOTTOM");
    columnLabel.append("MIDDLE");
    columnLabel.append("TOP");
    columnSize = columnLabel.size();

    rowLabel.clear();
    rowLabel.append("Up Pos");
    rowLabel.append("Dn Pos");
    rowLabel.append("Thick");
    rowLabel.append("Center");
    rowSize = rowLabel.size();

    MapCalData.stnNo=stnNo;

    table->clear();    
    table->setColumnCount(columnSize);
    table->setRowCount(rowSize);
    table->setHorizontalHeaderLabels(columnLabel);
    table->setVerticalHeaderLabels(rowLabel);
    ui->btn_mapcal_save->setDisabled(true);

#if (QT_VERSION < 0x050000)
        table->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setResizeMode(QHeaderView::ResizeToContents);
#else
        table->horizontalHeader()->
                    setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
#endif

    //////////////////////////////////////BOTTOM////////////////////////////////////////////
    valNames.clear();
    values.clear();
    data_list.clear();
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_CENTER).arg(stnNo));

    if( (nrobo->getVariables(valNames, values))!= 0 )   ret=false;
    else    ret=true;

    for(unsigned int i=0; i<rowSize; i++)
    {
        if(ret==false)
        {
             data_list.append("-");
             continue;
        }

        MapCalData.bot[i]=value = values.front();
        strForm=valueToString(2, MapCalData.bot[i]);
        data_list.append(strForm);
        values.pop_front();
    }
    dataLst.append(data_list);    

    /////////////////////////////////////MIDDLE//////////////////////////////////////
    valNames.clear();
    values.clear();
    data_list.clear();
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_CENTER).arg(stnNo));

    if( (nrobo->getVariables(valNames, values))!= 0 )   ret=false;
    else    ret=true;

    for(unsigned int i=0; i<rowSize; i++)
    {
        if(ret==false)
        {
             data_list.append("-");
             continue;
        }
        MapCalData.mid[i]=value = values.front();
        strForm=valueToString(2, MapCalData.mid[i]);
        data_list.append(strForm);
        values.pop_front();
    }
    dataLst.append(data_list);

    ////////////////////////////////////////TOP/////////////////////////////////////////
    valNames.clear();
    values.clear();
    data_list.clear();
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_CENTER).arg(stnNo));

    if( (nrobo->getVariables(valNames, values))!= 0 )   ret=false;
    else    ret=true;

    ////top
    for(unsigned int i=0; i<rowSize; i++)
    {
        if(ret==false)
        {
             data_list.append("-");
             continue;
        }
        MapCalData.top[i]=value = values.front();
        strForm=valueToString(2, MapCalData.top[i]);
        data_list.append(strForm);
        values.pop_front();
    }
    dataLst.append(data_list);

    //////////////////////display table////////////////////////////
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
}

void job_teach_mapping::updateMapStatus()
{

    QTableWidget* table = ui->tableWidget;
    QTableWidgetItem* item;
    QList<QList<QTableWidgetItem*> > itemLst;

    QStringList columnLabel;
    QStringList rowLabel;

    QList<QStringList> dataLst;
    QStringList slotLst;
    QStringList StatusLst;
    QStringList thickLst;
    QStringList center;
    QStringList wtow;

    QString valName;    
    QString strForm;

    cn_variant value;

    unsigned int columnSize, rowSize;
    float numFloatParam ;
    int numIntParam ;
    int slot, ret=0;

    columnLabel.clear();
    columnLabel.append("Slot");         //1
    columnLabel.append("Status");       //2     //#define VAR_MAP_WAFER_STATUS        "map_station_stat[slot]"
    columnLabel.append("Thick");        //      //#define VAR_MAP_WAFER_THICKNESS     "map_thickness[slot]"
    columnLabel.append("center");              //#define VAR_MAP_WAFER_CENTER        "ui_map_wfr_center[%1]" //[slot]
    columnLabel.append("Wtow");                 //#define VAL_MAP_WAFER_WTOW          "ui_map_wfr_wtow[%1]"   //[slot]
    columnSize = columnLabel.size();

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(curStn);
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0)
        return;

    rowSize = (unsigned int)value.val.f32;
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
    if(rowSize < 1) return;

    for(unsigned int i=0; i<rowSize; i++)
    {
        slot = ((curStn-1)*100) +i+1;

        /////////////////////////////////////////////////////////////////////////////////////
        //status : VAR_MAP_WAFER_STATUS
        slotLst.append(tr("%1").arg(i+1));

        /////////////////////////////////////////////////////////////////////////////////////
        //status : VAR_MAP_WAFER_STATUS
        ret = nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_STATUS).arg(slot), &value);
        if(ret!=0)
            strForm = " ";
        else
        {
            if(isnan(value.val.f32))
                strForm = "-";
            else
            {
                if((int)value.val.f32 == 0)
                    strForm = "X";
                else if((int)value.val.f32 == 1)
                    strForm = "O";
                else if((int)value.val.f32 == 2)
                    strForm = "DB";
                else if((int)value.val.f32 == 4)
                    strForm = "CR";
                else
                    strForm = "X";

            }
        }
        StatusLst.append(strForm);
        //////////////////////////////////////////////////////////////////////////////////////////
        //thickness : VAR_MAP_WAFER_THICKNESS
        ret = nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_THICKNESS).arg(slot), &value);
        if(ret!=0)
            strForm = " ";
        else
        {
            if(isnan(value.val.f32))
                strForm = "-";
            else
                strForm=valueToString(2, value);
        }
        thickLst.append(strForm);

        /////////////////////////////////////////////////////////////////////////////////////
        //center : VAR_MAP_WAFER_CENTER
        ret = nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_CENTER).arg(slot), &value);
        if(ret!=0)
            strForm = " ";
        else
        {
            if(isnan(value.val.f32))
                strForm = "-";
            else
                strForm=valueToString(2, value);
        }
        center.append(strForm);
        /////////////////////////////////////////////////////////////////////////////////////
        //wtow : VAR_MAP_WAFER_WTOW
        ret = nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_WTOW).arg(slot), &value);
        if(ret!=0)
            strForm = " ";
        else
        {
            if(isnan(value.val.f32))
                strForm = "-";
            else
                strForm=valueToString(2, value);
        }
        wtow.append(strForm);
        //

    }//end for(unsigned int i=0; i<rowSize; i++)
    ////////////////////////////////////////////
    dataLst.append(slotLst);
    dataLst.append(StatusLst);
    dataLst.append(thickLst);
    dataLst.append(center);
    dataLst.append(wtow);

    ////////////////////////////////////////////////////////////////////////
    //display table
    for(unsigned int i = 0; i < rowSize; i++)
    {
        for(unsigned int j = 0; j < columnSize; j++)
        {
            QTableWidgetItem *newItem = new QTableWidgetItem(dataLst.at(j).at(i));
            table->setItem(i,j,newItem);
        }
    }

    ////////////////
    table->show();

}

void job_teach_mapping::updateMapData(void)
{
    updateMapCalStatus();
    updateMapStatus();
}

void job_teach_mapping::onTeachBtnClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    dlg_messagebox msg;

    QStringList valNames;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;
    int stnNo, ret;
    QString str;

    if(btn == ui->btn_mapcal_start)
    {
        QString progName = DEF_MACRO_MAP_TEACH;

        valNames.append(VAR_STNPARAM_STNNO);
        value.type = CNVAR_FLOAT;
        value.val.f32 = ui->lcdStnNo->intValue();
        values.append(value);

        //2024_11_18_Shha
        stnNo = (int)value.val.f32;
        int ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value);
        if( (ret!=0) || (value.val.f32!=1.0f) )
        {
            str.sprintf("%d Station not set", stnNo);
            msg.msgInfo(MSG_FORBID, "error", str);
            msg.exec();
            return;
        }

        ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNo), &value);
        if( (ret!=0) || (value.val.f32!=1.0f) )
        {
            str.sprintf("%d Station Mapping not set", stnNo);
            msg.msgInfo(MSG_FORBID, "error", str);
            msg.exec();
            return;
        }

        if(nrobo->findProgram(progName) == false)
        {
            msg.msgInfo(MSG_FORBID, "error", "The map_teach program does not exist.");
            msg.exec();
            return;
        }
        //end 2024_11_18_shha

        valNames.append(VAR_STNPARAM_NUMSLOT);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 1;
        values.append(value);

        nrobo->setVariables(valNames, values);

        if((system->getMacroSt() == MACRO_RUNNING) && (isMapTeachRun==false))
        {
            msg.msgInfo(MSG_FORBID, "critical", "Wait for Macro Stop");
            msg.exec();
            return;
        }

        if((system->getMode() != TEACH_AUTO))
        {
            msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
            msg.exec();
            return;
        }

        if(!system->isServo())
        {
            msg.msgInfo(MSG_FORBID, "critical", "Servo is turned off");
            msg.exec();
            return;
        }       

        switch(system->getMacroSt())
        {
            case MACRO_READY:
                //if(!system->isSafePose()){
                //    msg.msgInfo(MSG_FORBID, "error", "Move to safe position\nbefore run..");
                //    msg.exec();
                //    return;
                //}

                //2024_10_31_shha
                if(!system->isHome())
                {
                    msg.msgInfo(MSG_FORBID, "error","Move to Home\nbefore run..");
                    msg.exec();
                    return;
                }

                ret = nrobo->executeProgram(0, progName, 1);
                isMapTeachRun=true;

                //qDebug(">>>>>> %s program exec ret %d", Q_FUNC_INFO, ret);
                break;

            case MACRO_RUNNING:
                isMapTeachRun=false;
                nrobo->holdProgram(0);

                msg.msgInfo(MSG_INFORM, "STOP","Map Calibration HOLD!!!!");
                msg.exec();

                break;

            case MACRO_PAUSE:
                nrobo->continueProgram(0);
                isMapTeachRun=true;
                break;

            default:
                return;
        }
    }
    else if(btn == ui->btn_mapcal_stop)
    {
        isMapTeachRun=false;
        coreProgStop(0);

        msg.msgInfo(MSG_INFORM, "STOP","Map Calibration STOP!!!!");
        msg.exec();
    }
    else if(btn == ui->btn_mapcal_save)
    {
         if( system->getMode() != TEACH_AUTO )
         {
             msg.msgInfo(MSG_WARNING, "WARNING", "Turn to switches auto!!");
             msg.exec();
             return;
         }

         mapcalsave();

    }

}

void job_teach_mapping::updateStatus(const MACRO_STATUS &macroStatus)
{
    dlg_messagebox msg;
    QString pgm;

    switch(macroStatus)
    {
        case MACRO_RUNNING:
            if(isMapRun==true)              ui->btn_mapping_start->setIcon(QIcon(":/icon/resource/stop.png"));
            else if(isMapTeachRun==true)    ui->btn_mapcal_start->setIcon(QIcon(":/icon/resource/pause.png"));
            break;

        default:
            ui->btn_mapping_start->setIcon(QIcon(":/icon/resource/play.png"));
            ui->btn_mapcal_start->setIcon(QIcon(":/icon/resource/play.png"));

            if(isMapRun == true)
            {
                isMapRun = false;
                if(nrobo->isError())
                {
                    msg.msgInfo(MSG_FORBID, "Not Saved", "Map Operation is not Completed.\nPlease Check error\n(Please check 'Map calibration is Done')");
                    msg.exec();
                    break;
                }
                else
                {
                    nrobo->saveVariable();
                    msg.msgInfo(MSG_INFORM, "Saved", "Map Operation is Completed");
                    msg.exec();
                    updateMapStatus();
                }
            }
            else if(isMapTeachRun == true)
            {
                if(nrobo->isError())
                {
                    isMapTeachRun = false;
                    msg.msgInfo(MSG_FORBID, "Error", "Map Calibration is not Completed.\nPlease Check error");
                    msg.exec();
                    break;
                }
                else
                {
                    isMapTeachRun = false;
                    msg.msgInfo(MSG_INFORM, "Comp", "Map Calibration is Completed");
                    msg.exec();
                    updateMapCalStatus();
                    ui->btn_mapcal_save->setDisabled(false);
                }
            }
            else
            {
                //2024_09_27_shha at remote mode, job->test->cycle run mode
                QString macroName;
                macroName = nrobo->getCurProgramName(0);
                //qDebug(">>>>>>>>>>>> %s Loaded Macro %s", Q_FUNC_INFO, macroName.toLocal8Bit().data());

                if(macroName == "map")
                {
                    //qDebug(">>>>>>>>>>>> %s Loaded Macro %s case 1111111111111", Q_FUNC_INFO, macroName.toLocal8Bit().data());
                    updateMapStatus();
                }
                else if(macroName == "map_teach")
                {
                    //qDebug(">>>>>>>>>>>> %s Loaded Macro %s case 2222222222222", Q_FUNC_INFO, macroName.toLocal8Bit().data());
                    updateMapCalStatus();
                }

            }

        break;
    }

    ui->btn_mapping_start->setIconSize(QSize(25, 25));

}

bool job_teach_mapping ::ckIsMoveable()
{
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

    if(slotNO == 0)
    {
        msg.msgInfo(MSG_FORBID, "error",tr("Please choose\nthe slot number!"));
        msg.exec();

        return false;
    }

    return true;
}

void job_teach_mapping :: on_mapBtn()
{

    QString Pgname;
    dlg_messagebox msg;
    QStringList valNames;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;
    QString str;

    unsigned int stnNo;
    unsigned int slotNo = 1;

    float isTeach = 0;    
    int ret;

    slotNO=slotNo;
    stnNo = ui->lcdStnNo->intValue();    

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender()))

    if(btn == ui->btn_mapping_start)
    {
        switch(system->getMacroSt())
        {

            case MACRO_READY:
                Pgname = DEF_MACRO_MAP;
                /*
                if(!ckIsMoveable())
                {
                    return;
                }

                if(!system->isSafePose()){
                    msg.msgInfo(MSG_FORBID, "error", "Move to safe position\nbefore run..");
                    msg.exec();
                    return;
                }
                */
                //2024_11_18_Shha
                ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value);
                if( (ret!=0) || (value.val.f32!=1.0f) )
                {
                    str.clear();
                    str.sprintf("%d Station not set", stnNo);
                    msg.msgInfo(MSG_FORBID, "error", str);
                    msg.exec();
                    return;
                }

                ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNo), &value);
                if( (ret!=0) || (value.val.f32!=1.0f) )
                {
                    str.clear();
                    str.sprintf("%d Station Mapping not set", stnNo);
                    msg.msgInfo(MSG_FORBID, "error", str);
                    msg.exec();
                    return;
                }

                if(nrobo->findProgram(Pgname) == false)
                {
                    msg.msgInfo(MSG_FORBID, "error", "The map program does not exist.");
                    msg.exec();
                    return;
                }

                //end 2024_11_18_shha

                isTeach = 0;
                isMapRun = true;

                valNames.append(VAR_STNPARAM_STNNO);
                value.type = CNVAR_FLOAT;
                value.val.f32 = stnNo;
                values.append(value);

                valNames.append(VAR_MOTION_SLOTNUM);
                value.type = CNVAR_FLOAT;
                value.val.f32 = slotNo;
                values.append(value);
                nrobo->setVariables(valNames, values);

                str.sprintf("%d station Mapping opperation will check all slots", stnNo);
                msg.msgInfo(MSG_INFORM, "INFORMATION", str);
                msg.exec();

                nrobo->executeProgram(0, Pgname,1);
                break;

            case MACRO_RUNNING:
                nrobo->holdProgram(0);

                msg.msgInfo(MSG_INFORM, "STOP","Mapping HOLD!!!!");
                msg.exec();
                break;

            case MACRO_PAUSE:
                nrobo->continueProgram(0);
                break;

            default:
                msg.msgInfo(MSG_FORBID, "critical", "Check connection or login");
                msg.exec();
            break;
        }   //end switch(system->getMacroSt())
    }       //end if(btn == ui->btn_mapping_start)
    else if(btn == ui->btn_mapping_stop)
    {
        isMapRun=false;
        coreProgStop(0);

        msg.msgInfo(MSG_INFORM, "STOP","Mapping STOP!!!!");
        msg.exec();
    }

    return;
}

void job_teach_mapping :: mapcalsave()
{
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
    unsigned int rowSize=4;
    float numFloatParam ;
    int numIntParam ;

    int stnNo;
    dlg_messagebox msg;
    QStringList data_list;

    stnNo = MapCalData.stnNo;

    //bottom
    valNames.clear();
    values.clear();
    data_list.clear();
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_CENTER).arg(stnNo));

    ////bottom
    for(unsigned int i=0; i<rowSize; i++)
    {
        values.append(MapCalData.bot[i]);
    }
    nrobo->setVariables(valNames, values);

    //mid
    valNames.clear();
    values.clear();
    data_list.clear();
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_CENTER).arg(stnNo));

    ////mid
    for(unsigned int i=0; i<rowSize; i++)
    {
        values.append(MapCalData.mid[i]);
    }
    nrobo->setVariables(valNames, values);


    //top
    valNames.clear();
    values.clear();
    data_list.clear();
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_CENTER).arg(stnNo));
    for(unsigned int i=0; i<rowSize; i++)
    {
        values.append(MapCalData.top[i]);
    }
    nrobo->setVariables(valNames, values);


    nrobo->saveVariable();
    valNames.clear();
    values.clear();

    msg.msgInfo(MSG_INFORM, "save", "save complete");
    msg.exec();

    ui->btn_mapcal_save->setDisabled(true);
}

////////////////////////////////////////////////////////////////////////////////////
QString job_teach_mapping::valueToString(int mode, cn_variant value)
{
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
            if((value.type == CNVAR_FLOAT) && (!isnan(value.val.f32)))
            {
                retVal = floatFormString(value.val.f32);
            }
            break;

        case 3:
            if((value.type == CNVAR_FLOAT) && (!isnan(value.val.f32)))
            {
                retVal = QString::number((int)value.val.f32);
            }
            break;

        default:
            break;
    }

    return retVal;
}

QString job_teach_mapping::floatFormString(float num)
{
    QString retVal;

    return retVal.sprintf("%.2f", num);
}
