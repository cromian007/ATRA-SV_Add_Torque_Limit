#include "job_test_generalmotion.h"
#include "ui_job_test_generalmotion.h"
#include "dlg_motionset.h"
#include "dlg_number.h"
#include "clickablewidgets.h"
#include "dlg_messagebox.h"
#include <QDebug>
#include <QTimer>

job_test_generalmotion* job_test_generalmotion::m_pInstance = NULL;

job_test_generalmotion* job_test_generalmotion::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_test_generalmotion();
    }

    return m_pInstance;
}

job_test_generalmotion::job_test_generalmotion(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::job_test_generalmotion),
    system(SystemStatus::getInstance())
{
    ui->setupUi(this);

    initButtons();
    initWidgets();

    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                this, SLOT(updateStatus(MACRO_STATUS)));

    connect(this, SIGNAL(resetList()),
            this, SLOT(updateList()));

    curSetting.motion = PICK_MOTION;
    updateMotionSetting(curSetting);

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(ontimer()));
}

job_test_generalmotion::~job_test_generalmotion()
{
    delete ui;
}

void job_test_generalmotion::showEvent(QShowEvent *){
    m_timer->start(500);
}

void job_test_generalmotion::hideEvent(QHideEvent *){
    m_timer->stop();
}

void job_test_generalmotion::ontimer(){
    ui->line_cur_cycle->setText(QString::number(nrobo->getCurProgramCycle(0)));
}

void job_test_generalmotion::initButtons(){

    ui->btn_stn_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_stn_up->setIconSize(QSize(20, 20));
    ui->btn_stn_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_stn_down->setIconSize(QSize(20, 20));
    ui->btn_slot_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_slot_up->setIconSize(QSize(20, 20));
    ui->btn_slot_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_slot_down->setIconSize(QSize(20, 20));
    ui->btn_run->setIcon(QIcon(":/icon/resource/play.png"));
    ui->btn_run->setIconSize(QSize(25, 25));
    ui->btn_stop->setIcon(QIcon(":/icon/resource/stop.png"));
    ui->btn_stop->setIconSize(QSize(25, 25));

    ui->btn_list_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_list_up->setIconSize(QSize(20, 20));
    ui->btn_list_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_list_down->setIconSize(QSize(20, 20));

    connect(ui->btn_stn_up, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));
    connect(ui->btn_stn_down, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));
    connect(ui->btn_slot_up, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));
    connect(ui->btn_slot_down, SIGNAL(clicked()),
            this, SLOT(SetupParameter()));

    connect(ui->btn_settingchange,SIGNAL(clicked()),
            this,SLOT(motionSettingChange()));

    connect(ui->btn_add, SIGNAL(clicked()),
            this, SLOT(setNrun()));
    connect(ui->btn_remove, SIGNAL(clicked()),
            this, SLOT(setNrun()));
    connect(ui->btn_clear, SIGNAL(clicked()),
            this, SLOT(setNrun()));
    connect(ui->btn_save, SIGNAL(clicked()),
            this, SLOT(setNrun()));
    connect(ui->btn_run, SIGNAL(clicked()),
            this, SLOT(setNrun()));
    connect(ui->btn_stop, SIGNAL(clicked()),
            this, SLOT(setNrun()));
    connect(ui->btn_list_up, SIGNAL(clicked()),
            this, SLOT(setNrun()));
    connect(ui->btn_list_down, SIGNAL(clicked()),
            this, SLOT(setNrun()));
}

void job_test_generalmotion::initWidgets(){

    addClickable(&ui->lcdNumber_station);
    addClickable(&ui->lcdNumber_slot);
    addClickable(&ui->line_destination_cycle);

    connect(ui->lcdNumber_station, SIGNAL(clicked()),
                this, SLOT(onEdit()));
    connect(ui->lcdNumber_slot, SIGNAL(clicked()),
                this, SLOT(onEdit()));
    connect(ui->line_destination_cycle, SIGNAL(clicked()),
                this, SLOT(onEdit()));

    setStationNo(1);

    ui->line_destination_cycle->setText("1");
}

void job_test_generalmotion::onEdit(){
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
            else if(widget == ui->line_destination_cycle){
                setCycleNum(numEdit.getFValue());
            }
        }
    }
}

void job_test_generalmotion::setStationNo(int stnNo){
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

void job_test_generalmotion::setSlotNo(int slotNo){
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

void job_test_generalmotion::setCycleNum(int cycleNum){
    if(cycleNum < 1){
        ui->line_destination_cycle ->setText("INF");
    }
    else{
        ui->line_destination_cycle->setText(QString::number(cycleNum));
    }
}

void job_test_generalmotion::SetupParameter(){
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if(btn == ui->btn_stn_up){
            setStationNo(stnNO + 1);
        }

        if(btn == ui->btn_stn_down){
            setStationNo(stnNO - 1);
        }

        if(btn == ui->btn_slot_up){
            setSlotNo(slotNO + 1);
        }

        if(btn == ui->btn_slot_down){
            setSlotNo(slotNO - 1);
        }
    }
}

bool job_test_generalmotion::ckIsMoveable(){

    dlg_messagebox msg;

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

    //2024_10_31_shha
    if(!system->isHome()){
        msg.msgInfo(MSG_FORBID, "error","Move to Home\nbefore run..");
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

void job_test_generalmotion::setNrun(){

    dlg_messagebox msg;
    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_run)
    {

        QString prgName = DEF_MACRO_GENERALMOTION;
        int cycle = 1;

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

                cycle = ui->line_destination_cycle->text().toInt();

                if(cycle < 1){
                    cycle = -1;
                }

                nrobo->executeProgram(0,prgName,cycle);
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

    }
    else if (btn == ui->btn_stop){
        coreProgStop(0);
    }
    else if (btn == ui->btn_add)
    {

        MACRO_INFO info;
        int cur_index;
        int ret;
        cn_variant value;

        cur_index = ui->listWidget->currentRow();

        info.stn_no = ui->lcdNumber_station->intValue();

        //2024_11_18_Shha
        ret = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(info.stn_no), &value);
        if( (ret!=0) || (value.val.f32!=1.0f) )
        {
            msg.msgInfo(MSG_FORBID, "error", "Station not set");
            msg.exec();
            return;
        }
        //end 2024_11_18_shha

        if(ui->lcdNumber_slot->intValue() == 0){
            msg.msgInfo(MSG_FORBID, "ADD", "Not Teached Station!");
            msg.exec();
            return;
        }
        else{
            info.slot_no = ui->lcdNumber_slot->intValue();
        }

        info.motion = curSetting.motion;

#if 1//CURRENT_ROBOT == ROBOT_NO_ATRA_SV
        //2024_08_09_shha
        info.WaferCount = curSetting.WaferCount;    
#endif

        //2024_07_05_shha
        info.masterarm = curSetting.masterarm;
        info.isDual = curSetting.isDualarm;

        if(cur_index < 0){
            infoLst.append(info);
        }
        else{
            infoLst.insert(cur_index+1,info);
        }

        emit resetList();

    }
    else if (btn == ui->btn_list_up){

        int cur_index;
        cur_index = ui->listWidget->currentRow();

        if(cur_index == 0 || cur_index < 0){
            return;
        }

        infoLst.swap(cur_index,cur_index-1);

        emit resetList();

    }
    else if (btn == ui->btn_list_down){

        int cur_index;
        cur_index = ui->listWidget->currentRow();

        if(cur_index == ui->listWidget->count() || cur_index < 0){
            return;
        }

        infoLst.swap(cur_index,cur_index+1);

        emit resetList();

    }
    else if (btn == ui->btn_remove){

        int cur_index;
        cur_index = ui->listWidget->currentRow();

        infoLst.removeAt(cur_index);

        emit resetList();

    }
    else if (btn == ui->btn_clear){
        infoLst.clear();
        ui->listWidget->clear();
    }
    else if (btn == ui->btn_save){

        int listSize = ui->listWidget->count();
        QString str;
        QStringList macroStrLst;
        QStringList element;

        for(int i=0; i<listSize; i++){
            str = ui->listWidget->item(i)->text();

            element = str.split(',');

            macroStrLst.append(tr("%1 = %2").arg(VAR_STNPARAM_STNNO).arg(element[0].remove(0,10)));
            macroStrLst.append(tr("%1 = %2").arg(VAR_MOTION_SLOTNUM).arg(element[1].remove(0,8)));

           //arm
            str.clear();
            str.append(element[2].remove(0,7));
            if(str.contains("UPPER",Qt::CaseInsensitive))
                macroStrLst.append("cur_arm = 1");
            else if(str.contains("LOWER",Qt::CaseInsensitive))
                macroStrLst.append("cur_arm = 0");

            //is dual
            str.clear();
            str.append(element[3].remove(0,1));
            if(str.contains("DUAL",Qt::CaseInsensitive))
                macroStrLst.append("cur_dual = 1");
            else //if(str.contains("LOWER",Qt::CaseInsensitive))
                macroStrLst.append("cur_dual = 0");

            //macroStrLst.append(tr("%1 = %2").arg(VAR_MOTION_CURRENTDUAL).arg(element[4].remove(0,7)));

            //2024_09_02_shha debug:element[2] => element[3]
            if(element[4].contains("PICK",Qt::CaseInsensitive))
            {
                macroStrLst.append(tr("Call %1").arg(DEF_MACRO_PICK));
            }
            else if(element[4].contains("PLACE",Qt::CaseInsensitive))
            {
                macroStrLst.append(tr("Call %1").arg(DEF_MACRO_PLACE));
            }

            //2024_08_09_shha
            macroStrLst.append(tr("%1 = %2").arg(VAR_SET_WAFER_HANDLING_NUM).arg(element[5].remove(0,12)));
        }

        if(nrobo->setProgramSteps(DEF_MACRO_GENERALMOTION,macroStrLst) == 0)
        {
            nrobo->saveProgram(DEF_MACRO_GENERALMOTION);

            msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
            msg.exec();
        }
    }
}

void job_test_generalmotion::updateList()
{

    QListWidget* lstwid = ui->listWidget;
    QString str;
    QStringList strlst;

    lstwid->clear();

    for(int i=0; i<infoLst.size(); i++)
    {
        str.clear();
        str = "Station : " + QString::number(infoLst[i].stn_no);
        str = str + ", Slot : " + QString::number(infoLst[i].slot_no);

        //2024_09_03_shha
        //master arm
        if(infoLst[i].masterarm==UPPER_ARM)
            str = str + ", Arm : UPPER";
        else
            str = str + ", Arm : LOWER";

        //single/dual
        if(infoLst[i].isDual==DUAL_ARM)
            str = str + ", DUAL";
            else
            str = str + ", SINGLE";

        //motion
        if(infoLst[i].motion == PICK_MOTION)
            str = str + ", PICK";
        else
            str = str + ", PLACE";
        //end 2024_09_03_shha

#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
        //2024_08_09_shha
        str = str + ", WaferCnt : " + QString::number( infoLst[i].WaferCount );
#endif

        strlst.append(str);
    }

    lstwid->addItems(strlst);

}

void job_test_generalmotion::updateStatus(const MACRO_STATUS &macroStatus){
    switch(macroStatus){
        case MACRO_RUNNING:
            ui->btn_run->setIcon(QIcon(":/icon/resource/pause.png"));
            break;

        default:
            ui->btn_run->setIcon(QIcon(":/icon/resource/play.png"));
    }

    ui->btn_run->setIconSize(QSize(25, 25));
}

void job_test_generalmotion::updateMotionSetting(MOTION_SET set){

    switch (set.motion) {
        case PICK_MOTION:
            ui->label_motion->setText("PICK");
            curSetting.motion = PICK_MOTION;
            break;
        case PLACE_MOTION:
            ui->label_motion->setText("PLACE");
            curSetting.motion = PLACE_MOTION;
            break;
//        case SWAP_MOTION:
//            ui->label_motion->setText("SWAP");
//            curSetting.motion = SWAP_MOTION;
//            break;
        default:
            break;
    }

    //master arm
    switch (set.masterarm) {
        case LOWER_ARM:
            ui->label_arm->setText("LOWER");
            curSetting.masterarm = LOWER_ARM;
            break;
        case UPPER_ARM:
            ui->label_arm->setText("UPPER");
            curSetting.masterarm = UPPER_ARM;
            break;
        default:
            break;
    }

    //dual
    switch (set.isDualarm) {
        case DUAL_ARM:
            ui->label_dual->setText("DUAL");
            curSetting.isDualarm = DUAL_ARM;
            break;
        case SINGLE_ARM:
            ui->label_dual->setText("SINGLE");
            curSetting.isDualarm = SINGLE_ARM;
            break;
        default:
            break;
    }

#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    //2024_08_09_shha
    ui->label_WaferCount->setText(QString::number(curSetting.WaferCount));
#endif

}

void job_test_generalmotion::motionSettingChange(){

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
