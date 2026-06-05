#include <unistd.h>
#include <math.h>
#include <QRect>
#include <QDate>
#include <QDebug>
#include <QComboBox>
#include <QFile>
#include <QMessageBox>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "form_main.h"
#include "form_job.h"
#include "form_monitor.h"
#include "form_parameter.h"
#include "form_setup.h"
#include "dlginfomation.h"
#include "comm_log.h"
#include<QWSServer>
#include <QMenu>
#include <QPalette>

#include <QAction>
#include <QList>

#include "./Raon/Manager/mediator.h"


ViewFrame::ViewFrame(QWidget *parent, unsigned int flag) : ClickableFrame(parent){
    ckFlag = flag;
}


void ViewFrame::mousePressEvent(QMouseEvent *){
    SystemStatus* system = SystemStatus::getInstance();

    dlg_messagebox msg;

    if((ckFlag & CK_ISERROR) > 0)
    {
        if(system->isError()){
            msg.msgInfo(MSG_FORBID, "System on error state", "Clear error state");
            msg.exec();
            return;
        }
    }

    if((ckFlag & CK_ISSERVO) > 0)
    {
        if(!system->isServo()){
            msg.msgInfo(MSG_FORBID, "Servo required", "Turn on the servo");
            msg.exec();
            return;
        }
    }

    QString strMode = "";

    switch(system->getMode()){
        case TEACH_MANUAL:
            switch(ckFlag & CK_MASK_ISMMODE){
                case CK_ISAUTO:
                    strMode = "auto";
                    break;

                case CK_ISREMOTE:
                    strMode = "remote";
                    break;

                default:    ;
            }

            if((ckFlag & CK_NOTMANUAL) > 0){
                strMode = "other";
            }
            break;

        case TEACH_AUTO:
            switch(ckFlag & CK_MASK_ISMMODE){
                case CK_ISMANUAL:
                    strMode = "manual";
                    break;

                case CK_ISREMOTE:
                    strMode = "remote";
                    break;

                default:    ;
            }

            if((ckFlag & CK_NOTAUTO) > 0){
                strMode = "other";
            }
            break;

        case TEACH_REMOTE:
        case TEACH_DENIED:
            switch(ckFlag & CK_MASK_ISMMODE){
                case CK_ISMANUAL:
                    strMode = "manual";
                    break;

                case CK_ISAUTO:
                    strMode = "auto";
                    break;

                default:    ;
            }

            if((ckFlag & CK_NOTREMOTE) > 0){
                strMode = "other";
            }
            break;

        default:
            switch(ckFlag & CK_MASK_ISMMODE){
                case CK_ISMANUAL:
                    strMode = "manual";
                    break;

                case CK_ISAUTO:
                    strMode = "auto";
                    break;

                case CK_ISREMOTE:
                    strMode = "remote";
                    break;

                default:    ;
            }
    }

    if(strMode != ""){
        msg.msgInfo(MSG_FORBID, "Illegal mode", tr("Switch to %1 mode").arg(strMode));
        msg.exec();
        return;
    }

    emit clicked();
}

void ViewFrame::setOnOff(bool isOn){
    if(isOn){
        imgLabel[1]->hide();
        imgLabel[0]->show();
    }
    else{
        imgLabel[0]->hide();
        imgLabel[1]->show();
    }
}

MainWindow* MainWindow::m_pInstance = NULL;

MainWindow* MainWindow::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new MainWindow();
    }

    return m_pInstance;
}

/**
 * @brief 목록에 보여지는 짧은 설명
 * @details 자세한설명
 * @author
 * @date
 * @param[in] 입력매개변수
 * @param[out] 출력매개변수
 * @note 참고 설명
 * @bug 버그 설명
 * @warning
 * @return 반환형태
 * @newcode
 */
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
        ui(new Ui::MainWindow),
        system(SystemStatus::getInstance()),
        dtpKey(DTPKeyFunction::getInstance()),
        dtphKey(DTPHkeyFunction::getInstance()),
        login(dlg_login::getInstance()),
        messageBox(new dlg_messagebox(this)),
        axis(SetupJogAxis::getInstance()),
        client(setup_device_client::getInstance()),
        station(job_test_station::getInstance()),
        sdoMonitor(monitor_sdo_data::getInstance()),
        commError(comm_errorcode_msg::getInstance())
{

#ifdef PROTECT_SINGULAR            //2024_02_14_shha PROTECT_SINGULAR
    Initialize();
#endif

    ui->setupUi(this);
    setWindowTitle("RAON_TP");

    initStatus();
    initMenus();
    initStateViews();

    QWSServer :: setCursorVisible(false);

    pageLabel = new QLabel(ui->frame_mainwin_right);
    pageLabel->setText("PAGE");
    pageLabel->setAlignment(Qt::AlignCenter);
    //pageLabel->setGeometry(10, 340, 50, 60);
    pageLabel->setGeometry(12, 425, 64, 75);
    pageLabel->hide();

    ui->label_mainwin_curspeed->setText(tr("SPEED : %1%").arg(nrobo->getOverrideSpeed()));

    initMenuButton();
    //connect(ui->pushButton_mainwin_infom, SIGNAL(clicked()), this, SLOT(onClickInfomationButton()));
    connect(login, SIGNAL(levelChange(LOGIN_LEVEL)), this, SLOT(updateLoginLevel(LOGIN_LEVEL)));
    connect(system, SIGNAL(overrideSpeedChanged(int)), this,SLOT(overrideSpeedChange(int)));
    connect(axis, SIGNAL(axisUpdate()), this, SLOT(initAxisLabel()));

    clock = new QTimer(this);
    runTime = new QTimer(this);

    connect(clock, SIGNAL(timeout()), this, SLOT(updateClock()));
    //connect(runTime,SIGNAL(timeout()), this, SLOT(updataRuntime()));  //2025_03_20_shha
    //runTimeSetting();                                                 //2025_03_20_shha
}

void MainWindow::overrideSpeedChange(const int &overrideSpeed){

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT) ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||  (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

    CNR_LED_COLOR ledColor;
    ledColor = CNR_LED_COLOR_RED;

#if 0   //
    switch(overrideSpeed)
    {
        case DEF_ROBOT_SPEED_HIGH :
            ui->label_mainwin_curspeed->setText("HIGH");
//            nrobo->setDTPLed(CNR_LED_R1, ledColor);
//            nrobo->setDTPLed(CNR_LED_R2, ledColor);
//            nrobo->setDTPLed(CNR_LED_R3, ledColor);
        break;
        case DEF_ROBOT_SPEED_MID :
            ui->label_mainwin_curspeed->setText("MID");
//            nrobo->setDTPLed(CNR_LED_R1, ledColor);
//            nrobo->setDTPLed(CNR_LED_R2, ledColor);
//            nrobo->setDTPLed(CNR_LED_R3, CNR_LED_COLOR_OFF);
        break;
        case DEF_ROBOT_SPEED_LOW :
            ui->label_mainwin_curspeed->setText("LOW");
//            nrobo->setDTPLed(CNR_LED_R1, ledColor);
//            nrobo->setDTPLed(CNR_LED_R2, CNR_LED_COLOR_OFF);
//            nrobo->setDTPLed(CNR_LED_R3, CNR_LED_COLOR_OFF);
        break;
    }
#else
    //2025_01_23_shha SpeedTable
    QString str;
    if(overrideSpeed == robot_info.MainSpeedTable.value(LOW_SPEED)) str = "LOW";
    else if(overrideSpeed == robot_info.MainSpeedTable.value(MID_SPEED))str = "MID";
    else if(overrideSpeed == robot_info.MainSpeedTable.value(HIGH_SPEED))str = "HIGH";

    ui->label_mainwin_curspeed->setText(str);
#endif  //#if 0


#else
    ui->label_mainwin_curspeed->setText(tr("SPEED : %1%").arg(overrideSpeed));
#endif
}

void MainWindow::runTimeSetting(){

    // SB 2018.10.24
    // add Check runtime variable
    // run to timer name = runTime
    // variable List = setRuntime_m, setRuntime_h, setRuntime_d

    // GY 2018.11.02
    // struct revision

    QString valName;
    cn_variant value;

    curRuntime = 0.f;
    setRuntime_m = 0.f;
    setRuntime_d = 0.f;
    setRuntime_h = 0.f;

    valName = DEF_VAR_RUNTIMEM;
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value) != 0){
        value.val.f32 = 0.0f;
    }

    setRuntime_m = value.val.f32;

    valName = DEF_VAR_RUNTIMEH;
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value) != 0){
        value.val.f32 = 0.0f;
    }

    setRuntime_h = value.val.f32;

    valName = DEF_VAR_RUNTIMED;
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value) != 0){
        value.val.f32 = 0.0f;
    }

    setRuntime_d = value.val.f32;
}

/**
 * @brief MainWindow::updateClock
 * @details 시간 보기 함수
 * @author unknown\n
 *         2025_04_15 shha
 * @date 2025_04_15
 * @note 2025_04_15 통신 연결 상태 모드(manual, auto, remote) 문구에 색깔로 나타내도록 표시 하도록 코드 추가
 */
void MainWindow::updateClock(){
#ifndef DEF_SERVER_IN_TP
    QString strTime;

    nrobo->getDateTime(strTime);
    QDateTime now = QDateTime::fromString(strTime, Qt::ISODate);
#else
    QDateTime now = QDateTime::currentDateTime();
#endif
    ui->label_mainwin_cutime->setText(now.toString("hh:mm:ss"));
    ui->label_mainwin_cudate->setText(now.toString("yyyy.MM.dd"));
#ifdef DEV_DTP7
    //QApplication::setOverrideCursor(Qt::BlankCursor);
#endif

    //2025_04_15_shha connected status
    if(oldConnectedStatus != system->getConnectionStatus())
    {
        if(system->getConnectionStatus())
            modeLabel->setStyleSheet("color:lightgreen;");
        else
            modeLabel->setStyleSheet("color:white;");
    }
    oldConnectedStatus = system->getConnectionStatus();
    //end 2025_04_15_shha connected status
}

void MainWindow::updataRuntime(){

    // SB 2018.10.24
    // updateRuntime routine add
    // t/p variable save timer emit 1minutes
    // save variable List = setRuntime_m, setRuntime_h, setRuntime_d

    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;
    float sendRuntime;

    curRuntime++;
    sendRuntime = setRuntime_m + curRuntime;

    if(sendRuntime >= 60){
        setRuntime_m = 0;
        curRuntime = 0;
        setRuntime_h++;
        valNames.append(DEF_VAR_RUNTIMEH);
        value.type = CNVAR_FLOAT;
        value.val.f32 = setRuntime_h;
        values.append(value);
    }
    else if(setRuntime_h >= 24){
        setRuntime_h = 0;
        setRuntime_d++;
        valNames.append(DEF_VAR_RUNTIMED);
        value.type = CNVAR_FLOAT;
        value.val.f32 = setRuntime_d;
        values.append(value);
    }

    valNames.append(DEF_VAR_RUNTIMEM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = sendRuntime;
    values.append(value);

    if(nrobo->setVariables(valNames, values) == 0){
        nrobo->saveVariable();
    }
}

//-----------------------------------------------------------------------

MainWindow::~MainWindow(){
    delete ui;
}

void MainWindow::showEvent(QShowEvent *){
#ifdef DEF_TYPE_LIB
    nrobo->filterSystemKey(true);

    //dtpKey->start();
    dtphKey->start();

    QApplication* a = (QApplication*)QApplication::instance();
    QFile styleFile(":/style/styles/raon1.css");

    if(styleFile.open(QFile::ReadOnly)){
        a->setStyleSheet(styleFile.readAll());
    }

    styleFile.close();
#endif
    clock->start(500);
    //runTime->start(3600000);  //2025_03_20_shha
    sdoMonitor->startThread();
}

void MainWindow::hideEvent(QShowEvent *){
    clock->stop();
}

void MainWindow::initStatus(){
    connect(system, SIGNAL(connectionChanged(bool)), this, SLOT(loginOnConnection(bool)));
    connect(system, SIGNAL(connectionChanged(bool)), this, SLOT(initViewUpdate()));

    connect(system, SIGNAL(loginChanged(bool)), this, SLOT(updateConnectionState(bool)));
    connect(system, SIGNAL(lockChanged(bool)), this, SLOT(updateLockState(bool)));

    connect(system, SIGNAL(servoChanged(bool)), this, SLOT(updateServoState(bool)));
    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)), this, SLOT(updateRuningState(MACRO_STATUS)));

    connect(system, SIGNAL(homeStChanged(bool)), this, SLOT(updateHomeState(bool)));
    connect(system, SIGNAL(safePoseChanged(bool)), this, SLOT(updateSafePoseState(bool)));

    connect(system, SIGNAL(errorStChanged(bool)), this, SLOT(updateErrorState(bool)));
    connect(system, SIGNAL(teachModeChanged(TEACH_MODE)), this, SLOT(updateTeachModeState(TEACH_MODE)));
    connect(system, SIGNAL(coordinateChanged(CNR_TEACH_COORDINATE)), this, SLOT(updateCoordiState(CNR_TEACH_COORDINATE)));
#ifdef DEF_LOG_SDCARD
    connect(comm_log::getInstance(), SIGNAL(sdStateChanged(bool)), this, SLOT(updateSDcard(bool)));
#endif
    connect(system, SIGNAL(emergencyStChanged(bool)), this, SLOT(updateEmergencyState(bool)));
    connect(system, SIGNAL(interLockChanged(int)), this, SLOT(updateInterLock(int)));

    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(updateRobotConfig(bool)));
    connect(system, SIGNAL(jogModeChanged(JOG_MODE)), this, SLOT(updateJogModeLed(JOG_MODE)));
    connect(system, SIGNAL(gripStateChanged(bool)), this, SLOT(onGripChange(bool)));

    nrobo->setJogSpeed(0,0.05);
    nrobo->setJogSpeed(1,0.5);
    nrobo->setJogSpeed(2,1);
}

void MainWindow::initMenus()
{
    modeLabel = new ClickableLabel(ui->frame_mainwin_top);
    //modeLabel->setGeometry(300, 5, 120, 20);
    modeLabel->setGeometry(384, 10, 153, 25);
    modeLabel->setAlignment(Qt::AlignCenter);

#ifndef DEF_IS_IO
    connect(modeLabel, SIGNAL(clicked()), this, SLOT(onModeChange()));
#endif

    subMenu = new FormSubMenu(ui->frame_mainwin_MainMenu);
    //subMenu->setFrame(QRect(0, 0, 110, 400), QRect(110, 0, 620, 400));
    subMenu->setFrame(QRect(0, 0, 140, 500), QRect(140, 0, 793, 500));
    qDebug()<<Q_FUNC_INFO<<">>>>>>>>>>>>>>>>>>";
    subMenu->addMenu("MAIN", Form_main::getInstance());
    subMenu->addMenu("MONITOR", new Form_monitor(this));
    subMenu->addMenu("JOB", new Form_job(this));
    subMenu->addMenu("PARAMETER", new Form_parameter(this));
    subMenu->addMenu("SETUP", new Form_setup(this));

    subMenu->alignBtnsVertical(9);
    subMenu->adjustAllBtnFontSize(6, 15);
}

void MainWindow::initStateViews()
{
    addStateView(DEF_STR_CONNECT,
                    ":/icon/resource/connect.png",
                    ":/icon/resource/unconnect.png",
                 CK_NOTREMOTE);
#ifndef DEF_TYPE_LIB
    addStateView(DEF_STR_LOCK,
                    ":/icon/resource/lock_on.png",
                    ":/icon/resource/lock_off.png");
#endif
    addStateView(DEF_STR_SERVO,
                    ":/icon/resource/mainwin_power_on.png",
                    ":/icon/resource/mainwin_power_off.png",
                 CK_ISERROR | CK_NOTREMOTE);
    addStateView(DEF_STR_MACRO_ST,
                    ":/icon/resource/mainwin_run_on.png",
                    ":/icon/resource/mainwin_run_off.png");
    addStateView(DEF_STR_HOME,
                    ":/icon/resource/mainwin_home_on.png",
                    ":/icon/resource/mainwin_home_off.png",
                 CK_ISERROR | CK_ISSERVO | CK_ISAUTO);
    addStateView(DEF_STR_SAFEPOSE,
                    ":/icon/resource/mainwin_ready_on.png",
                    ":/icon/resource/mainwin_ready_off.png",
                 CK_ISERROR | CK_ISSERVO | CK_ISAUTO);
    addStateView(DEF_STR_INTERLOCK);
#ifdef DEF_LOG_SDCARD
    addStateView(DEF_STR_SDCARD,
                    ":/icon/resource/sdcard.png",
                    ":/icon/resource/sdcard_non.png");
#endif
    addStateView(DEF_STR_ERROR,
                    ":/icon/resource/error_on.png",
                    ":/icon/resource/error_off.png",
                    CK_NOTREMOTE);
    addStateView(DEF_STR_EMERGENCY,
                    ":/icon/resource/emergency_on.png",
                    ":/icon/resource/emergency_off.png");

    alignStateView(3);
}

void MainWindow::initViewUpdate(){
    updateConnectionState(system->isConnection());
    updateLockState(system->isLock());
    updateServoState(system->isServo());
    updateRuningState(system->getMacroSt());
    updateHomeState(system->isHome());
    updateSafePoseState(system->isSafePose());
    updateErrorState(system->isError());
    updateTeachModeState(system->getMode());
    updateEmergencyState(system->isEmergency());
    updateInterLock(system->getInterLockFlag());
    updateJogModeLed(system->getJogMode());
    updateCoordiState(system->getCoordinate());
#ifdef DEF_LOG_SDCARD
    updateSDcard(comm_log::getInstance()->ckIsSDCard(), true);
#endif

    connect(stViews[DEF_STR_CONNECT], SIGNAL(clicked()),
                this, SLOT(loginSeq()));
#ifndef DEF_TYPE_LIB
    connect(stViews[DEF_STR_LOCK], SIGNAL(clicked()), this, SLOT(lockOn()));
#endif
    connect(stViews[DEF_STR_SERVO], SIGNAL(clicked()), this, SLOT(servoOn()));
    connect(stViews[DEF_STR_ERROR], SIGNAL(clicked()),
                this, SLOT(errorReset()));
    connect(stViews[DEF_STR_SAFEPOSE], SIGNAL(clicked()),
                this, SLOT(moveToSafePose()));
    connect(stViews[DEF_STR_HOME], SIGNAL(clicked()),
                this, SLOT(homeSequence()));
    connect(stViews[DEF_STR_EMERGENCY], SIGNAL(clicked()),
                this, SLOT(mcReset()));

    nrobo->addLogMask(1,501);
}

void MainWindow::loginSeq(){
    login->move(mapToGlobal(QPoint(220, 40)));
    login->exec();
}

void MainWindow::lockOn(){
#ifndef DEF_TYPE_LIB
    if(system->isLock()){
        nrobo->unlock();
    }
    else{
        if(nrobo->lock(1000)){
            messageBox->msgInfo(MSG_FORBID, "Lock",
                                "Lock Failed..\n"
                                "It is in used by other users..");
            messageBox->exec();
            //qDebug() << "lock failed";
        }
    }
#endif
}

void MainWindow::servoOn(){
#ifndef DEF_TYPE_LIB
    if(!system->isLock()){
        messageBox->msgInfo(MSG_FORBID, "No control", "Unauthorized..");
        messageBox->exec();

        return;
    }
#endif

#if (IS_DRY_RUN == 1)
    if(!system->isError()){
        nrobo->setServoOn((!system->isServo()));
     }
#else
    if(!system->isError()){
        nrobo->setServoOn((!system->isServo()) & (system->isServooff));
     }
#endif
}

void MainWindow::errorReset()
{

    if(system->isError()){
        QString errorCode;
        int err[3];

        nrobo->getErrorMsg(errorCode);        
        nrobo->getLastErrorInfo(err[0], err[1], err[2]);        
        commError->errCodeMessage(err[0], errorCode);
        messageBox->msgInfo(MSG_ERROR, "Error Code", errorCode);

        if(messageBox->exec() == dlg_messagebox::Accepted){
            if((system->getMode() == TEACH_REMOTE)
                || (system->getMode() == TEACH_DENIED)){
                messageBox->msgInfo(MSG_FORBID, "critical", "Swtich To other Mode");
                messageBox->exec();
            }
            else{
                system->errorReset();
            }
        }
    }
}

void MainWindow::moveToSafePose(){

    QString valname;
    QString str;
    cn_variant val;
    dlg_messagebox msg;

#ifndef DEF_TYPE_LIB
    if(!system->isLock()){
        messageBox->msgInfo(MSG_FORBID, "critical", "Unauthorized");
        messageBox->exec();

        return;
    }
#endif

    if(!system->isServo()){
        messageBox->msgInfo(MSG_FORBID, "critical", "Servo is turned off");
        messageBox->exec();
        return;
    }

    if(system->getMode() != TEACH_AUTO){
        messageBox->msgInfo(MSG_FORBID,"critical", "Switch to Auto Mode");
        messageBox->exec();
        return;
    }    

//#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
      (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
//    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

//    valname = VAL_MOTION_CURRENTARM;

//    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valname,&val)){
//        if(val.val.f32 < 1.0f){
//            str = "LOWER";
//        }
//        else{
//            str = "UPPER";
//        }

//        msg.msgInfo(MSG_QUESTION, "waring",
//                tr("Master Arm has set %1.\nDo you want to continue?").arg(str));

//        if(msg.exec() == dlg_messagebox::Accepted){
//            //if((!system->isSafePose()) && (!nrobo->isMoving())){
//            if(!nrobo->isMoving()){
//                nrobo->executeProgram(0, DEF_MACRO_SAFEPOSE, 1);
//            }
//        }
//        else{
//            return;
//        }
//    }
//#else
    //if((!system->isSafePose()) && (!nrobo->isMoving())){
    if(!nrobo->isMoving()){
        nrobo->executeProgram(0, DEF_MACRO_SAFEPOSE, 1);
    }
//#endif

}

void MainWindow::mcReset(){
//    #if (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP2)
    int reset_do[1];
    reset_do[0] = system->systemIO[OUT_RESET];
    nrobo->setDO(reset_do,1);
    sleep(1);
    reset_do[0] = -(system->systemIO[OUT_RESET]);
    nrobo->setDO(reset_do,1);
//    #endif


}

void MainWindow::homeSequence(){
#ifndef DEF_TYPE_LIB
    if(!system->isLock()){
        messageBox->msgInfo(MSG_FORBID, "critical", "Unauthorized");
        messageBox->exec();

        return;
    }
#endif
    if(!system->isServo()){
        messageBox->msgInfo(MSG_FORBID, "critical", "Servo is turned off");
        messageBox->exec();

        return;
    }

    if(system->getMode() != TEACH_AUTO){
        messageBox->msgInfo(MSG_FORBID,"critical", "Switch to Auto Mode");
        messageBox->exec();
        return;
    }

    if(system->getMacroSt() != MACRO_RUNNING){
        nrobo->executeProgram(0, DEF_MACRO_HOME, 1);
    }
}

//=======================================================================

void MainWindow::onClickInfomationButton(){
    DlgInfomation info;
    int left = (width() - info.width()) / 2;
    int top = (height() - info.height()) / 2;

    info.move(this->mapToGlobal(QPoint(left - 10, top - 30)));

    info.exec();
}

//------------------- Update view -----------------------------------

void MainWindow::updateConnectionState(const bool &isConnect){
    if(ViewFrame* stView = stViews[DEF_STR_CONNECT]){
        stView->setOnOff(isConnect);
    }
}

void MainWindow::updateLockState(const bool &isLock){
    if(ViewFrame* stView = stViews[DEF_STR_LOCK]){
        stView->setOnOff(isLock);

        if(isLock){
#ifdef DEF_IS_IO
            switch(system->getMode()){
                case TEACH_AUTO:
                case TEACH_REMOTE:
                case TEACH_DENIED:
                    nrobo->setTeachMode(false);
                    break;

                case TEACH_MANUAL:
                    nrobo->setTeachMode(true);
#ifndef DEF_IS_GRIP
                    nrobo->setEnableOn(true);
#endif
                    break;

                default:
                    break;
            }
#endif
        }
    }
}

void MainWindow::updateServoState(const bool &isServoOn){
    if(ViewFrame* stView = stViews[DEF_STR_SERVO]){
        stView->setOnOff(isServoOn);

        nrobo->setDTPLed(CNR_LED_L3,
                isServoOn ? CNR_LED_COLOR_BLUE : CNR_LED_COLOR_RED);
    }

    QStringList valNames;
    QList<cn_variant> values;
    cn_variant value;

    valNames.append(DEF_VAL_POSISRELIABLE);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0f;
    values.append(value);

    valNames.append(DEF_VAL_SYS_SERVO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = isServoOn ? 1.0f : 0.0f;
    values.append(value);

    nrobo->setVariables(valNames, values);
}

void MainWindow::updateRuningState(const MACRO_STATUS &macroStatus){
    if(ViewFrame* stView = stViews[DEF_STR_MACRO_ST]){
        stView->setOnOff(macroStatus == MACRO_RUNNING);
    }
}

void MainWindow::updateHomeState(const bool &homeStatus)
{
    if(ViewFrame* stView = stViews[DEF_STR_HOME]){
        stView->setOnOff(homeStatus);
    }
}

void MainWindow::updateSafePoseState(const bool &isSafePose){

    if(ViewFrame* stView = stViews[DEF_STR_SAFEPOSE]){
        stView->setOnOff(isSafePose);
    }

//    QString valName = DEF_VAL_SYS_SAFE;
//    cn_variant value;

//    value.val.f32 = isSafePose ? 1.0f : 0.0f;

//    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,
//                            valName, value, true);
}

void MainWindow::updateErrorState(const bool &isError){
    if(ViewFrame* stView = stViews[DEF_STR_ERROR]){
        stView->setOnOff(isError);

        nrobo->setDTPLed(CNR_LED_L2,
                isError ? CNR_LED_COLOR_RED : CNR_LED_COLOR_OFF);

        if(!isError){
            coreProgStop(0);
        }
    }
}

void MainWindow::updateTeachModeState(const TEACH_MODE &teachMode){
    switch(teachMode){
        case TEACH_AUTO:
            modeLabel->setText("AUTO");
#ifdef DEF_IS_IO
            nrobo->setTeachMode(false);
#endif
            break;

        case TEACH_MANUAL:
            modeLabel->setText("MANUAL");
#ifdef DEF_IS_IO
            nrobo->setTeachMode(true);
#endif

#ifndef DEF_IS_GRIP
            nrobo->setEnabled(true);
#endif
            break;

        case TEACH_REMOTE:
            modeLabel->setText("REMOTE");
#ifdef DEF_IS_IO
            nrobo->setTeachMode(false);
#endif
            if(curLevel != DEVELOPER){
                //GY 2018.11.06
                // update login status (mainwindow viewframe)
               login->logOutStatus();
            }
            break;

        case TEACH_DENIED:
            modeLabel->setText("REMOTE_DENIED");
#ifdef DEF_IS_IO
            nrobo->setTeachMode(false);
#endif
            if(curLevel != DEVELOPER){
                //GY 2018.11.06
                // update login status (mainwindow viewframe)
               login->logOutStatus();
            }
            break;

        default:
            modeLabel->setText("UNKNOWN");
            break;
    }

    QString valName = DEF_VAL_POSISRELIABLE;
    cn_variant value;

    value.val.f32 = 0.0f;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

}

void MainWindow::updateCoordiState(const CNR_TEACH_COORDINATE &coordi){
    switch(coordi){
        case CNR_TC_JOINT:
            nrobo->setDTPLed(CNR_LED_L1, CNR_LED_COLOR_BLUE);
            break;

        case CNR_TC_BASE:
            nrobo->setDTPLed(CNR_LED_L1, CNR_LED_COLOR_MAGENTA);
            break;

        case CNR_TC_TOOL:
            nrobo->setDTPLed(CNR_LED_L1, CNR_LED_COLOR_RED);
            break;

        case CNR_TC_USER:
            nrobo->setDTPLed(CNR_LED_L1, CNR_LED_COLOR_OFF);
            break;

        default:
            break;
    }
}

void MainWindow::updateProgNo(const int &progNo){
    if(ViewFrame* stView = stViews[DEF_STR_MACRO_NO]){
        if(progNo < 0){
            stView->imgLabel[0]->setText("??");
        }
        else{
            stView->imgLabel[0]->setText(
                    QString::number(progNo).rightJustified(2, '0'));
        }
    }
}

void MainWindow::updateEmergencyState(const bool &ems){
    if(ViewFrame* stView = stViews[DEF_STR_EMERGENCY]){
        stView->setOnOff(ems);
    }

//    nrobo->setEMGOn(ems);

    QString valName = DEF_VAL_SYS_EMS;
    cn_variant value;

    value.val.f32 = ems ? 1.0f : 0.0f;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,
                            valName, value, true);
}

void MainWindow::updateRobotConfig(const bool &isConf){
    if(isConf)
    {
        QStringList robotName = system->getRobotConf()[DEF_CONF_ROBOTNAME];

        if(!robotName.isEmpty())
            //ui->label_mainwin_robotmodel->setText(tr("ROBOT : ATRA-SG"));
            ui->label_mainwin_robotmodel->setText(tr("ROBOT : %1").arg(robotName.first()));
    }
}

void MainWindow::updateInterLock(const int &lockMode){
    if(ViewFrame* stView = stViews[DEF_STR_INTERLOCK]){
        if(lockMode < 0){
            stView->imgLabel[0]->setText("??");
        }
        else{
            stView->imgLabel[0]->setText(QString::number(lockMode, 16)
                            .rightJustified(2, '0').toUpper());
        }
    }
}

void MainWindow::updateSDcard(const bool &isSD, bool onBoot){

    dlg_messagebox msg;

    if(ViewFrame* stView = stViews[DEF_STR_SDCARD]){
        stView->setOnOff(isSD);

        if((!isSD) && (!onBoot)){            
            msg.msgInfo(MSG_WARNING, "SD card not detected", "Log file may not be saved");
            msg.exec();
//            QMessageBox::warning(this, tr("SD card not detected"),
//                        tr("Log file may not be saved"), QMessageBox::Ok);
        }
    }
}

void MainWindow::initAxisLabel(){

    for(int i=0; i<2; i++){
        QMap<int, QString> axisMap;
        int axisNum = axis->getNumAxis(i);
        int axisShowNum;

        if(axisNum > DEF_DTP7_NUM_AXISKEY){
            axisShowNum = DEF_DTP7_NUM_AXISKEY - 1;
        }
        else{
            axisShowNum = axisNum;
        }

        foreach(QLabel* label, axisLabels[i]){
            label->close();
        }

        axisLabels[i].clear();

        foreach(AXIS_INFO info, axis->getAxisList(i)){
            axisMap.insert(info.pos, info.name);
        }

        int posIndex = 0;

        foreach(int pos, axisMap.keys()){

            QLabel* label = new QLabel(ui->frame_mainwin_right);
            label->setText(axisMap[pos]);
            label->setAlignment(Qt::AlignCenter);
            //label->setGeometry(10, 20 + (80 * posIndex), 50, 60);
            label->setGeometry(12, 25 + (100 * posIndex), 64, 75);
            label->hide();

            axisLabels[i].append(label);

            if(++posIndex >= axisShowNum){
                posIndex = 0;
            }
        }
    }

    updateAxisLabel(system->getCoordinate());

    //connect(dtpKey, SIGNAL(pageChanged(int)), this, SLOT(onPageChange(int)));
    connect(dtphKey, SIGNAL(pageChanged(int)), this, SLOT(onPageChange(int)));
    connect(system, SIGNAL(coordinateChanged(CNR_TEACH_COORDINATE)), this, SLOT(updateAxisLabel(CNR_TEACH_COORDINATE)));
}

void MainWindow::updateAxisLabel(const CNR_TEACH_COORDINATE &coordi){

    QList<QLabel*> labels;

    foreach(QLabel* label, axisLabels[0]){
        label->hide();
    }

    foreach(QLabel* label, axisLabels[1]){
        label->hide();
    }

    switch(coordi){
        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            labels = axisLabels[1];
            break;

        default:
            labels = axisLabels[0];
            break;
    }

    int axisNum = labels.size();

    if(axisNum > DEF_DTP7_NUM_AXISKEY){
        axisNum = DEF_DTP7_NUM_AXISKEY - 1;

        pageLabel->show();
    }
    else{
        pageLabel->hide();
    }

    for(int i=0; i<axisNum; i++){
        if(labels.size() > i){
            labels[i]->show();
        }
    }
}

void MainWindow::updateJogModeLed(const JOG_MODE &jogMode){
    CNR_LED_COLOR ledColor;

    if(jogMode.isInchJog){
        ledColor = CNR_LED_COLOR_BLUE;
    }
    else{
        ledColor = CNR_LED_COLOR_RED;
    }

    switch(jogMode.jogSpeed){
        case CNR_TS_LOW:
            nrobo->setDTPLed(CNR_LED_R1, ledColor);
            nrobo->setDTPLed(CNR_LED_R2, CNR_LED_COLOR_OFF);
            nrobo->setDTPLed(CNR_LED_R3, CNR_LED_COLOR_OFF);
            break;

        case CNR_TS_MID:
            nrobo->setDTPLed(CNR_LED_R1, ledColor);
            nrobo->setDTPLed(CNR_LED_R2, ledColor);
            nrobo->setDTPLed(CNR_LED_R3, CNR_LED_COLOR_OFF);
            break;

        case CNR_TS_HIGH:
            nrobo->setDTPLed(CNR_LED_R1, ledColor);
            nrobo->setDTPLed(CNR_LED_R2, ledColor);
            nrobo->setDTPLed(CNR_LED_R3, ledColor);
            break;

        default:
            nrobo->setDTPLed(CNR_LED_R1, CNR_LED_COLOR_OFF);
            nrobo->setDTPLed(CNR_LED_R2, CNR_LED_COLOR_OFF);
            nrobo->setDTPLed(CNR_LED_R3, CNR_LED_COLOR_OFF);
            break;
    }
}

void MainWindow::updateLoginLevel(const LOGIN_LEVEL &level){

    // GY 2018.11.06
    // Global variable Curlevel add (level status variable)

    curLevel = level;
    if(QLabel* txt = stViews[DEF_STR_CONNECT]->txtLabel)
    {
        switch(level){
            case LOG_OUT:
                txt->setText("CONNECTION");
                break;

            case LEVEL_1:
                txt->setText("USER L1");
                break;

            case LEVEL_2:
                txt->setText("USER L2");
                break;

            case LEVEL_3:
                txt->setText("USER L3");
                break;

            case DEVELOPER:
                txt->setText("DEVELOPER");
                break;

            default:
                txt->setText("CONNECTION");
                break;
        }
    }

    //2024_01_15_shha
    system->setLoginLevel(level);
}

//----------------------------------------------------------------------

void MainWindow::addStateView(QString name, QString onIcon, QString offIcon,
        unsigned int ckFlag){
    ViewFrame* frame = new ViewFrame(ui->frame_mainwin_bottom, ckFlag);
    frame->txtLabel = new QLabel(frame);

    frame->txtLabel->setText(name);
    frame->txtLabel->setAlignment(Qt::AlignCenter);

    for(int i=0; i<2; i++){
        frame->imgLabel[i] = new QLabel(frame);
        frame->imgLabel[i]->setScaledContents(true);
        frame->imgLabel[i]->setAlignment(Qt::AlignCenter);
        frame->imgLabel[i]->hide();
    }

    if(onIcon != ""){
        frame->imgLabel[0]->setPixmap(QPixmap(onIcon));
    }
    else{
        frame->imgLabel[0]->show();
    }

    if(offIcon != ""){
        frame->imgLabel[1]->setPixmap(QPixmap(offIcon));
    }

    stViewNames.append(name);
    stViews.insert(name, frame);
}

void MainWindow::alignStateView(int gap)
{
    int width = ui->frame_mainwin_bottom->geometry().width()
                                    / stViews.size();
    int height = ui->frame_mainwin_bottom->geometry().height();
    int remain = ui->frame_mainwin_bottom->geometry().width()
                                        % stViews.size();
    int txtHeight = height / 4;
    int imgSize = height - txtHeight - (3 * gap);
    int left = 0;

    foreach (QString name, stViewNames) {
        ViewFrame* view = stViews[name];

        if(name == stViewNames.last()){
            width += remain;
        }

        view->setGeometry(left, 0, width, height);
        view->txtLabel->setGeometry(gap, gap, width - (2 * gap), txtHeight);

        for(int i=0; i<2; i++){
            view->imgLabel[i]->setGeometry((width - imgSize) / 2,
                                txtHeight + (2 * gap), imgSize, imgSize);
        }

        left += width;
    }
}

void MainWindow::loginOnConnection(const bool &isConnect){
    if(isConnect){
#ifndef DEF_TYPE_LIB
        nrobo->login((char*)DEF_CR_PASSWORD);
#endif
    }
}

FormSubMenu* MainWindow::getSubMenu(){
    return subMenu;
}

void MainWindow::onModeChange(){
    nrobo->setTeachMode(!nrobo->getTeachMode());
}

void MainWindow::onPageChange(const int &page){

    int numKey = DEF_DTP7_NUM_AXISKEY - 1;
    QList<QLabel*> labels;

    switch(system->getCoordinate()){
        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            labels = axisLabels[1];
            break;

        default:
            labels = axisLabels[0];
            break;
    }

    foreach(QLabel* label, labels){
        label->hide();
    }

    for(int i=0; i<numKey; i++){

        int index = i + (numKey * (page - 1));

        if(index < labels.size()){
            labels[index]->show();
        }
    }
}

void MainWindow::onGripChange(const bool &isGripOn){
#ifdef DEF_TYPE_LIB
    nrobo->setEnabled(isGripOn);
#else
    nrobo->setEnableOn(isGripOn);
#endif
}

#ifdef PROTECT_SINGULAR            //2024_02_14_shha PROTECT_SINGULAR
void MainWindow::Initialize(void)
{
    RobotManager.ParaInit();
    gPath.Init();
    gManagerINI.Init();
}
#endif

void MainWindow :: savePrograms()
{
    Mediator::savePrograms();
}

void MainWindow :: initMenuButton()
{
    QMenu* menu = new QMenu(ui->pushButton_mainwin_infom);
    QAction* info = menu->addAction("infomation");
    QAction* save = menu->addAction("Program Loading");

    QFont newFont("Courier", 20, QFont::Bold, true);
    menu->setFont(newFont);
    menu->setBackgroundRole(QPalette::Dark);

    ui->pushButton_mainwin_infom->setMenu(menu);

    connect(info, SIGNAL(triggered()), this,  SLOT(onClickInfomationButton()));
    connect(save, SIGNAL(triggered()), this,  SLOT(savePrograms()));
    connect(login, SIGNAL(levelChange(LOGIN_LEVEL)), this, SLOT(UpdateInfoBtn(LOGIN_LEVEL)));

    save->setVisible(false);
}

void MainWindow :: UpdateInfoBtn(const LOGIN_LEVEL &level)
{
    QMenu* menu = ui->pushButton_mainwin_infom->menu();
    QList<QAction*> action = menu->actions();

    if(level != DEVELOPER) action[1]->setVisible(false);
    else action[1]->setVisible(true);
}
