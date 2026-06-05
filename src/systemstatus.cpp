#include <unistd.h>
#include <math.h>
#include <time.h>
#include <QTimer>
#include <QDebug>
#include <QFile>
#include <QApplication>
#include <QTime>
#include <QStackedWidget>
#include <QTime>

#include "systemstatus.h"
#include "dlg_messagebox.h"

#include "setup_driver_serial.h"

SCARA_STATUS scaraStatus = {
    {440.0f, 440.0f, 655.0f},
    {-850.0f, 650.0f, 1700.0f, -1210.0f},
    {-255.0f, 850.0f, 510.0f, -920.0f},
    410.0f,
    {{-52.614f, 116.307f}, {-52.614f, -243.696f},
    {52.614f, -116.307f}, {52.164f, 243.693f}},
    {50.0f, -153.693f, -52.614f, 116.307f}
};

WTR_STATUS wtrStatus = {
    {0.0f, 0.0f},
    0.0f,
    {0.0f, 0.0f, 0.0f, 0.0f}
};

VTR_STATUS vtrStatus = {
    {0.0f, 0.0f, 0.0f, 0.0f},
    0.0f,
    {0.0f, 0.0f, 0.0f, 0.0f}
};

DUAL_SCARA_STATUS dualscaraStatus = {
    {0.0f,0.0f,0.0f,0.0f},
    {0.0f,0.0f,0.0f,0.0f},
    {0.0f,0.0f,0.0f,0.0f},
    0.0f,
    {0.0f,0.0f,0.0f,0.0f}
};

DUAL_SCARA_STATUS vtrDualScaraStatus = {
    {300.0f,300.0f,564.0f,564.0f},
    {0.0f,0.0f,0.0f,0.0f},
    {0.0f,0.0f,0.0f,0.0f},
    322.0f,
    {0.0f,322.0f,90.0f,90.0f}
};

SystemStatus* SystemStatus::instance = NULL;

SystemStatus* SystemStatus::getInstance(){
    if(instance == NULL){
        instance = new SystemStatus();
    }

    return instance;
}

SystemStatus::SystemStatus(QObject *parent) : QObject(parent),
        dtp(Dtp7Hardware::getInstance()){

    sysStatus.connection = false;
    sysStatus.login = false;
    sysStatus.lock = false;
    sysStatus.servo = false;
    sysStatus.running[0] = MACRO_UNKNOWN;
    sysStatus.home = false;
    sysStatus.safePose = false;
    sysStatus.error[0] = false;
    sysStatus.error[1] = false;
    sysStatus.mode = TEACH_UNKNOWN;
    sysStatus.emergency = false;
    sysStatus.interlock = -1;
    sysStatus.coordinate = CNR_TC_JOINT;
    sysStatus.jogMode.jogSpeed = CNR_TS_LOW;
    sysStatus.jogMode.isInchJog = false;
    sysStatus.dryRun = ckIsDryRun();

//240502 jylee tp dryrun mode
#ifdef  DEF_TP_DRYRUN_MODE
    eDryRunKeyMode = TEACH_UNKNOWN;
    ePreMode = TEACH_UNKNOWN;
#endif

    isGripOn = false;

    setInterlockPass(false);
    numAxis = 0;

    connect(this, SIGNAL(loginChanged(bool)), this, SLOT(decodeRobotConfig(bool)));

    QTimer* timer = new QTimer(this);

    connect(timer, SIGNAL(timeout()), this, SLOT(ckStatus()));
#ifdef DEF_AUTO_DO
    connect(timer, SIGNAL(timeout()), this, SLOT(setControllLeds()));
#endif
    timer->start(10);
}

SYS_STATUS SystemStatus::getSystemStatus(){
    return sysStatus;
}

QMap<QString, QStringList> SystemStatus::getRobotConf(){
    return robotConfig;
}

SYS_STATUS SystemStatus::ckStatus()
{

    static int ckMode = 0;
    switch(ckMode){
        case 0:
            if(ckConnection() && ckLogin()){
                ckMode = 1;
            }
            else{
                return sysStatus;
            }
            break;

        case 1:
            //2024_10_31_shha
            //if(!sysStatus.home)
            {
                ckHome();
            }
            ckSafePose();
            ckDigitalInput();
            ckCoordinate();
            ckTPWrite();
            ckJogMode();

            ckMode = 2;
            break;

        case 2:
#ifdef DEF_IS_IO
            ckEmergency();
#endif         
            ckInterLock();
            ckLocked();
            ckDigitalOutput();
            ckIsGripOn();

            ckMode = 0;
            break;

        default:
            ckMode = 0;
    }

    ckTeachMode();
    ckMacroRun();
    ckServo();
    ckError();
    ckOverrideSpeed();
    errResetExecuter();

#ifdef PROTECT_SINGULAR
//2024_02_14_shha protect_singular    
    if(getMode() == TEACH_MANUAL)
    {
        RobotManager.UpdateRobotStatus();           //shha
        RobotManager.UpdateCoord(getCoordinate());  //shha
    }
#endif

//    if(!sysStatus.dryRun){
//        ckTorque();
//        ckSpeed();
//    }

#ifdef DEV_DTP7
    dtp->ckKeyPad();
#endif
//    t2 = clock();
//    qDebug() << t2 - t1 << ckMode;
    //qint64 time = Elatimer.elapsed();

    return sysStatus;
}

bool SystemStatus::ckConnection(){

    bool prev = sysStatus.connection;
#ifdef DEF_TYPE_LIB
    sysStatus.connection = true;
#else
    sysStatus.connection = nrobo->isConnected();
#endif

    if(prev != sysStatus.connection)
    {
        emit connectionChanged(sysStatus.connection);
    }

    return sysStatus.connection;
}

bool SystemStatus::ckLogin(){
    bool prev = sysStatus.login;
#ifdef DEF_TYPE_LIB
    sysStatus.login = true;
#else
    if(nrobo->getLoginStatus(&sysStatus.login)){
        sysStatus.login = false;
    }
#endif

    if(prev != sysStatus.login){
        emit loginChanged(sysStatus.login);
    }

    return sysStatus.login;
}

bool SystemStatus::ckLocked(){

    bool prev = sysStatus.lock;
#ifdef DEF_TYPE_LIB
    sysStatus.lock = true;
#else
    if(nrobo->getLockStatus(&sysStatus.lock))
    {
        sysStatus.lock = false;
    }
#endif

    if(prev != sysStatus.lock)
    {
        emit lockChanged(sysStatus.lock);
    }

    return sysStatus.lock;
}

bool SystemStatus::ckServo(){
    bool prev = sysStatus.servo;
    sysStatus.servo = nrobo->getServoOn();

    if(prev != sysStatus.servo){
        emit servoChanged(sysStatus.servo);
    }

    return sysStatus.servo;
}

int SystemStatus::ckOverrideSpeed(){
    int prev = sysStatus.overrideSpeed;

    sysStatus.overrideSpeed = nrobo->getOverrideSpeed();

    if(prev != sysStatus.overrideSpeed){
        emit overrideSpeedChanged(sysStatus.overrideSpeed);
    }

    return sysStatus.overrideSpeed;
}

MACRO_STATUS SystemStatus::ckMacroRun(){
    MACRO_STATUS prev = sysStatus.running[0];

    for(int i=0; i<DEF_NUM_MACRO_THREAD; i++)
    {
        int stepNo[2];

        switch(nrobo->getTaskStatus(i)){
            case CNR_TASK_NOTUSED:
                sysStatus.running[i] = MACRO_READY;
                break;

            case CNR_TASK_RUNNING:
                sysStatus.running[i] = MACRO_RUNNING;
                break;

            case CNR_TASK_STOPPED:            
                if(nrobo->getRunningStepIndex(i, &stepNo[0], &stepNo[1])
                        == CN_ERR_NONE){
                    if(stepNo[0] <= 1){
                        sysStatus.running[i] = MACRO_READY;
                    }
                    else{
                        sysStatus.running[i] = MACRO_PAUSE;
                    }
                }
                else{
                    sysStatus.running[i] = MACRO_UNKNOWN;
                }
                break;

            default:
                sysStatus.running[i] = MACRO_UNKNOWN;
                break;
        }
    }

    if((nrobo->isMoving())|| (!nrobo->getHoldRun()) || (!nrobo->getHoldDoneStatus())){
        sysStatus.running[0] = MACRO_RUNNING;
    }

    if(prev != sysStatus.running[0]){
        emit macroStChanged(sysStatus.running[0]);
    }

    return sysStatus.running[0];
}

bool SystemStatus::ckHome(){
    bool prev = sysStatus.home;
    QString valName = DEF_VAL_ISHOME;
    cn_variant value;
    int error;

    if((error = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,
            valName, &value)) == CN_ERR_NONE){
        sysStatus.home = value.val.f32 == 1.0f;
    }
    else{
        sysStatus.home = value.val.f32 == 0.0f;
        //qDebug() << "ckHome err" << error << value.val.f32;
    }

    if(prev != sysStatus.home){
        emit homeStChanged(sysStatus.home);
    }

    return sysStatus.home;
}

bool SystemStatus::ckSafePose(){

    bool prev = sysStatus.safePose;
    bool isSafe = false;

#if 1
    //2024_11_18_shha
    QString valName = DEF_VAL_IS_SAFE_POSE;
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;
    int error;

    if((error = nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value)) == CN_ERR_NONE)
    {
        if(value.val.f32 == 1.0f)   isSafe = true;
    }
    else
    {
        isSafe = false; //value.val.f32 == 0.0f;
        //qDebug() << "ckHome err" << error << value.val.f32;
    }

#else
    float* joint = nrobo->getCurJoint();
    float tolerance = 0.50f;
    #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G ) || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) ||\
        (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
        if((fabs(joint[1] - dualscaraStatus.safeJoint[0])<tolerance)
            && (fabs(joint[2] -dualscaraStatus.safeJoint[1])<tolerance)
            && (fabs(joint[3] - dualscaraStatus.safeJoint[2])<tolerance)
            && (fabs(joint[4] - dualscaraStatus.safeJoint[3])<tolerance)){
            isSafe = true;
        }

    #elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)
        if((fabs(joint[1] - dualscaraStatus.safeJoint[0])<tolerance)
            && (fabs(joint[2] -dualscaraStatus.safeJoint[1])<tolerance)
            && (fabs(joint[3] - dualscaraStatus.safeJoint[2])<tolerance)
            && (fabs(joint[4] - dualscaraStatus.safeJoint[3])<tolerance)){
            isSafe = true;
        }

    #elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
        if((fabs(joint[2] - vtrDualScaraStatus.safeJoint[1]) < tolerance)
            && (fabs(joint[3] - vtrDualScaraStatus.safeJoint[2]) < tolerance)
            && (fabs(joint[4] - vtrDualScaraStatus.safeJoint[3]) < tolerance)){
            isSafe = true;
        }
    #elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
        if((fabs(joint[3] - vtrStatus.safeJoint[0]) < tolerance)
            && (fabs(joint[4] - vtrStatus.safeJoint[1]) < tolerance)
            && (fabs(joint[5] - vtrStatus.safeJoint[2]) < tolerance)
            && (fabs(joint[6] - vtrStatus.safeJoint[3]) < tolerance)){
            isSafe = true;
        }
    #endif
#endif

    sysStatus.safePose = isSafe;

    if(prev != sysStatus.safePose){
        emit safePoseChanged(sysStatus.safePose);
    }

    return sysStatus.safePose;
}

bool *SystemStatus::ckError(){

    bool prev[2];

    prev[0] = sysStatus.error[0];

    sysStatus.error[0] = nrobo->isError();

    if(prev[0] != sysStatus.error[0]){
        emit errorStChanged(sysStatus.error[0]);
    }

    prev[1] = sysStatus.error[1];

    int* pdoStatus = nrobo->getPDOT_StatusWord();
    bool isEcatError = false;

    for(int i=0; i<numAxis; i++){
        if((pdoStatus[i] & 0x8) > 0){
            isEcatError = true;
        }
    }

    sysStatus.error[1] = isEcatError;

    if(prev[1] != sysStatus.error[1]){
        emit ethercatErrorChanged(sysStatus.error[1]);
    }

    return sysStatus.error;
}

TEACH_MODE SystemStatus::ckTeachMode()
{

    TEACH_MODE prev = sysStatus.mode;

    if (!nrobo->getDryRunMode())
    {
#ifdef DEF_IS_IO
        if((digitalInput[0] & (1 << (systemIO[IN_MAUNAL] - 1))) > 0)
        {
            sysStatus.mode = TEACH_MANUAL;

            #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
                (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
                (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
                (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)|| \
                (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
                (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

                if(prev != sysStatus.mode){
                    nrobo->MA_setHint(0,(float)HINT_MODE_1);

                    #ifdef DEF_TYPE_LIB
                        nrobo->setEnabled(false);
                        nrobo->setEnabled(true);

                        nrobo->setEnabled(isGripOn);
                    #else
                        nrobo->setEnableOn(false);
                        nrobo->setEnableOn(true);
                        nrobo->setEnabled(isGripOn);
                    #endif

                    nrobo->MA_setHint(0,(float)HINT_MODE_1);
                }
            #elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)

            if(prev != sysStatus.mode){
                #ifdef DEF_TYPE_LIB
                    nrobo->setEnabled(false);
                    nrobo->setEnabled(true);

                    nrobo->setEnabled(isGripOn);
                #else
                    nrobo->setEnableOn(false);
                    nrobo->setEnableOn(true);
                    nrobo->setEnabled(isGripOn);
                #endif
            }
            #endif
        }
        else if(((digitalInput[0] & (1 << (systemIO[IN_REMOTE] - 1))) > 0)){
            if(isInterlockPass){
                sysStatus.mode = TEACH_REMOTE;
            }
            else{
                sysStatus.mode = TEACH_DENIED;
            }
        }
        else{
            sysStatus.mode = TEACH_AUTO;
        }
#else
        if(nrobo->getTeachMode()){
            sysStatus.mode = TEACH_MANUAL;
        }
        else{
            sysStatus.mode = TEACH_AUTO;
        }
#endif
    }
    else
    {
//240502 jylee tp dryrun mode
#ifdef  DEF_TP_DRYRUN_MODE
        sysStatus.mode = eDryRunKeyMode;

        if(ePreMode !=sysStatus.mode)
        {
            if(sysStatus.mode == TEACH_MANUAL)
            {
                nrobo->setEnabled(TRUE);
            }
            else
            {
                nrobo->setEnabled(FALSE);
            }
        }

        ePreMode = sysStatus.mode;
#endif
    }


    if(prev != sysStatus.mode)
    {
        emit teachModeChanged(sysStatus.mode);
    }

    return sysStatus.mode;
}


bool SystemStatus::ckTPWrite(){

    QStringList message;
    QVector<CNR_TP_MSG_STATUS> msgStatus;
    nrobo->getTPWrite(message, msgStatus);

    if(message.size() > 0){
        emit tpWriteRecieved(message, msgStatus);
        return true;
    }

    return false;
}

bool SystemStatus::ckEmergency(){

    bool prev = sysStatus.emergency;

    if(~digitalInput[0] & (1 << (systemIO[IN_EMS_STATUS] - 1))){
        sysStatus.emergency = false;
    }
    else{
        sysStatus.emergency = true;
    }

    if(prev != sysStatus.emergency){
        emit emergencyStChanged(sysStatus.emergency);
    }

    return sysStatus.emergency;
}

int SystemStatus::ckInterLock(){

    int prev = sysStatus.interlock;
    cn_variant value;
    QString valName = DEF_VAL_INTERLOCK;

    if(!nrobo->getVariableData(3, valName, &value)){
        sysStatus.interlock = value.val.f32;
    }

    if(prev != sysStatus.interlock){
        emit interLockChanged(sysStatus.interlock);
    }

    return sysStatus.interlock;
}

cn_ui32* SystemStatus::ckDigitalInput(){

    cn_ui32 prev[DEF_CR_DI_NUM_ARRAY];

    for(int i=0; i<DEF_CR_DI_NUM_ARRAY; i++){
        prev[i] = digitalInput[i];
    }

    nrobo->getDI(digitalInput, DEF_CR_DI_NUM_ARRAY);

    bool isChange = false;

    for(int i=0; i<DEF_CR_DI_NUM_ARRAY; i++){
        if(prev[i] != digitalInput[i]){
            isChange = true;
            break;
        }
    }

    if(isChange){
        emit digitalInputChanged(digitalInput);
    }

    return digitalInput;
}

cn_ui32* SystemStatus::ckDigitalOutput(){

    cn_ui32 prev[DEF_CR_DO_NUM_ARRAY];

    for(int i=0; i<DEF_CR_DO_NUM_ARRAY; i++){
        prev[i] = digitalOutput[i];
    }

    nrobo->getDO(digitalOutput, DEF_CR_DO_NUM_ARRAY);

    bool isChange = false;

    for(int i=0; i<DEF_CR_DO_NUM_ARRAY; i++){
        if(prev[i] != digitalOutput[i]){
            isChange = true;
            break;
        }
    }

    if(isChange){
        emit digitalOutputChanged(digitalOutput);
    }

    return digitalOutput;
}

float* SystemStatus::ckTorque(){

    bool isChainge = false;
    float prev[DEF_MAX_NUM_AXIS];
    int* cur;

    cur = nrobo->getMotorActualTorque();

    for(int i = 0; i<numAxis; i++){
        prev[i] = torquePercent[i];

        torquePercent[i] = (__int16_t)cur[i] / 10.0f;

        if(prev[i] != torquePercent[i]){
            isChainge = true;
        }
    }

    if(isChainge){
        emit torqueChanged(torquePercent);
    }

    return torquePercent;
}

float* SystemStatus::ckSpeed(){

    bool isChainge = false;
    float prev[DEF_MAX_NUM_AXIS];

    for(int i=0; i<numAxis; i++)
    {
        prev[i] = speed[i];
    }    

    QStringList axisType;
    float ppr[numAxis];
    float gear[numAxis];

    QStringList strlst;

    axisType = robotConfig[DEF_CONF_AXISTYPE];

    strlst = robotConfig[DEF_CONF_AXISPPR];

    for(int i=0; i<numAxis; i++){
        ppr[i] = strlst[i].toFloat();
    }

    strlst = robotConfig[DEF_CONF_AXIS_GEAR];

    for(int i=0; i<numAxis; i++){
        gear[i] = strlst[i].toFloat();
    }

    //240502 jylee Modify getSpeed
#if 0
    //int* cur;
    //cur = nrobo->getMotorActualVelocity();
#else
    long* cur;
    cur = nrobo->getPDOT_Velocity();
#endif

    for(int i = 0; i<numAxis; i++){
        if(axisType[i] == "T"){
            speed[i] = (cur[i] / ppr[i]) / gear[i];
        }
        else{
            speed[i] = (cur[i] / ppr[i]) * (360.0f / gear[i]);
        }

        if(prev[i] != speed[i]){
            isChainge = true;
        }
    }

    if(isChainge){
        emit speedChanged(speed);
    }

    return speed;
}

CNR_TEACH_COORDINATE SystemStatus::ckCoordinate(){
    CNR_TEACH_COORDINATE prev = sysStatus.coordinate;
    int coord = nrobo->getCoordinate();

    switch(coord){
        case CNR_TC_JOINT:
        case CNR_TC_BASE:
        case CNR_TC_TOOL:
        case CNR_TC_USER:
            sysStatus.coordinate = (CNR_TEACH_COORDINATE)coord;
            break;

        default:
            sysStatus.coordinate = CNR_TC_JOINT;
            break;
    }

    if(prev != sysStatus.coordinate){
        emit coordinateChanged(sysStatus.coordinate);
    }

    return sysStatus.coordinate;
}

JOG_MODE SystemStatus::ckJogMode(){
    JOG_MODE prev = sysStatus.jogMode;

    int jogSpeed = nrobo->getTeachSpeed();
    switch(jogSpeed){
        case CNR_TS_LOW:
        case CNR_TS_MID:
        case CNR_TS_HIGH:
            sysStatus.jogMode.jogSpeed = (CNR_TEACH_SPEED)jogSpeed;
            break;

        default:
            sysStatus.jogMode.jogSpeed = CNR_TS_LOW;
            break;
    }

    sysStatus.jogMode.isInchJog = nrobo->getInchingOn();

    if(prev != sysStatus.jogMode){
        emit jogModeChanged(sysStatus.jogMode);
    }

    return sysStatus.jogMode;
}

bool SystemStatus::ckIsGripOn(){
    bool prev = isGripOn;

#ifdef DEF_IS_IO

#ifdef DEF_IS_GRIP
        isGripOn = (digitalInput[0] & (1 << (systemIO[IN_GRIP] - 1))) > 0;
#else
        isGripOn = true;
#endif

#else
        isGripOn = true;
#endif        

    if(prev != isGripOn){
        emit gripStateChanged(isGripOn);
    }

    return isGripOn;
}

void SystemStatus::decodeRobotConfig(const bool isLogin){

    if(isLogin){
        bool retVal = true;
        QStringList robotConf;
        QString key;
        QString value;
        QStringList valueList;
        bool isNewLine = false;

        if(!nrobo->getRobotConf(robotConf)){
            foreach(QString strLine, robotConf){
                if(int coment = strLine.indexOf('#') > -1){
                    strLine.remove(coment, strLine.length() - coment);
                }

                if(!isNewLine){
                    QStringList elements = strLine.split('=');

                    if(elements.size() > 1){
                        key = elements[0].trimmed();
                        value = elements[1].trimmed();
                    }
                }
                else{
                    value = strLine.trimmed();
                }

                QStringList lineValues = value.split(',');

                isNewLine = false;

                foreach(QString val, lineValues){
                    val = val.trimmed();

                    if(val == "\\"){
                        isNewLine = true;
                    }
                    else{
                        valueList.append(val);
                    }
                }

                if(!isNewLine){
                    robotConfig.insert(key, valueList);
                    valueList.clear();
                    key = "";
                    value = "";
                }
            }
        }
        else{
            retVal = false;
        }

        initSystem(retVal);

#ifdef DEF_IS_IO
        //isServooff = compareSerialNum();
        isServooff = true;
#endif

        emit robotConfigLoaded(retVal);
    }
}

bool SystemStatus::isConnection(){
    return sysStatus.connection;
}

bool SystemStatus::isLogin(){
    return sysStatus.login;
}

bool SystemStatus::isLock(){
    return sysStatus.lock;
}

bool SystemStatus::isServo(){
    return sysStatus.servo;
}

MACRO_STATUS SystemStatus::getMacroSt(){
    return sysStatus.running[0];
}

bool SystemStatus::isHome(){
    return sysStatus.home;
}

bool SystemStatus::isSafePose(){
    return sysStatus.safePose;
}

bool SystemStatus::isError(){
    return sysStatus.error[0];
}

bool SystemStatus::isEcatError(){
    return sysStatus.error[1];
}

bool SystemStatus::isRunning(){
    return sysStatus.running[0] == MACRO_RUNNING;
}

TEACH_MODE SystemStatus::getMode(){
    return sysStatus.mode;
}

bool SystemStatus::isEmergency(){
    return sysStatus.emergency;
}

int SystemStatus::getInterLockFlag(){
    return sysStatus.interlock;
}

cn_ui32* SystemStatus::getDigitalInput(){
    return digitalInput;
}

cn_ui32 SystemStatus::getDigitalInput(int index){
    if((index >= 0) && (index < DEF_CR_DI_NUM_ARRAY)){
        return digitalInput[index];
    }
    else{
        return 0;
    }
}

cn_ui32* SystemStatus::getDigitalOutput(){
    return digitalOutput;
}

cn_ui32 SystemStatus::getDigitalOutput(int index){
    if((index >= 0) && (index < DEF_CR_DO_NUM_ARRAY)){
        return digitalOutput[index];
    }
    else{
        return 0;
    }
}

float* SystemStatus::getTorque(){
    return torquePercent;
}

float* SystemStatus::getSpeed(){
    return speed;
}

void SystemStatus::setControllLeds(){
    if(sysStatus.lock){

        int dosysios[6] = {systemIO[OUT_SERVOON],
                           systemIO[OUT_HOME],
                           systemIO[OUT_RUN],
                           systemIO[OUT_ERROR],
                           systemIO[OUT_AUTO],
                           systemIO[OUT_EMERGENCY]};

        int doLeds[6] = {systemIO[OUT_LED_SERVOON],
                         systemIO[OUT_LED_HOME],
                         systemIO[OUT_LED_RUN],
                         systemIO[OUT_LED_ERROR],
                         systemIO[OUT_LED_AUTO],
                         systemIO[OUT_LED_EMERGENCY]};

        if(!sysStatus.servo){
            doLeds[0] = -systemIO[OUT_LED_SERVOON];
            dosysios[0] = -systemIO[OUT_SERVOON];
        }

        if(!sysStatus.home){
            doLeds[1] = -systemIO[OUT_LED_HOME];
            dosysios[1] = -systemIO[OUT_HOME];
        }

        if(!isRunning()){
            doLeds[2] = -systemIO[OUT_LED_RUN];
            dosysios[2] = -systemIO[OUT_RUN];
        }

        if(!sysStatus.error[0]){
            doLeds[3] = -systemIO[OUT_LED_ERROR];
            dosysios[3] = -systemIO[OUT_ERROR];
        }

        if(sysStatus.mode != TEACH_REMOTE){
            doLeds[4] = -systemIO[OUT_LED_AUTO];
            dosysios[4] = -systemIO[OUT_AUTO];
        }

        if(!sysStatus.emergency){
            doLeds[5] = -systemIO[OUT_LED_EMERGENCY];
            dosysios[5] = -systemIO[OUT_EMERGENCY];
        }

        nrobo->setDO(doLeds, 6);
        nrobo->setDO(dosysios, 6);
    }
}

CNR_TEACH_COORDINATE SystemStatus::getCoordinate(){
    return sysStatus.coordinate;
}

JOG_MODE SystemStatus::getJogMode(){
    return sysStatus.jogMode;
}

QString SystemStatus::getRobotName(){
    return robotName;
}

int SystemStatus::getNumAxis(){
    return numAxis;
}

void SystemStatus::initSystem(const bool &isConf){

    if(isConf)
    {

        dlg_messagebox msg;

        QStringList axisCount = robotConfig[DEF_CONF_AXISCOUNT];
        QStringList robotData = robotConfig[DEF_CONF_ROBOTNAME];

        if(!axisCount.isEmpty())
        {
            numAxis = axisCount.first().toInt();
        }


#if 0
        //240502 jylee modify RobotModel Check
/*
        if(!robotData.isEmpty())
        {
            robotName = robotData[0].toUpper();

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)
            if(robotName != ROBOT_NAME_WTR_SD_300_G){
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)
            if(robotName != ROBOT_NAME_WTR_SD_300_P){
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
            if(robotName != ROBOT_NAME_VACTRA_SP_300){
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
            if(robotName != ROBOT_NAME_VACTRC_Q){
#endif            
                msg.msgInfo(MSG_FORBID, "warning", "Robot Setting is incorrect!");
                msg.exec();
            }
        }
*/
#else
            if(!robotData.isEmpty())
            {
                QString strDefRobotModelName = "";
                robotName = robotData[0].toUpper();
                //qDebug()<<robotName;

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)
                strDefRobotModelName = ROBOT_NAME_WTR_SD_300_G;
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)
                strDefRobotModelName = ROBOT_NAME_WTR_SD_300_P;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
                strDefRobotModelName = ROBOT_NAME_VACTRA_SP_300;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
                strDefRobotModelName = ROBOT_NAME_VACTRC_Q;
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P)
                strDefRobotModelName = ROBOT_NAME_WTR_SD_300_G_3P;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
                strDefRobotModelName = ROBOT_NAME_VACTRA_ORBIT;
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)
                strDefRobotModelName = ROBOT_NAME_ATRA_SV;
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)
                strDefRobotModelName = ROBOT_NAME_ATRA_SC;
#else
                strDefRobotModelName = "Robot Type None";
#endif
                if(robotName != strDefRobotModelName)
                {
                    msg.msgInfo(MSG_WARNING, "warning", "Robot Setting is incorrect!");
                    msg.exec();
                }

            }
#endif

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) ||(CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT) ||(CURRENT_ROBOT == ROBOT_NO_ATRA_SC) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)

        robotData = robotConfig["CPARAM_H_SAFE"];
        if(!robotData.isEmpty()){
            wtrStatus.safeDist = robotData[0].toFloat();
        }

        wtrStatus.safeJoint[0] = -wtrStatus.safeDist;
        wtrStatus.safeJoint[1] = -wtrStatus.safeDist;

#elif CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300

        for(int i=1; i<5; i++){
            robotData = robotConfig[tr("CPARAM_H%1").arg(i)];

            if(!robotData.isEmpty()){
                vtrDualScaraStatus.armLength[i - 1] = robotData[0].toFloat();
            }
        }

        robotData = robotConfig["CPARAM_H_SAFE"];

        if(!robotData.isEmpty()){
            vtrDualScaraStatus.safeDist = robotData[0].toFloat();
        }

        vtrDualScaraStatus.safeJoint[1] = vtrDualScaraStatus.safeDist;

#elif CURRENT_ROBOT == ROBOT_NO_VACTRC_Q

        robotData = robotConfig["CPARAM_H_SAFE"];

        if(!robotData.isEmpty()){
            vtrStatus.safeDist = robotData[0].toFloat();
        }

        vtrStatus.safeJoint[0] = -vtrStatus.safeDist;
        vtrStatus.safeJoint[1] = -vtrStatus.safeDist;
        vtrStatus.safeJoint[2] = -vtrStatus.safeDist;
        vtrStatus.safeJoint[3] = -vtrStatus.safeDist;
#endif

#ifndef DEF_TYPE_LIB
        if(!nrobo->lock(100)){
            setToCore(true);
        }
        else{
            connect(this, SIGNAL(lockChanged(bool)), this, SLOT(setToCore(bool)));
        }
#else
        setToCore(true);
#endif
    }
}

void SystemStatus::setToCore(const bool &lockMode)
{

    if(lockMode)
    {
        cn_variant value;
        QStringList valNames;
        QList<cn_variant> values;
        float mainSpeed;

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, VAR_MAIN_SPEED, &value) == CN_ERR_NONE)
        {
            mainSpeed = value.val.f32;
        }
        else{
            mainSpeed = nrobo->getOverrideSpeed();
        }
        nrobo->setSpeed(mainSpeed);

        valNames.append(DEF_VAL_ROBOTNAME);
        value.type = CNVAR_STRING;
        strcpy(value.val.str, robotName.toLower().toUtf8());
        values.append(value);

#if (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
        for(int i=0; i<4; i++){
            valNames.append(tr("arm_length[%1]").arg(i));
            value.type = CNVAR_FLOAT;
            value.val.f32 = vtrDualScaraStatus.armLength[i];
            values.append(value);
        }

        for(int i=0; i<4; i++){
            valNames.append(tr("efem_geo[%1]").arg(i));
            value.type = CNVAR_FLOAT;
            value.val.f32 = vtrDualScaraStatus.efemGeo[i];
            values.append(value);

            valNames.append(tr("hand_geo[%1]").arg(i));
            value.type = CNVAR_FLOAT;
            value.val.f32 = vtrDualScaraStatus.handGeo[i];
            values.append(value);
        }

        valNames.append("safe_dist");
        value.type = CNVAR_FLOAT;
        value.val.f32 = vtrDualScaraStatus.safeDist;
        values.append(value);

#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)

#endif
        valNames.append(DEF_VAL_INITVALUE);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 1.0f;
        values.append(value);

        valNames.append(DEF_VAL_ISHOME);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);

        nrobo->setVariables(valNames, values);

        nrobo->setTeachMode(false);

#ifdef DEF_TYPE_LIB
        //nrobo->setRunSequenceTimer(0.1f, 0.4f, 0.7f);

        nrobo->clearLogMask();
        nrobo->addLogMask(2, 2);    // mask 'program finished' log
#else
        nrobo->setCommandCycleTime(1);
#endif

        nrobo->executeProgram(1, DEF_MACRO_BACKGROUND, -1);

        disconnect(this, SIGNAL(lockChanged(bool)), this, SLOT(setToCore(bool)));
    }
}

void SystemStatus::errorReset(){

#ifndef DEF_TYPE_LIB
    errResetMode = ERR_RESET_START;
#else
    nrobo->resetAllError(true);
#endif

    if(nrobo->getTaskStatus(1) != CNR_TASK_RUNNING){
        nrobo->executeProgram(1, DEF_MACRO_BACKGROUND, -1);
    }
}

void SystemStatus::errResetExecuter(){

    switch(errResetMode){
        case ERR_RESET_FINISHED:
            break;

        case ERR_RESET_START:
            if(isEcatError()){
                nrobo->resetEcatError();

                errResetMode = ERR_RESET_ECAT;
            }
            else if(isError()){
                nrobo->resetError();

                errResetMode = ERR_RESET_GLOBAL;
            }
            else{
                errResetMode = ERR_RESET_FINISHED;
            }
            break;

        case ERR_RESET_ECAT:
            if(!isEcatError()){
                nrobo->resetError();

                errResetMode = ERR_RESET_GLOBAL;
            }
            break;

        case ERR_RESET_GLOBAL:
            if(!isError()){
                errResetMode = ERR_RESET_FINISHED;

                if(nrobo->getTaskStatus(1) != CNR_TASK_RUNNING){
                    nrobo->executeProgram(1, DEF_MACRO_BACKGROUND, -1);
                }
            }
            break;

        default:
            errResetMode = ERR_RESET_FINISHED;
            break;
    }
}

bool SystemStatus::ckIsDryRun(){

    QString fileName = QApplication::instance()->applicationDirPath();
    fileName.append("/corecon.conf");
    QFile coreConfig(fileName);

    if(coreConfig.open(QFile::ReadOnly)){
        QString configuration = coreConfig.readAll();
        QStringList configLines = configuration.split("\n");

        foreach(QString confLine, configLines){
            if(int coment = confLine.indexOf('#') > -1){
                confLine.remove(coment, confLine.length() - coment);
            }

            QStringList elements = confLine.split("=");
            if(elements.size() > 1){
                if(elements[0].trimmed() == "DRY_RUN"){
                    if(elements[1].trimmed() == "TRUE"){
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

void SystemStatus::setInterlockPass(bool isPass){
    isInterlockPass = isPass;
}

bool SystemStatus::getInterlockPass(){
    return isInterlockPass;
}

bool SystemStatus::compareSerialNum()
{
    dlg_messagebox msg;
    QStringList valNames;
    QList<cn_variant> values;
    QString hexadecimal;
    QString loadData;
    int iSlaveCnt = 0;
    int iDriverSlaveCnt = 0;
    QVector <CNR_SLAVE_TYPE> qvecValues;

    // Load Serial Number
    int args[1] = {0x10180420};
    unsigned long dataList[3];
    memset(dataList, 0 , sizeof(dataList));

    nrobo->getSlaveCount(iSlaveCnt);
    nrobo->getSlaveType(qvecValues);

    int axisCount = nrobo->getAxisCount();

    for(int i=0; i<axisCount; i++){
        QString loadSerial = (tr(DEF_VAL_DRIVERSERIAL).arg(i));
        loadSerial.insert(0,'$');
        valNames.append(loadSerial);
    }

    if(nrobo->getVariables(valNames,values) != 0){
        msg.msgInfo(MSG_FORBID, "warning", "Save the Driver serial first!!");
        msg.exec();
        return true;
        //Debug Check none ascii
        //return false;
    }

    for(int i=0; i<iSlaveCnt; i++){
        if(qvecValues[i] == CNR_SLAVE_DRIVER){
            loadData= QString(values[iDriverSlaveCnt].val.str);
            if(nrobo->getSDO(i,args,1,dataList) != 0){
                msg.msgInfo(MSG_FORBID, "warning", "Driver Status is unstable..\nTry Rebooting Controller");
                msg.exec();
                return true;
            }
            iDriverSlaveCnt++;

            hexadecimal = QString("%1").arg(dataList[0],8,16,QLatin1Char('0'));

            if(QString::compare(loadData,hexadecimal,Qt::CaseSensitive) !=0){
                msg.msgInfo(MSG_FORBID, "warning", "Robot Serial is incorrect..");
                msg.exec();
                //SB Check data
                return true;
            }
        }
    }
    return true;
}

void SystemStatus::resetSystemIo(const QMap<SYSTEM_IO, IO_info> sysIoData){

    systemIO[IN_EMS_STATUS] = sysIoData[IN_EMS_STATUS].port;
    systemIO[IN_EXT_EMS_STATUS] = sysIoData[IN_EXT_EMS_STATUS].port;
    systemIO[IN_DOOR_CLOSE] = sysIoData[IN_DOOR_CLOSE].port;
    systemIO[IN_MAUNAL] = sysIoData[IN_MAUNAL].port;
    systemIO[IN_REMOTE] = sysIoData[IN_REMOTE].port;
    systemIO[IN_GRIP] = sysIoData[IN_GRIP].port;
    systemIO[IN_MC_STATUS] = sysIoData[IN_MC_STATUS].port;
    systemIO[IN_EMSMAIN] = sysIoData[IN_EMSMAIN].port;
    systemIO[IN_EMSHOST] = sysIoData[IN_EMSHOST].port;
    systemIO[OUT_SERVOON] = sysIoData[OUT_SERVOON].port;
    systemIO[OUT_HOME] = sysIoData[OUT_HOME].port;
    systemIO[OUT_RUN] = sysIoData[OUT_RUN].port;
    systemIO[OUT_ERROR] = sysIoData[OUT_ERROR].port;
    systemIO[OUT_AUTO] = sysIoData[OUT_AUTO].port;
    systemIO[OUT_EMERGENCY] = sysIoData[OUT_EMERGENCY].port;
    systemIO[OUT_RESET] = sysIoData[OUT_RESET].port;
    systemIO[OUT_LED_SERVOON] = sysIoData[OUT_LED_SERVOON].port;
    systemIO[OUT_LED_HOME] = sysIoData[OUT_LED_HOME].port;
    systemIO[OUT_LED_RUN] = sysIoData[OUT_LED_RUN].port;
    systemIO[OUT_LED_ERROR] = sysIoData[OUT_LED_ERROR].port;
    systemIO[OUT_LED_AUTO] = sysIoData[OUT_LED_AUTO].port;
    systemIO[OUT_LED_EMERGENCY] = sysIoData[OUT_LED_EMERGENCY].port;
}

int SystemStatus :: setLoginLevel(LOGIN_LEVEL level)
{
    sysStatus.loginLevel = level;
    return 0;
}

LOGIN_LEVEL SystemStatus :: getLoginLevel()
{
    return sysStatus.loginLevel;
}

/**
 * @brief SystemStatus::setConnectionStatus
 * @details Ethernet 연결 상태 설정 함수
 * @author shha
 * @date 2025_04_15
 * @param [in] bool status\n
 *             true : connection
 *             false : disconnection
 * @section usedby
 *          comm_version_01.cpp void : comm_version_01::onNewConnect()\n
 *          comm_version_01.cpp void : comm_version_01::onDisconnect()
 */
void SystemStatus :: setConnectionStatus(bool status)
{
    sysStatus.ConnectionStatus = status;
}

/**
 * @brief SystemStatus::getConnectionStatus
 * @details Ethernet 연결 상태 return 함수
 * @author shha
 * @date 2025_04_15
 * @return bool status\n
 *             true : connection
 *             false : disconnection
 * @section usedby
 *          mainwindow.cpp void : MainWindow::updateClock()\n
 */
bool SystemStatus :: getConnectionStatus(void)
{
    return sysStatus.ConnectionStatus;
}
