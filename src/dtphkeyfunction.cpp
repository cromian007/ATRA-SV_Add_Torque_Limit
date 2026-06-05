#include "dtphkeyfunction.h"
#include "dlg_messagebox.h"
#include <QApplication>
#include <QDebug>

DTPHkeyFunction* DTPHkeyFunction::instance = NULL;

DTPHkeyFunction* DTPHkeyFunction::getInstance(){
    if(instance == NULL){
        instance = new DTPHkeyFunction();
    }

    return instance;
}

DTPHkeyFunction::DTPHkeyFunction(QObject *parent) : QObject(parent),
        system(SystemStatus::getInstance()),
        axis(SetupJogAxis::getInstance())
{

    initFunction();
    initFuncList();

    curCoord = system->getCoordinate();

    connect(system, SIGNAL(coordinateChanged(CNR_TEACH_COORDINATE)), this, SLOT(onCoordChanged(CNR_TEACH_COORDINATE)));
    connect(axis, SIGNAL(axisUpdate()), this, SLOT(updateJogAxis()));

    connect(this, SIGNAL(pageRequest(bool)), this, SLOT(onPageRequest(bool)));
    connect(this, SIGNAL(pageChanged(int)), this, SLOT(onPageChanged(int)));

    app = (QApplication*)QApplication::instance();

#ifdef PROTECT_SINGULAR
    //2024_02_14_shha protect_singular
    QTimer *timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(onTimer()));
    timer->start(20);
#endif
}

void DTPHkeyFunction::start(){
    app->installEventFilter(this);
    qDebug() << "Key Event Start";
}

void DTPHkeyFunction::stop(){
    app->removeEventFilter(this);
    qDebug() << "Key Event Stop";
}

void DTPHkeyFunction::initFunction(){
    functionMap.insert(DTPH_KEYPAD_NONE, nullFunction);

//240502 jylee tp dryrun mode
#ifdef DEF_TP_DRYRUN_MODE
    functionMap.insert(DTPH_KEYPAD_UP, DryRunKeySwitch);
#else
    functionMap.insert(DTPH_KEYPAD_UP, nullFunction);
#endif
    //functionMap.insert(DTPH_KEYPAD_UP, nullFunction);
    functionMap.insert(DTPH_KEYPAD_DOWN, nullFunction);
    functionMap.insert(DTPH_KEYPAD_LEFT, nullFunction);
    functionMap.insert(DTPH_KEYPAD_RIGHT, nullFunction);
    functionMap.insert(DTPH_KEYPAD_F6, coordiShift);
    functionMap.insert(DTPH_KEYPAD_F7, errorReset);
    functionMap.insert(DTPH_KEYPAD_F8, servoControl);
    functionMap.insert(DTPH_KEYPAD_A, nullFunction);
    functionMap.insert(DTPH_KEYPAD_B, nullFunction);
    functionMap.insert(DTPH_KEYPAD_C, nullFunction);
    functionMap.insert(DTPH_KEYPAD_D, nullFunction);
    functionMap.insert(DTPH_KEYPAD_E, nullFunction);
    functionMap.insert(DTPH_KEYPAD_F, nullFunction);
    functionMap.insert(DTPH_KEYPAD_G, nullFunction);
    functionMap.insert(DTPH_KEYPAD_H, nullFunction);
    functionMap.insert(DTPH_KEYPAD_I, nullFunction);
    functionMap.insert(DTPH_KEYPAD_J, nullFunction);
    functionMap.insert(DTPH_KEYPAD_K, speedControl);
    functionMap.insert(DTPH_KEYPAD_L, speedControl);
    functionMap.insert(DTPH_KEYPAD_UNKOWN, nullFunction);
}

void DTPHkeyFunction::initFuncList(){
    jogFuncList.append(nullFunction);
    jogFuncList.append(jogAxis1);
    jogFuncList.append(jogAxis2);
    jogFuncList.append(jogAxis3);
    jogFuncList.append(jogAxis4);
    jogFuncList.append(jogAxis5);
    jogFuncList.append(jogAxis6);
    jogFuncList.append(jogAxis7);
    jogFuncList.append(jogAxis8);
}

void DTPHkeyFunction::updateJogAxis(){

    curPage = 1;

    for(int i=0; i<2; i++){

        int axisNum = axis->getNumAxis(i);
        int numAxisUse;

        if(axisNum > DEF_DTP7_NUM_AXISKEY){
            numAxisUse = DEF_DTP7_NUM_AXISKEY - 1;
        }
        else{
            numAxisUse = axisNum;
        }

        numPage[i] = ceil((double)axisNum / (double)numAxisUse);
        functionPage[i].clear();

        QMap<int, int> funcMap;

        foreach(AXIS_INFO info, axis->getAxisList(i)){
            funcMap.insert(info.pos, info.id);
        }

        for(int j=0; j<numPage[i]; j++){
            QMap <int, int> funcNo;

            for(int k=1; k<=numAxisUse; k++){
                if(funcMap.contains(k + (numAxisUse * j))){
                    funcNo.insert(k, funcMap[k + (numAxisUse * j)]);
                }
            }

            functionPage[i].append(funcNo);
        }
    }

    onCoordChanged(curCoord);
}

bool DTPHkeyFunction::eventFilter(QObject *obj, QEvent *event){

    QKeyEvent* keyEvent = (QKeyEvent*)event;
    ENUM_DTPH_KEYPAD key = (ENUM_DTPH_KEYPAD)keyEvent->key();

#ifdef PROTECT_SINGULAR
    //2024_02_14_shha protect_singular
    if( event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease)
        RobotManager.InsertKeyValue((char)key, (char)event->type());
#endif

    if(event->type() == QEvent::KeyPress){

        switch(key){
            case DTPH_KEYPAD_UP:
            case DTPH_KEYPAD_DOWN:
            case DTPH_KEYPAD_LEFT:
            case DTPH_KEYPAD_RIGHT:
            case DTPH_KEYPAD_F6:
            case DTPH_KEYPAD_F7:
            case DTPH_KEYPAD_F8:
            case DTPH_KEYPAD_A:
            case DTPH_KEYPAD_C:
            case DTPH_KEYPAD_E:
            case DTPH_KEYPAD_G:
            case DTPH_KEYPAD_I:
            case DTPH_KEYPAD_K:
#ifdef PROTECT_SINGULAR
                //2024_02_14_shha protect_singular
                if(key >= DTPH_KEYPAD_A && key <= DTPH_KEYPAD_K)
                {
                    qDebug()<< Q_FUNC_INFO;
                    if( RobotManager.getCurSingularCond() == false)//2024_01_09_shha
                        functionMap[key](1, false); // 1 is Press mode
                }
                else
#endif
                functionMap[key](1, false); // 1 is Press mode
                break;

            case DTPH_KEYPAD_B:
            case DTPH_KEYPAD_D:
            case DTPH_KEYPAD_F:
            case DTPH_KEYPAD_H:
            case DTPH_KEYPAD_J:
            case DTPH_KEYPAD_L:
#ifdef PROTECT_SINGULAR
                //2024_02_14_shha protect_singular
                if(key >= DTPH_KEYPAD_A && key <= DTPH_KEYPAD_K)
                {
                    if( RobotManager.getCurSingularCond() == false)//2024_01_09_shha
                        functionMap[key](1, true); // 1 is Press mode
                }
                else
#endif
                functionMap[key](1, true);
                break;

            default:
                break;
        }

        return true;
    }
    else if(event->type() == QEvent::KeyRelease){

        switch(key){
            case DTPH_KEYPAD_A:
            case DTPH_KEYPAD_C:
            case DTPH_KEYPAD_E:
            case DTPH_KEYPAD_G:
            case DTPH_KEYPAD_I:
            case DTPH_KEYPAD_K:
                functionMap[key](0, false); // 0 is Release mode
                break;

            case DTPH_KEYPAD_B:
            case DTPH_KEYPAD_D:
            case DTPH_KEYPAD_F:
            case DTPH_KEYPAD_H:
            case DTPH_KEYPAD_J:
            case DTPH_KEYPAD_L:
                functionMap[key](0, true);
                break;

            default:
                break;
        }

        return true;
    }

    return QObject::eventFilter(obj,event);
}

void DTPHkeyFunction::nullFunction(int, bool){

}

//240502 jylee tp dryrun mode
#ifdef  DEF_TP_DRYRUN_MODE
void DTPHkeyFunction::DryRunKeySwitch(int, bool)
{

    switch(SystemStatus::getInstance()->eDryRunKeyMode)
    {
        case TEACH_AUTO:
            SystemStatus::getInstance()->eDryRunKeyMode = TEACH_MANUAL;
            break;

        case TEACH_MANUAL:
            SystemStatus::getInstance()->eDryRunKeyMode = TEACH_REMOTE;
            break;

        case TEACH_REMOTE:
            SystemStatus::getInstance()->eDryRunKeyMode = TEACH_AUTO;
            break;

        case TEACH_DENIED:
        case TEACH_UNKNOWN:
        default:
            SystemStatus::getInstance()->eDryRunKeyMode = TEACH_AUTO;
            break;
    }
}
#endif


void DTPHkeyFunction::coordiShift(int mode, bool)
{

#ifdef PROTECT_SINGULAR2
    //2024_07_15_shha protect_singular2
    if(nrobo->isMoving()) return;
#endif

    if(mode){
        int coord = nrobo->getCoordinate();

        bool useUserCoord = false;
        nrobo->getUseUserCoordFlag(&useUserCoord);

        if(useUserCoord){
            if(coord == 0){
                coord = 3;
            }
            else{
                coord = 0;
            }
        }
        else{
              // 19.06.26 Mun revision
//            if(++coord >= 3){
//                coord = 0;
//            }
            if(coord == 0) coord = 2;
            else coord = 0;
        }

        nrobo->setCoordinate(coord);
    }
}

void DTPHkeyFunction::errorReset(int mode, bool){

    if(mode){
        SystemStatus::getInstance()->errorReset();
    }
}

void DTPHkeyFunction::servoControl(int mode, bool){

    dlg_messagebox msg;

    if(mode){
        switch (SystemStatus::getInstance()->getMode()){
            case TEACH_REMOTE:
            case TEACH_DENIED:
                msg.msgInfo(MSG_FORBID, "Error", "Switch to other Mode");
                msg.exec();
                return;
            break;
        default:
            break;
        }

#if (IS_DRY_RUN == 1)
        nrobo->setServoOn((!SystemStatus::getInstance()->isServo()));
#else
        nrobo->setServoOn((!SystemStatus::getInstance()->isServo())
                          & (SystemStatus::getInstance()->isServooff));
#endif
    }
}

void DTPHkeyFunction::jogAxis1(int mode, bool isPlus){

    unsigned int flag = 0x0001 << 0;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::jogAxis2(int mode, bool isPlus){

    unsigned int flag = 0x0001 << 1;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::jogAxis3(int mode, bool isPlus){

    unsigned int flag = 0x0001 << 2;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::jogAxis4(int mode, bool isPlus){


#if ( ( CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P || CURRENT_ROBOT == ROBOT_NO_ATRA_SV) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
    unsigned int flag = (0x0001 << 3) | (0x0001 << 4);
#else
    unsigned int flag = 0x0001 << 3;
#endif
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::jogAxis5(int mode, bool isPlus){

#if (( CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P || CURRENT_ROBOT == ROBOT_NO_ATRA_SV) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
    unsigned int flag = (0x0001 << 3) | (0x0001 << 4);
#else
    unsigned int flag = 0x0001 << 4;
#endif
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::jogAxis6(int mode, bool isPlus){

    unsigned int flag = 0x0001 << 5;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::jogAxis7(int mode, bool isPlus){

    unsigned int flag = 0x0001 << 6;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::jogAxis8(int mode, bool isPlus){

    unsigned int flag = 0x0001 << 7;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPHkeyFunction::speedControl(int mode, bool isPlus){

    dlg_messagebox msg;

    if(SystemStatus::getInstance()->getMode() == TEACH_REMOTE)
    {
        //qDebug(" >>>> %s <<<<" , Q_FUNC_INFO);
        msg.msgInfo(MSG_FORBID,"Illegal mode","Switch to other mode");
        msg.exec();
        return;
    }
    if(mode)
    {
        int speed;

        if(nrobo->getTeachMode())
        {
            speed = nrobo->getTeachSpeed();

            if(isPlus){
                if(++speed > 2){
                    speed = 2;
                }
            }
            else{
                if(--speed < 0){
                    speed = 0;
                }
            }

            nrobo->setTeachSpeed(speed);
        }
        else
        {
            qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>>>";

            speed = nrobo->getOverrideSpeed();

#if((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) ||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)) ||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

                if(isPlus)
                {
#if 0
                    switch(speed)
                    {
                        case DEF_ROBOT_SPEED_HIGH :
                            break;
                        case DEF_ROBOT_SPEED_MID :
                            speed = DEF_ROBOT_SPEED_HIGH;
                            break;
                        case DEF_ROBOT_SPEED_LOW :
                            speed = DEF_ROBOT_SPEED_MID;
                            break;
                    }
#else
                    //2025_01_23_shha SpeedTable
                    if(speed == robot_info.MainSpeedTable.value(MID_SPEED))
                        speed = robot_info.MainSpeedTable.value(HIGH_SPEED);
                    else if(speed == robot_info.MainSpeedTable.value(LOW_SPEED))
                        speed = robot_info.MainSpeedTable.value(MID_SPEED);
#endif
                    coreSetSpeed(speed);
                }
                else
                {
#if 0
                    switch(speed)
                    {
                        case DEF_ROBOT_SPEED_HIGH :
                             speed = DEF_ROBOT_SPEED_MID;
                            break;
                        case DEF_ROBOT_SPEED_MID :
                            speed = DEF_ROBOT_SPEED_LOW;
                            break;
                        case DEF_ROBOT_SPEED_LOW :
                            break;
                    }
#else
                     //2025_01_23_shha SpeedTable
                    if(speed == robot_info.MainSpeedTable.value(HIGH_SPEED))
                        speed = robot_info.MainSpeedTable.value(MID_SPEED);
                    else if(speed == robot_info.MainSpeedTable.value(MID_SPEED))
                        speed = robot_info.MainSpeedTable.value(LOW_SPEED);
#endif
                    coreSetSpeed(speed);
                }
#else
                if(isPlus){
                    speed = speed + 5;
                    if(speed <= 100){
//                    nrobo->setSpeed(speed);
                    coreSetSpeed(speed);
                }
            }
                else{
                    speed = speed - 5;
                    if(speed >= 5){
//                    nrobo->setSpeed(speed);
                    coreSetSpeed(speed);
                }
            }
#endif
            }
        }
}

void DTPHkeyFunction::pageControl(int mode, bool isPlus){

    if(mode){
        DTPHkeyFunction* dtpKey = DTPHkeyFunction::getInstance();
        emit dtpKey->pageRequest(isPlus);
    }
}

void DTPHkeyFunction::onPageRequest(const bool &isPlus){

    int coord = 0;

    switch(curCoord)
    {
        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            coord = 1;
            break;

        default :
            coord = 0;
            break;
    }

    if(isPlus){
        if(curPage < numPage[coord]){
            emit pageChanged(++curPage);
        }
    }
    else{
        if(curPage > 1){
            emit pageChanged(--curPage);
        }
    }
}


void DTPHkeyFunction::onCoordChanged(const CNR_TEACH_COORDINATE &coord){

    curCoord = coord;
    emit pageChanged(1);
}

void DTPHkeyFunction::onPageChanged(const int &page){
    curPage = page;

    updateKeyFunction();
}

void DTPHkeyFunction::updateKeyFunction(){

    int index = curPage - 1;
    int coord = 0;

    initFunction();

    switch(curCoord){
        case CNR_TC_JOINT:
            coord = 0;
            break;
        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            coord = 1;
            break;

        default :
            coord = 0;
            break;
    }

    if((functionPage[coord].size() > index) && (curPage > 0)){
        QList<int> keyList = functionPage[coord][index].keys();

        for(int i=1; i<=DEF_DTP7_NUM_AXISKEY; i++){

            if(keyList.contains(i)){
                setKeyLineJog(i, functionPage[coord][index][i]);
            }
        }
    }

    if(numPage[coord] > 1){
        functionMap.insert(DTPH_KEYPAD_I, pageControl);
        functionMap.insert(DTPH_KEYPAD_J, pageControl);
    }
}

void DTPHkeyFunction::setKeyLineJog(int lineNo, unsigned int axisNo){

    if((int)(axisNo+1) < jogFuncList.size()){
        switch (lineNo) {
        case 1:
            functionMap.insert(DTPH_KEYPAD_A, jogFuncList[axisNo]);
            functionMap.insert(DTPH_KEYPAD_B, jogFuncList[axisNo]);
            break;
        case 2:
            functionMap.insert(DTPH_KEYPAD_C, jogFuncList[axisNo]);
            functionMap.insert(DTPH_KEYPAD_D, jogFuncList[axisNo]);
            break;
        case 3:
            functionMap.insert(DTPH_KEYPAD_E, jogFuncList[axisNo]);
            functionMap.insert(DTPH_KEYPAD_F, jogFuncList[axisNo]);
            break;
        case 4:
            functionMap.insert(DTPH_KEYPAD_G, jogFuncList[axisNo]);
            functionMap.insert(DTPH_KEYPAD_H, jogFuncList[axisNo]);
            break;
        case 5:
            functionMap.insert(DTPH_KEYPAD_I, jogFuncList[axisNo]);
            functionMap.insert(DTPH_KEYPAD_J, jogFuncList[axisNo]);
            break;
        default:
            break;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////////
#ifdef PROTECT_SINGULAR  //2024_02_14_shha protect_singular
void DTPHkeyFunction::onTimer()
{
    if( (system->getMode() == TEACH_MANUAL) && (system->isServo() == true) && (RobotManager.getJogOn() == true) )
        CheckSingularity();
}

QMessageBox *qMsg = new QMessageBox;

void DTPHkeyFunction :: AxisJog(int coord, char axis, char dir)//dir 1:plus, -1:minus, 0:stop
{
    int keypad[DEF_MAX_NUM_AXIS] = {0, };
    int jog[DEF_MAX_NUM_AXIS] = {0, };
    int i=0, p=0, m=0;
    int x, y, z;

    RobotManager.getAxisJogState(keypad);//keypad

    if(coord == CNR_TC_JOINT)
        memcpy(jog, keypad, sizeof(jog));
    else if(coord == CNR_TC_TOOL)
    {
       jog[0] = keypad[1]; //x
       jog[1] = keypad[2]; //y
       jog[2] = keypad[0]; //z
       jog[3] = keypad[3]; //t
    }

    //stop
    if(dir==0 && jog[axis] != 0)
    {
        if(jog[axis]>0)//plus
        {
             p = 0x01 << axis;
             m=0;
        }
        else if(jog[axis]<0)    //minus
        {
             m = 0x01 << axis;
             p=0;
        }

        //qDebug("DTPHkeyFunction:: AxisJog axis %d %d, p %d, m %d", jog[axis], axis, p, m);
        nrobo->setJogOff(p, m);
    }

}

void DTPHkeyFunction::setWarnning(QString title, QString msg)
{
    if(qMsg->isHidden()==true)
    {
        //qDebug("%s", msg.toLocal8Bit().data());
        qMsg->setWindowTitle(title);
        qMsg->setIcon(QMessageBox::Warning);
        qMsg->setText(msg);
        qMsg->setGeometry(200, 200, 400, 200);
        qMsg->exec();
    }
}

void DTPHkeyFunction :: CheckSingularity()
{
        //coordinate check,                             //singularity range check
    if( (system->getCoordinate() != CNR_TC_TOOL) || (RobotManager.getCurSingularCond() != true) )
            return;
#ifdef PROTECT_SINGULAR2
    //2024_07_15_shha
    nrobo->setTeachSpeed(0);
#endif

    //Jog stop(Trans Jog)
    AxisJog(CNR_TC_TOOL, 0, 0);//x
    AxisJog(CNR_TC_TOOL, 1, 0);//y
    AxisJog(CNR_TC_TOOL, 2, 0);//z
    AxisJog(CNR_TC_TOOL, 3, 0);//T

#ifdef PROTECT_SINGULAR2
    //2024_07_15_shha
    nrobo->setDTPBuzzerOn(5,3);
#endif

    QString msg, msg1, msg2, title;
    title = "ENTERING THE SINGULARITY RANGE";
    msg = "Change to joint coordinates.\n\n";
//
    msg1=  "Current R :"+ QString::number(robot_info.fCurJnt[2]) + "\n" +
            "R range(" + QString::number(robot_info.RLimit[0]) + "~" + QString::number(robot_info.RLimit[1]) + ")" + "\n";
//
    msg2=   "Current Tool spacing(L-U) :"+ QString::number( fabs(robot_info.fCurJnt[3] - robot_info.fCurJnt[4])) + "\n" +
            "Tool-spacing range(" + QString::number(robot_info.TLimit[0]) + "~" + QString::number(robot_info.TLimit[1]) + ")" + "\n";
//
    msg = msg + msg1 + msg2;
    setWarnning(title, msg);
}
#endif
