#include "form_main.h"
#include "ui_form_main.h"
#include "mainwindow.h"
#include "dlg_keyboard.h"
#include "dlg_login.h"
#include "dlg_number.h"
#include "dlg_speed_select.h"
#include "userparamter.h"
#include "setupiomanager.h"
#include "dlg_messagebox.h"
#include "define_default.h"

#include <stdio.h>
#include <unistd.h>
#include <QString>
#include <QPushButton>
#include <QDebug>
#include <QUrl>
#include <QTextDocument>

Form_main* Form_main::instance = NULL;

Form_main* Form_main::getInstance(){
    if(instance == NULL){
        instance = new Form_main();
    }

    return instance;
}

Form_main::Form_main(QWidget *parent) :
        QWidget(parent),
        ui(new Ui::Form_main),
        system(SystemStatus::getInstance())
{
    ui->setupUi(this);

    nrobo->MA_setMasterArm((int)LOWER_ARM);
    connect(ui->btn_armshift,SIGNAL(clicked()), this,SLOT(armChange()));

#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    ui->btn_UpWaferStatus->setText("UPPER4");//2025_05_08_shha atra-sv upper arm num
    ui->btn_UpWaferStatus->setGeometry(430, 363, 102,26);

    ui->btn_UpWaferStatus_2->setText("UPPER3");//2025_05_08_shha atra-sv upper arm num
    ui->btn_UpWaferStatus_2->setGeometry(430, 390, 102,26);

    ui->btn_UpWaferStatus_3->setText("UPPER2");//2025_05_08_shha atra-sv upper arm num
    ui->btn_UpWaferStatus_3->setGeometry(430, 417, 102, 26);

    ui->btn_UpWaferStatus_4->setText("UPPER1");//2025_05_08_shha atra-sv upper arm num
    ui->btn_UpWaferStatus_4->setGeometry(430, 444, 102, 26);

    ui->btn_LowWaferStatus->setGeometry(430, 471, 102, 26);

    connect(ui->btn_UpWaferStatus, SIGNAL(clicked()), this, SLOT(setWaferStatus()));
    connect(ui->btn_UpWaferStatus_2, SIGNAL(clicked()), this, SLOT(setWaferStatus()));
    connect(ui->btn_UpWaferStatus_3, SIGNAL(clicked()), this, SLOT(setWaferStatus()));
    connect(ui->btn_UpWaferStatus_4, SIGNAL(clicked()), this, SLOT(setWaferStatus()));
    connect(ui->btn_LowWaferStatus, SIGNAL(clicked()), this, SLOT(setWaferStatus()));
#else
    //2024_06_13_shha
    ui->btn_UpWaferStatus->setGeometry(427, 380, 102, 37);
    ui->btn_LowWaferStatus->setGeometry(427, 440, 102, 37);
    connect(ui->btn_LowWaferStatus, SIGNAL(clicked()), this, SLOT(setWaferStatus()));
    connect(ui->btn_UpWaferStatus, SIGNAL(clicked()), this, SLOT(setWaferStatus()));
    //end 2024_06_13_shha ATRA-SV
#endif

    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(initViewAxis(bool)));
    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(initViewDIO(bool)));
    connect(system, SIGNAL(digitalInputChanged(const cn_ui32*)), this, SLOT(updateDIState(const cn_ui32*)));
    connect(system, SIGNAL(digitalOutputChanged(const cn_ui32*)), this, SLOT(updateDOState(const cn_ui32*)));
    connect(system, SIGNAL(tpWriteRecieved(QStringList, QVector<CNR_TP_MSG_STATUS>)), this, SLOT(printOutputMessage(QStringList, QVector<CNR_TP_MSG_STATUS>)));
    connect(SetupIOManager::getInstance(), SIGNAL(resetList(bool)), this, SLOT(initViewDIO(bool)));

    ui->lab_speed->setAlignment(Qt::AlignCenter);
    ui->btn_mainspeed->setText("EDIT");
    ui->btn_armshift->setText("SHIFT");

    ui->label_masterArm->setStyleSheet("font-weight : bold;");
    ui->label_masterArm->setStyleSheet("color : black;");

//    QTextDocument* pdoc = ui->textEdit->document();

//    pdoc->addResource(QTextDocument::ImageResource, QUrl("warning.png"),
//                        QImage(":/icon/resource/warning_16.png"));
//    pdoc->addResource(QTextDocument::ImageResource, QUrl("info.png"),
//                        QImage(":/icon/resource/info_16.png"));
//    pdoc->addResource(QTextDocument::ImageResource, QUrl("error.png"),
//                        QImage(":/icon/resource/error_16.png"));

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimer()));
}

Form_main::~Form_main(){
    delete ui;
}

void Form_main::showEvent(QShowEvent *)
{
    m_timer->start(200);
}

void Form_main::hideEvent(QHideEvent *){
    m_timer->stop();
}

void Form_main::armChange(){

    dlg_messagebox msg;
    QString valname = VAL_MOTION_CURRENTARM;
    cn_variant val;
    QString str = VAL_MOTION_CURRENTARM;
    float cur_prog_master;
    int cur_jog_master;
    int goal_jog_master;

    QElapsedTimer timer;
    int ms_timeout = 10000;
    timer.start();

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID,"Illegal mode","Switch to Manual mode");
        msg.exec();
        return;
    }

    nrobo->setEnabled(false);
    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,str,&val))
    {

        cur_prog_master = val.val.f32;
        if(cur_prog_master == (float)LOWER_ARM)
        {
            goal_jog_master = UPPER_ARM;
            nrobo->MA_setMasterArm((int)UPPER_ARM);
        }
        else if(cur_prog_master == (float)UPPER_ARM)
        {
            goal_jog_master = LOWER_ARM;
            nrobo->MA_setMasterArm((int)LOWER_ARM);
        }
        else
        {
            goal_jog_master = LOWER_ARM;
            nrobo->MA_setMasterArm((int)LOWER_ARM);
        }

    }

    val.val.f32 =(float)goal_jog_master;
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,str,val,true);
    nrobo->saveVariable();


    nrobo->MA_getMasterArm(cur_jog_master);
    while ( (!timer.hasExpired(ms_timeout))  ){

        nrobo->MA_setMasterArm(goal_jog_master);
        nrobo->MA_getMasterArm(cur_jog_master);

        if((float)goal_jog_master == (float)cur_jog_master){
            break;
        }
    }
    nrobo->setEnabled(true);

    if(timer.hasExpired(ms_timeout)){
        dlg_messagebox msg;
        msg.msgInfo(MSG_INFORM, "JOG SETTING ERROR", "Time Out Error");
        msg.exec();
    }

}

void Form_main::printOutputMessage(QStringList message,
                        QVector<CNR_TP_MSG_STATUS> msgStatus){

    for(int i=0; i < message.length(); i++){

        QListWidgetItem* item = new QListWidgetItem(ui->listWidget);

        switch(msgStatus[i]){
            case CNR_TP_MSG_CLEAR:
                item->setIcon(QIcon(""));
                break;
            case CNR_TP_MSG_ERROR:
                item->setIcon(QIcon(":/icon/resource/error_16.png"));
                break;
            case CNR_TP_MSG_WARNING:
                item->setIcon(QIcon(":/icon/resource/warning_16.png"));
                break;
            case CNR_TP_MSG_INFO:
                item->setIcon(QIcon(":/icon/resource/info_16.png"));
                break;
            default:
                break;
        }

        item->setText(message[i]);
        ui->listWidget->addItem(item);

        while(ui->listWidget->count()>50){
            ui->listWidget->model()->removeRow(0);
        }
    }

    ui->listWidget->scrollToBottom();

}

void Form_main::UpDateStatus(){

    // show current speed
    int speed = nrobo->getOverrideSpeed();    
    QString str = VAL_MOTION_CURRENTARM;
    cn_variant val;
    QString str_cur_arm_state;
    int cur_jog_master;
    float cur_prog_master;
    float* joint;
    ui->lab_speed->setStyleSheet("font-weight : bold;");
    ui->lab_speed->setStyleSheet("color : black;");

#if 0
    switch(speed)
    {
        case DEF_ROBOT_SPEED_LOW :
            ui->lab_speed->setText("LOW");
            break;
        case DEF_ROBOT_SPEED_MID :
            ui->lab_speed->setText("MID");
            break;
        case DEF_ROBOT_SPEED_HIGH :
            ui->lab_speed->setText("HIGH");
            break;
    }
#else
    //2025_01_23_shha SpeedTable
    QString str_speed="";

    if(speed == robot_info.MainSpeedTable.value(LOW_SPEED))        str_speed = "LOW";
    else if(speed == robot_info.MainSpeedTable.value(MID_SPEED))   str_speed = "MID";
    else if(speed == robot_info.MainSpeedTable.value(HIGH_SPEED))  str_speed = "HIGH";

    if(system->getLoginLevel() == DEVELOPER)
    {
        str_speed = QString("%1\n%2%").arg(str_speed).arg(speed);
    }

    ui->lab_speed->setText(str_speed);
    //end 2025_01_23_shha SpeedTable
#endif


    // show current Master Arm
    if(system->getMode() != TEACH_MANUAL)
    {
        ui->btn_armshift->setEnabled(false);
    }
    else
    {
        ui->btn_armshift->setEnabled(true);
    }

    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,str,&val))
    {
        cur_prog_master = val.val.f32;
        nrobo->MA_getMasterArm(cur_jog_master);

        if(cur_prog_master == (float)LOWER_ARM)
        {
//            nrobo->MA_setMasterArm(LOWER_ARM);
//            nrobo->MA_getMasterArm(cur_jog_master);
            ui->label_masterArm->setText("LOWER*");

        }
        else if(cur_prog_master == (float)UPPER_ARM)
        {
//            nrobo->MA_setMasterArm(UPPER_ARM);
//            nrobo->MA_getMasterArm(cur_jog_master);
            ui->label_masterArm->setText("UPPER*");

        }
        else
        {
            ui->label_masterArm->setText("WRONG");
        }
    }

    // show current position
    joint = nrobo->getCurTrans();

    units[0] = "mm";
    units[1] = "mm";
    units[2] = "mm";
    units[3] = "deg";

    if(system->isLogin())
    {
        str.sprintf("%8.2f %s", joint[2], units[2].toUtf8().data());
        joints[0]->setText(str);
        str.sprintf("%8.2f %s", joint[0], units[0].toUtf8().data());
        joints[1]->setText(str);
        str.sprintf("%8.2f %s", joint[1], units[1].toUtf8().data());
        joints[2]->setText(str);
        str.sprintf("%8.2f %s", joint[3], units[3].toUtf8().data());
        joints[3]->setText(str);
    }

//    switch(selectedCoordinate){
//        case CNR_TC_JOINT:
//            joint = nrobo->getCurJoint();

//            if(system->isLogin()){
//                for(int i=0; i<units.size(); i++){
//                    str.sprintf("%8.2f %s", joint[i], units[i].toUtf8().data());
//                    joints[i]->setText(str);
//                }
//            }
//            break;

//        case CNR_TC_BASE:
//        case CNR_TC_TOOL:
//            joint = nrobo->getCurTrans();

//            units[0] = "mm";
//            units[1] = "mm";
//            units[2] = "mm";
//            units[3] = "deg";

//            if(system->isLogin()){
//                str.sprintf("%8.2f %s", joint[2], units[2].toUtf8().data());
//                joints[0]->setText(str);
//                str.sprintf("%8.2f %s", joint[0], units[0].toUtf8().data());
//                joints[1]->setText(str);
//                str.sprintf("%8.2f %s", joint[1], units[1].toUtf8().data());
//                joints[2]->setText(str);
//                str.sprintf("%8.2f %s", joint[3], units[3].toUtf8().data());
//                joints[3]->setText(str);
//            }
//            break;

//        case CNR_TC_USER:
//            joint = nrobo->getCurUC();
//            break;

//        default:
//            return;
//    }
}

void Form_main::onTimer(){
    UpDateStatus();
    UpdateWaferStatus();
}

void Form_main::initViewAxis(const bool &isConf){
    if(isConf){
        QStringList typeStrList = system->getRobotConf()["L_TYPE"];

        if(typeStrList.size() > 0)
        {

            //2025_01_14_shha int -> float
            float type = typeStrList[0].toFloat();

            if(type >0.0f && type < 2.0f)
            {
                updateViewAxis(CNR_TC_BASE);
            }
            else
            {
                updateViewAxis(system->getCoordinate());
            }
        }
        else
        {
            updateViewAxis(system->getCoordinate());
        }
    }
}

void Form_main::updateViewAxis(const CNR_TEACH_COORDINATE coordinate)
{
    QMap<QString, QStringList> robotConfig = system->getRobotConf();

    QString keyAxisNames;
    QString keyAxisCount;
    QString keyAxisTypes;
    int axisNum = 0;
    QStringList axisTypes;

    selectedCoordinate = coordinate;

    switch(coordinate){
        case CNR_TC_JOINT:
            keyAxisNames = DEF_CONF_AXISNAMES;
            keyAxisCount = DEF_CONF_AXISCOUNT;
            keyAxisTypes = DEF_CONF_AXISTYPE;
            break;

        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            keyAxisNames = DEF_CONF_TAXISNAMES;
            axisNum = 6;
            axisTypes.append("0");
            axisTypes.append("0");
            axisTypes.append("0");
            axisTypes.append("1");
            axisTypes.append("1");
            axisTypes.append("1");
            break;

        case CNR_TC_USER:
            keyAxisNames = DEF_CONF_UAXISNAMES;
            keyAxisCount = DEF_CONF_UAXISCOUNT;
            keyAxisTypes = DEF_CONF_UAXISTYPE;
            break;

        default:
            return;
    }

    units.clear();
    joints.clear();

    QFrame* frame = ui->frame;

    while(QWidget* w = frame->findChild<QWidget*>()){
        w->~QWidget();
    }

    QStringList axisCount = robotConfig[keyAxisCount];

    if((!axisCount.isEmpty()) && (axisNum == 0)){
        axisNum = axisCount.first().toInt();
    }

    if(keyAxisNames == DEF_CONF_TAXISNAMES){
        axisNum = 4;
    }

    if(axisTypes.isEmpty()){
        axisTypes = robotConfig[keyAxisTypes];
    }

    QStringList vaEnable = robotConfig[DEF_CONF_VAXIS_ENABLE];

    if(!vaEnable.isEmpty()){
        if(vaEnable[0].toInt() > 0){
            axisTypes = robotConfig[DEF_CONF_VAXIS_TYPE];
        }
    }

    QStringList axisNames = robotConfig[keyAxisNames];

    axisNames.removeOne("B");
    axisNames.removeOne("C");

    for(int i=axisNames.size(); i<axisNum; i++){
        axisNames.append(tr("A_%1").arg(i));
    }    

    for(int i=axisTypes.size(); i<axisNum; i++){
        axisTypes.append(tr("N"));
    }

    QStringList colNames;
    colNames.append(tr("Position"));

    QTableWidget* table = new QTableWidget(frame);

    table->setGeometry(0, 0, frame->width(), frame->height());
    table->setRowCount(axisNames.size());
    table->setColumnCount(colNames.size());
    table->setVerticalHeaderLabels(axisNames);
    table->verticalHeader()->setMinimumWidth(30);

    table->setHorizontalHeaderLabels(colNames);


#if QT_VERSION < 0x050000
    table->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setResizeMode(QHeaderView::Stretch);
#else
    table->horizontalHeader()->
                    setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
#endif
    table->horizontalHeader()->hide();

    QString unit;

    for(int i=0; i<axisNum; i++){

        if((axisTypes[i] == "T") || (axisTypes[i] == "0")){
            unit = tr("mm");
        }
        else if((axisTypes[i] == "R") || (axisTypes[i] == "1")){
            unit = tr("deg");
        }

        units.append(unit);

        QTableWidgetItem* joint = new QTableWidgetItem();
        joint->setTextAlignment(Qt::AlignCenter);
        joint->setFlags(joint->flags() & ~Qt::ItemIsEditable);
        table->setItem(i, 0, joint);
        joints.append(joint);

        table->verticalHeader()->model()->
            setHeaderData(i, Qt::Vertical,
                Qt::AlignCenter, Qt::TextAlignmentRole);
    }

    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->show();
}

void Form_main::initViewDIO(const bool &isRobotConf)
{

    if(isRobotConf)
    {
        dIn.clear();
        dOut.clear();
        QFrame* frame = ui->frame_main_iostatus_in;
        while(QWidget* w = frame->findChild<QWidget*>()){
            w->~QWidget();
        }

        QMap<QString, QStringList> robotConfig = system->getRobotConf();
        QStringList robotNames = robotConfig[DEF_CONF_ROBOTNAME];

        if(robotNames.size() > 0){
            robotName = robotNames[0];
        }

        UserParamter param;
        ParamTree* ioMembers = param.getParamTree(
                        tr(DEF_UP_PATH_IO_INFO).arg(robotName));

        if(ioMembers != NULL)
        {
            foreach (ParamTree* ioMember, ioMembers->getChildren())
            {
                QMap<QString,QString> datas = ioMember->getDatas();

                DIO viewIO;

                viewIO.isInput = (datas[DEF_VIEWDIO_STR_INOUT].toInt() == 1);
                viewIO.port = datas[DEF_VIEWDIO_STR_PORT].toInt();
                viewIO.name = datas[DEF_VIEWDIO_STR_NAME];
                viewIO.isAcon = (datas[DEF_VIEWDIO_STR_CONTACT].toInt() == 1);
                viewIO.ctgry = (IO_CATEGORY)(datas[DEF_VIEWDIO_STR_CATEGORY].toInt());
                viewIO.mainName = datas[DEF_VIEWDIO_STR_MAINNAME];
                viewIO.isView = (datas[DEF_VIEWDIO_STR_MAINVEIW].toInt() == 1);

                if(viewIO.isView)
                {
                    if(viewIO.isInput)
                    {
                        dIn.insert(viewIO.port,viewIO);
                    }
                    else
                    {
                        dOut.insert(viewIO.port,viewIO);
                    }
                }
            }
        }
        else
        {
            dlg_messagebox msg;

            msg.msgInfo(MSG_FORBID, "warning", "initViewDIO[UserParam.conf] is incorrect!");
            msg.exec();

            qDebug()<<"initViewDIO[UserParam.conf] is incorrect!";

            return;
        }

        QTableWidget* table = new QTableWidget(frame);
        QStringList columnNames;

        columnNames.append(tr("Input"));
        columnNames.append(tr("Output"));

        table->setGeometry(0, 0, frame->width(), frame->height());
        table->setColumnCount(columnNames.size());
        table->setHorizontalHeaderLabels(columnNames);
//        table->setStyleSheet("background-color: rgb(128, 128, 128)");

        table->horizontalHeader()->
#if QT_VERSION >= 0x050000
                setSectionResizeMode(QHeaderView::Stretch);
#else
                setResizeMode(QHeaderView::Stretch);
#endif
        table->verticalHeader()->setVisible(false);

        int sizeDI = dIn.size();
        int sizeDO = dOut.size();
        table->setRowCount(sizeDI > sizeDO ? sizeDI : sizeDO);

        int i = 0;
        foreach(DIO input, dIn){
            QTableWidgetItem* item = new QTableWidgetItem(input.mainName);
            item->setTextAlignment(Qt::AlignCenter);
            item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            table->setItem(i++, 0, item);
            dioItems.insert(input, item);
        }

        i = 0;
        foreach(DIO output, dOut){
            QTableWidgetItem* item = new QTableWidgetItem(output.mainName);
            item->setTextAlignment(Qt::AlignCenter);
            item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            table->setItem(i++, 1, item);
            dioItems.insert(output, item);
        }

        table->setSelectionMode(QAbstractItemView::NoSelection);
        table->show();
    }
}

void Form_main::updateDIState(const cn_ui32 *dInFlag){

    foreach(DIO input, dIn){
        int id = input.port - 1;
        int index = 0;
        while(id > 31){
            index++;
            id -= 32;
        }

        QColor background;
        QColor text;

        //enable
        if(((dInFlag[index] & (1 << id)) > 0) ^ input.isAcon){
            background.setRgb(128, 128, 128);
            text.setRgb(255, 255, 255);
        }
        else
        {
            //disable
            background.setRgb(255, 163, 26);
            text.setRgb(0, 0, 0);
        }

        QTableWidgetItem* item = dioItems[input];

        item->setBackgroundColor(background);
        item->setTextColor(text);
    }

}

void Form_main::updateDOState(const cn_ui32 *dOutFlag){
    foreach(DIO output, dOut){
        int id = output.port - 1;
        int index = 0;
        while(id > 31){
            index++;
            id -= 32;
        }

        QColor background;
        QColor text;

        if(((dOutFlag[index] & (1 << id)) > 0) ^ output.isAcon){
            background.setRgb(128, 128, 128);
            text.setRgb(255, 255, 255);
        }
        else{
            background.setRgb(255, 163, 26);
            text.setRgb(0, 0, 0);
        }

        QTableWidgetItem* item = dioItems[output];

        item->setBackgroundColor(background);
        item->setTextColor(text);
    }

}

void Form_main::on_btn_mainspeed_clicked()
{
    dlg_speed_select dlg;

    dlg.setModal(true);
    dlg.setWindowTitle("Main Speed");
    dlg.move(MainWindow::getInstance()-> mapToGlobal(QPoint(110,115)));
    int cur_speed = nrobo->getOverrideSpeed();
    dlg.valueSetting(cur_speed);

    if(dlg.exec() == QDialog::Accepted)
    {
        int speed = dlg.getValue();
        coreSetSpeed(speed);
    }

}
////////////////////////////////////////////////////
void Form_main :: setWaferStatus()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    QString valName = DEF_VAR_IS_UPWAFER;
    cn_variant value;

    //lower
    if(btn==ui->btn_LowWaferStatus)
    {
        valName=DEF_VAR_IS_LOWWAFER;
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
        if( (unsigned int)(value.val.f32) & 0x01 )//on => off
            value.val.f32 = (unsigned int)(value.val.f32) & 0x0E;
        else    //off => on
            value.val.f32 = (unsigned int)(value.val.f32) | 0x01;
    }
    //upper
    else if(btn==ui->btn_UpWaferStatus)//0001
    {
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
        if( (unsigned int)(value.val.f32) & 0x01 )
            value.val.f32 = (unsigned int)(value.val.f32) & 0x0E;
        else
            value.val.f32 = (unsigned int)(value.val.f32) | 0x01;
    }
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    else if(btn==ui->btn_UpWaferStatus_2)//0010
    {
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
        if( (unsigned int)(value.val.f32) & 0x02 )
            value.val.f32 = (unsigned int)(value.val.f32) & 0x0D;
        else
            value.val.f32 = (unsigned int)(value.val.f32) | 0x02;
    }
    else if(btn==ui->btn_UpWaferStatus_3)//0100
    {
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
        if( (unsigned int)(value.val.f32) & 0x04 )
            value.val.f32 = (unsigned int)(value.val.f32) & 0x0B;
        else
            value.val.f32 = (unsigned int)(value.val.f32) | 0x04;
    }
    else if(btn==ui->btn_UpWaferStatus_4)//1000
    {
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
        if( (unsigned int)(value.val.f32) & 0x08 )
            value.val.f32 = (unsigned int)(value.val.f32) & 0x07;
        else
            value.val.f32 = (unsigned int)(value.val.f32) | 0x08;
    }
#endif
    value.type = CNVAR_FLOAT;
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

    nrobo->saveVariable();
}

void Form_main ::UpdateWaferStatus()
{
    QStringList valNames;
    QList<cn_variant> values;

    int flag[4];

    valNames.append(DEF_VAR_IS_LOWWAFER);
    valNames.append(DEF_VAR_IS_UPWAFER);

    nrobo->getVariables(valNames, values);

    //lower
    if(values[0].val.f32 > 0)   ui->btn_LowWaferStatus->setChecked(true);
    else ui->btn_LowWaferStatus->setChecked(false);
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    //upper
    for(int i=0; i<4; i++) flag[i]=((int)(values[1].val.f32) >> i) & 0x01;

    if(flag[0])   ui->btn_UpWaferStatus->setChecked(true);
    else    ui->btn_UpWaferStatus->setChecked(false);

    if(flag[1])   ui->btn_UpWaferStatus_2->setChecked(true);
    else    ui->btn_UpWaferStatus_2->setChecked(false);

    if(flag[2])   ui->btn_UpWaferStatus_3->setChecked(true);
    else    ui->btn_UpWaferStatus_3->setChecked(false);

    if(flag[3])   ui->btn_UpWaferStatus_4->setChecked(true);
    else    ui->btn_UpWaferStatus_4->setChecked(false);
#else
    //upper
    if(values[1].val.f32 > 0)   ui->btn_UpWaferStatus->setChecked(true);
    else ui->btn_UpWaferStatus->setChecked(false);
#endif

}

