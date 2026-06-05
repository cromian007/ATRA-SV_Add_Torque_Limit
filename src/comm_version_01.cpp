#include "comm_version_01.h"
#include "./Raon/Manager/CManagerRobot.h"  //2025_01_23_shha SpeedTable
#include "datamanager_robo.h"

SaveThread* SaveThread::instance = NULL;
SaveThread* SaveThread::getInstance(){
    if(instance == NULL){
        instance = new SaveThread();
    }
    return instance;
}

void SaveThread::fnSaveThread()
{
    while(1)
    {
        //qDebug() << Q_FUNC_INFO;    //2025_03_31_shha no signal test
        sleep(60);//sec
        emit SaveThreadRun();
    }
}

comm_version_01* comm_version_01::instance = NULL;
comm_version_01* comm_version_01::getInstance(){
    if(instance == NULL){
        instance = new comm_version_01();
    }
    return instance;
}

comm_version_01::comm_version_01(QObject *parent){
    setParent(parent);

    server = new QTcpServer(this);
    system = SystemStatus::getInstance();
    commError = comm_errorcode_msg::getInstance();
    station = job_test_station::getInstance();
    sdoMonitor = monitor_sdo_data::getInstance();
    interlock = setup_interlock::getInstance();
    pSaveThread = SaveThread::getInstance();

    initSetting();

    QTimer* mainTimer = new QTimer(this);
    QTimer* subTimer = new QTimer(this);
    connect(mainTimer, SIGNAL(timeout()), this, SLOT(excuteComm()));
    connect(subTimer, SIGNAL(timeout()), this, SLOT(initCheck()));
    connect(subTimer, SIGNAL(timeout()), this, SLOT(delayExecuter()));

    pSaveThread->moveToThread(&thSaveThread);
    connect(&thSaveThread,SIGNAL(started()),pSaveThread,SLOT(fnSaveThread()));
    connect(pSaveThread,SIGNAL(SaveThreadRun()),this,SLOT(fnSaveVariable()));

    mainTimer->start(1);
    subTimer->start(1);
}

void comm_version_01::initSetting(){

    client = NULL;

    portNo = 0;
    isAWC = false;
    isMAPCAL = false;
    isAutoResponse = false;
    interlockSize = 0;

    commIndex[0] = -1;
    commIndex[1] = -1;

    watchdog.waitTime = 300;
    watchdog.remainTime = -1;

    delayInitTimer.remainTime = -1;

    g_iInitFlag = 0;
    g_iGotoStep = 0;

    gque_pop_cnt = 0;
    gque_push_cnt = 0;

    commMap["HELLO"] = CMD_HELLO;
    commMap["SON"] = CMD_SON;
    commMap["SOFF"] = CMD_SOFF;
    commMap["HOME"] = CMD_HOME;
    commMap["READY"] = CMD_READY;
    commMap["INIT"] = CMD_INIT;
    commMap["PICK"] = CMD_PICK;
    commMap["PLACE"] = CMD_PLACE;
    commMap["GOTO"] = CMD_GOTO;
    commMap["PAUSE"] = CMD_PAUSE;
    commMap["RESUME"] = CMD_RESUME;
    commMap["STOP"] = CMD_STOP;
    commMap["AWC"] = CMD_AWC;
    commMap["DPICK"] = CMD_DPICK;
    commMap["ACT"] = CMD_ACT;    
    commMap["MAP"] = CMD_MAP;
    commMap["EVENT"] = CMD_EVENT;
    commMap["RESET"] = CMD_RESET;
    commMap["WCHECK"] = CMD_WCHECK;

    commMap["RQ POS"] = CMD_RQ_POS;
    commMap["RQ STATUS"] = CMD_RQ_STATUS;
    commMap["RQ PRESENT"] = CMD_RQ_PRESENT;
    commMap["RQ SPEED"] = CMD_RQ_SPEED;
    commMap["RQ STATION"] = CMD_RQ_STATION;
    commMap["RQ AWC"] = CMD_RQ_AWC;
    commMap["RQ LOAD"] = CMD_RQ_LOAD;
    commMap["RQ MAP"] = CMD_RQ_MAP;
    commMap["RQ DMAP"] = CMD_RQ_DMAP;
    commMap["RQ INTERLOCK"] = CMD_RQ_INTERLOCK;

    commMap["SET MAP"] = CMD_SET_MAP;
    commMap["SET STATION"] = CMD_SET_STATION;
    commMap["SET SPEED"] = CMD_SET_SPEED;
    commMap["SET INTERLOCK"] = CMD_SET_INTERLOCK;

#if 1
    //2024_06_13_shha ATRA-SV
    commMap["RQ RMP"] = CMD_RQ_RMP;
    commMap["RQ RMD"] = CMD_RQ_RMD;
#endif
    //2024_08_20_shha

    //2024_09_05_shha expick
    commMap["EXPICK"] = CMD_EXPICK;
    commMap["EXPLACE"] = CMD_EXPLACE;
    commMap["REPICK"] = CMD_REPICK;
    commMap["REPLACE"] = CMD_REPLACE;

    commMap["SET WAFER"] = CMD_SET_WAFER;
    commMap["AWCCAL"] = CMD_AWCCAL;
    //end 2024_09_05_shha expick

    //2025_03_18 shha protocol add reserved
    commMap["RQ STNPRM"] = CMD_RQ_STNPRM;   //reserved
    commMap["SET STNPRM"]= CMD_SET_STNPRM;  //reserved

}

bool comm_version_01::startListen(int port)
{

    bool retVal = false;
    portNo = port;

    if(server->listen(QHostAddress::Any, portNo))
    {        
        connect(server, SIGNAL(newConnection()), this, SLOT(onNewConnect()));
        retVal = true;
    }

    return retVal;
}

void comm_version_01::stopListen(){
    server->close();

    if(client != NULL)
    {
        client->disconnectFromHost();
        client = NULL;
    }
}

bool comm_version_01::reStartListen(){
    return startListen(portNo);
}

void comm_version_01::setWatchdogTime(int mSec){
    watchdog.waitTime = mSec;
}

void comm_version_01::onNewConnect(){

    QTcpSocket* oldClient = client;
    commBuffer.clear();
    client = server->nextPendingConnection();

    if(oldClient != NULL){
        oldClient->disconnectFromHost();
    }

    watchdog.commIndex = commIndex[0] - 1;

    connect(client, SIGNAL(disconnected()), this, SLOT(onDisconnect()));
    connect(client, SIGNAL(readyRead()), this, SLOT(onRequest()));

    system->setConnectionStatus(true);//2025_04_15_shha connected status
    emit writeLog(tr("client %1 [%2] connected")
                            .arg(client->peerAddress().toString())
                            .arg(client->peerPort()), LOG_SYS);
}

void comm_version_01::onDisconnect(){

    //qDebug() << Q_FUNC_INFO;
    if(QTcpSocket* oldClient = qobject_cast<QTcpSocket*>(sender()))
    {
        system->setConnectionStatus(false);//2025_04_15_shha connected status
        emit writeLog(tr("client %1 [%2] disconnected")
                            .arg(oldClient->peerAddress().toString())
                            .arg(oldClient->peerPort()), LOG_SYS);


        if(client == oldClient){
            client = NULL;
        }

        disconnect(oldClient, SIGNAL(disconnected()), this, SLOT(onDisconnect()));
        disconnect(oldClient, SIGNAL(readyRead()), this, SLOT(onRequest()));
        oldClient->deleteLater();
    }

    reStartListen();
}

void comm_version_01::onRequest()
{

    if(client != NULL)
    {

        QString readed = client->readAll().toUpper();
        commBuffer.append(readed);

        QStringList commLine = commBuffer.split(QRegExp(SPLIT_CRLF));
        commBuffer.clear();

        if((!readed.endsWith(SPLIT_CR)) && (!readed.endsWith(SPILT_LF)))
        {
            commBuffer.append(commLine.last());
            commLine.removeLast();

            if((commIndex[0] == commIndex[1]) && (watchdog.commIndex != commIndex[0]))
            {
                watchdog.commIndex = commIndex[0];
                watchdog.remainTime = watchdog.waitTime;
            }
        }
        else
        {
            watchdog.remainTime = -1;
        }

        foreach(QString comm, commLine)
        {
            if(comm.trimmed() != "")
            {

                if(comm.length() >= DEF_MAXLENGTH_COMM)
                {
                    comm.left(DEF_MAXLENGTH_COMM-1);
                    comm.append("");
                }

                int index = commIndex[0];

                if(++index >= DEF_SIZE_COMMBUFF)
                {
                    index = 0;
                }

                strcpy(commRingBuffer[index], comm.toUtf8().constData());
                commIndex[0] = index;

                emit writeLog(comm, LOG_RX);
            }
        }
    }
}

void comm_version_01::fnSaveVariable(){

    int nsize = 0;

    if(gque_pop_cnt != gque_push_cnt)
    {
        gque_pop_cnt = gque_push_cnt;
        nsize = gque_push_cnt - gque_pop_cnt;

        if(nsize < 0){
            nsize += QUE_MAX_CNT;
        }

//        for(int i= 0; i<nsize; i++)
//        {
//            gque_pop_cnt = (gque_pop_cnt+1) % QUE_MAX_CNT;
//        }

        nrobo->saveVariable();
    }
}



int comm_version_01::decodeComm(QString recvedCmd, QString &cmdId, QStringList &params)
{
    int error = ERR_NONE;
    QStringList commSplit = recvedCmd.split(" ");

    params.clear();

    //qDebug("%s >>> size %d\n", Q_FUNC_INFO, commSplit.size());
    //for(int i=0; i < commSplit.size(); i++) qDebug("[%d]%s", i, commSplit[i].toLocal8Bit().data());

    if(commSplit.size() < 1)
    {
        error = ERR_COMMMATCH;
        return error;
    }

    if((commSplit[0] == PARAM_MSG_RQ) || (commSplit[0] == PARAM_MSG_SET))
    {

        if(commSplit.size() < 2)
        {
            error = ERR_COMMMATCH;
            return error;
        }
        else
        {
            commSplit[1] = commSplit[0] + " " + commSplit[1];
            commSplit.removeFirst();
        }
    }

    switch (commMap[commSplit[0]])
    {
        case CMD_HELLO:
        case CMD_SON:
        case CMD_SOFF:
        case CMD_HOME:
        case CMD_READY:
        case CMD_PAUSE:
        case CMD_RESUME:
        case CMD_STOP:
        case CMD_INIT:
        case CMD_RESET:
        case CMD_RQ_POS:
        case CMD_RQ_STATUS:
        case CMD_RQ_SPEED:
        case CMD_RQ_AWC:
        case CMD_RQ_LOAD:
        case CMD_RQ_INTERLOCK:

        /* (commSplit.size() - 1) : number of split except for command */

            if((commSplit.size() - 1) != NUM_OF_PARAM0){error = ERR_PARAMETER;}
            else{
                cmdId = commSplit[0];
            }
            break;            

        case CMD_EVENT:
        case CMD_WCHECK:
        case CMD_SET_SPEED:
            if((commSplit.size() - 1) != NUM_OF_PARAM1){error = ERR_PARAMETER;}
            else{
                cmdId = commSplit[0];
                params.append(commSplit[1]);
            }
            break;

        case CMD_RQ_MAP:
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) ||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
            error = DecodeCommRQMap_ATRA(commSplit, cmdId, params);
            break;
#else
            if((commSplit.size() - 1) != NUM_OF_PARAM1){error = ERR_PARAMETER;}
            else
            {
                if((commSplit[1] == PARAM_MSG_DIST) || (commSplit[1] == PARAM_MSG_MAXT) ||
                   (commSplit[1] == PARAM_MSG_MINT) || (commSplit[1] == PARAM_MSG_UPMGN) ||
                   (commSplit[1] == PARAM_MSG_DNMGN)){
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                }
                else
                {
                    error = ERR_COMMMATCH;
                }
            }
            break;
#endif

        case CMD_RQ_DMAP:
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) || (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
            error = DecodeCommRQDMap_ATRA(commSplit, cmdId, params);  break;
#else

            if((commSplit.size() - 1) != NUM_OF_PARAM1){error = ERR_PARAMETER;}
            else{
                if((commSplit[1] == PARAM_MSG_STATUS) || (commSplit[1] == PARAM_MSG_THICK))
                {
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                }
                else
                {
                    error = ERR_COMMMATCH;
                }
            }
            break;
#endif
        case CMD_ACT:
            if((commSplit.size() - 1) != NUM_OF_PARAM2){error = ERR_PARAMETER;}
            else{
                cmdId = commSplit[0];
                params.append(commSplit[1]);
                params.append(commSplit[2]);
            }
            break;

        case CMD_SET_MAP:
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) || (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
        error = DecodeCommSETMap_ATRA(commSplit, cmdId, params);
        break;
#else
            if((commSplit.size() - 1) != NUM_OF_PARAM2){error = ERR_PARAMETER;}
            else{
                if((commSplit[1] == PARAM_MSG_DIST) || (commSplit[1] == PARAM_MSG_MAXT) ||
                   (commSplit[1] == PARAM_MSG_MINT) || (commSplit[1] == PARAM_MSG_UPMGN) ||
                   (commSplit[1] == PARAM_MSG_DNMGN))
                {
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                    params.append(commSplit[2]);
                }
                else{
                    error = ERR_COMMMATCH;
                }
            }
            break;
#endif
        case CMD_MAP:
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) ||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
            error=DecodeCommMap_ATRA(commSplit, cmdId, params);
            break;
#else
            if((commSplit.size() - 1) != NUM_OF_PARAM3){error = ERR_PARAMETER;}
            else{
                if((commSplit[2] == PARAM_MSG_SAFE) || (commSplit[2] == PARAM_MSG_TEACH)){
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                    params.append(commSplit[2]);
                    params.append(commSplit[3]);
                }
                else{
                    error = ERR_COMMMATCH;
                }
            }
            break;
#endif
        case CMD_RQ_STATION:
            if( ((commSplit.size() - 1) < NUM_OF_PARAM2) || ((commSplit.size() - 1) > NUM_OF_PARAM3) )
                error = ERR_PARAMETER;
            else
            {
                cmdId = commSplit[0];
                params.append(commSplit[1]);
                params.append(commSplit[2]);

                if((commSplit.size() - 1) == NUM_OF_PARAM3)
                {
                    params.append(commSplit[3]);
                }
            }
            break;

        case CMD_RQ_PRESENT:
            if((commSplit.size() - 1) != NUM_OF_PARAM2){error = ERR_PARAMETER;}
            else{
                if(commSplit[1] == PARAM_MSG_ARM){
                    cmdId = commSplit[0];
                    params.append(commSplit[2]);
                }
                else{
                    error = ERR_COMMMATCH;
                }
            }
            break;

        case CMD_SET_STATION:
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)
            if(((commSplit.size() - 1) < NUM_OF_PARAM3) ||  ((commSplit.size() - 1) == NUM_OF_PARAM4) || ((commSplit.size() - 1) == NUM_OF_PARAM5) || ((commSplit.size() - 1) == NUM_OF_PARAM6) || ((commSplit.size() - 1) > NUM_OF_PARAM7))
#elif(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
            if( ( (commSplit.size() - 1) < NUM_OF_PARAM3) ||  ((commSplit.size() - 1) == NUM_OF_PARAM5) || ( (commSplit.size() - 1) > NUM_OF_PARAM6) )
#endif
            {
                //qDebug() << Q_FUNC_INFO << ">>>>> param size : " << commSplit.size();
                error = ERR_PARAMETER;
            }
            else
            {
                cmdId = commSplit[0];
                for(int i=1 ; i<commSplit.size() ; i++) params.append(commSplit[i]);
#if 0
                cmdId = commSplit[0];
                params.append(commSplit[1]);
                params.append(commSplit[2]);
                params.append(commSplit[3]);

                if((commSplit.size() - 1) == NUM_OF_PARAM7)
                {
                    params.append(commSplit[4]);
                    params.append(commSplit[5]);
                    params.append(commSplit[6]);
                    params.append(commSplit[7]);
                }
#endif
            }
            break;

        case CMD_AWC:
            if((commSplit.size() - 1) != NUM_OF_PARAM4){error = ERR_PARAMETER;}
            else{
                if(commSplit[2] == PARAM_MSG_ARM){
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                    params.append(commSplit[3]);
                    params.append(commSplit[4]);
                }
                else{
                    error = ERR_COMMMATCH;
                }
            }
            break;

        //2024_09_05_shha expick
        case CMD_EXPICK:
        case CMD_EXPLACE:
        case CMD_REPICK:
        case CMD_REPLACE:
        //end 2024_09_05_shha expick
        case CMD_PICK:
        case CMD_PLACE:
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) //2024_08_09_shha
            error=DecodeCommPickPlace_ATRA_SV(commSplit, cmdId, params);
            break;
#else   //other Robot
            if((commSplit.size() - 1) != NUM_OF_PARAM5)
                error = ERR_PARAMETER;
            else
            {
                if((commSplit[2] == PARAM_MSG_SLOT) && (commSplit[4] == PARAM_MSG_ARM))
                {
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                    params.append(commSplit[3]);
                    params.append(commSplit[5]);
                }
                else
                {
                    error = ERR_COMMMATCH;
                }
            }
            break;
#endif
        case CMD_GOTO:
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
            error=DecodeCommGoto_ATRA_SV(commSplit, cmdId, params);
            break;
#else
            if((commSplit.size() - 1) != NUM_OF_PARAM7){error = ERR_PARAMETER;}
            else
            {
                if((commSplit[2] == PARAM_MSG_SLOT) && (commSplit[4] == PARAM_MSG_ARM)
                   && (commSplit[6] == PARAM_MSG_GOTOSTEP)){
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                    params.append(commSplit[3]);
                    params.append(commSplit[5]);
                    params.append(commSplit[7]);
                }
                else{
                    error = ERR_COMMMATCH;
                }
            }
            break;
#endif

        case CMD_DPICK:
            if( (commSplit.size() - 1) == NUM_OF_PARAM9){// DPICK 3 SLOT 5 ARM U X 110 Y -500
                if((commSplit[2] == PARAM_MSG_SLOT) && (commSplit[4] == PARAM_MSG_ARM) && (commSplit[6] == PARAM_MSG_DELTA_X) && (commSplit[8] == PARAM_MSG_DELTA_Y)){
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                    params.append(commSplit[3]);
                    params.append(commSplit[5]);
                    params.append(commSplit[7]);
                    params.append(commSplit[9]);
                }
                else{
                    error = ERR_COMMMATCH;
                }
            }
            else if( (commSplit.size() - 1) == NUM_OF_PARAM7){// DPICK 3 ARM U X 110 Y -500
                if((commSplit[2] == PARAM_MSG_ARM) && (commSplit[4] == PARAM_MSG_DELTA_X) && (commSplit[6] == PARAM_MSG_DELTA_Y)){
                    cmdId = commSplit[0];
                    params.append(commSplit[1]);
                    params.append(commSplit[3]);
                    params.append(commSplit[5]);
                    params.append(commSplit[7]);
                }
                else{
                    error = ERR_COMMMATCH;
                }
            }
            else{error = ERR_PARAMETER;}
            break;

        case CMD_SET_INTERLOCK:

            interlockSize = interlock->getNumberOfInterlock();
            if((commSplit.size() - 1) != interlockSize){error = ERR_PARAMETER;}
            else{
                cmdId = commSplit[0];

                for(int i=1; i<interlockSize + 1; i++){
                    params.append(commSplit[i]);
                }
            }
            break;
#if 1   //2024_06_13 shha
        case CMD_RQ_RMP:
            if((commSplit.size() - 1) != NUM_OF_PARAM1){error = ERR_PARAMETER;}
            else
            {
                cmdId = commSplit[0];
                params.append(commSplit[1]);    //station no.
            }
            break;

        case CMD_RQ_RMD:
            if((commSplit.size() - 1) != NUM_OF_PARAM2){error = ERR_PARAMETER;}
            else
            {
                cmdId = commSplit[0];
                params.append(commSplit[1]);    //station no.
                params.append(commSplit[2]);    //slot no.
            }
        break;
        //end 2024_06_13_shha
        case CMD_AWCCAL:
            if( ((commSplit.size() - 1) != NUM_OF_PARAM4) && ((commSplit.size() - 1) != NUM_OF_PARAM3) )
            {
                //qDebug(">>>>>>>%s size %d", Q_FUNC_INFO, commSplit.size() - 1);
                error = ERR_PARAMETER;
            }
            else if(commSplit[2] != PARAM_MSG_ARM)
                error = ERR_COMMMATCH;
            else
            {
                cmdId = commSplit[0];
                params.append(commSplit[1]);
                params.append(commSplit[3]);

                if((commSplit.size() - 1) == NUM_OF_PARAM4)
                    params.append(commSplit[4]);
                else
                    params.append("3");
            }
            break;

            //end 2024_06_13_shha

        case CMD_SET_WAFER:
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
            error = ERR_COMMMATCH;
#else
            if((commSplit.size() - 1) != NUM_OF_PARAM2)
                error = ERR_PARAMETER;
            else
            {
                cmdId = commSplit[0];
                params.append(commSplit[1]);
                params.append(commSplit[2]);
            }
            break;
#endif
        //2025_03_18_shha protocol add
        case CMD_RQ_STNPRM:
            //qDebug("%s >>>>>> RQ_STNPRM packet size %d", Q_FUNC_INFO, commSplit.size());
            if((commSplit.size() - 1) != NUM_OF_PARAM3)
                error = ERR_PARAMETER;
            else
            {
                cmdId = commSplit[0]; //cmd
                params.append(commSplit[1]); //station No
                params.append(commSplit[2]); //tab No
                params.append(commSplit[3]); //item No
            }
        break;

        case CMD_SET_STNPRM:
            //qDebug("%s >>>>>> SET_STNPRM packet size %d", Q_FUNC_INFO, commSplit.size());
            if((commSplit.size()-1) != NUM_OF_PARAM7)
                error = ERR_PARAMETER;
            else
            {
                cmdId = commSplit[0];  //cmd
                params.append(commSplit[1]);
                params.append(commSplit[3]);
                params.append(commSplit[5]);
                params.append(commSplit[7]);
            }
        break;
        //end 2025_03_18_shha protocol add
#endif
        //default:
        //    error = ERR_COMMMATCH;
        //    break;
    }

    return error;
}

void comm_version_01::excuteComm(){

    int error = ERR_NONE;

    QString cmdId = "";
    QString recvedCmd = "";
    QStringList params;

    if(commIndex[0] != commIndex[1]){

        if(++commIndex[1] >= DEF_SIZE_COMMBUFF){
            commIndex[1] = 0;
        }

        recvedCmd = tr("%1").arg(commRingBuffer[commIndex[1]]);

        if((error = decodeComm(recvedCmd, cmdId, params)) == ERR_NONE)
        {
            //qDebug() << Q_FUNC_INFO << "Recv Data : " << recvedCmd ;    ////2025_03_31_shha no signal test
            switch (commMap[cmdId]) {
                case CMD_HELLO:
                    error = cmdExecHELLO();
                    break;
                case CMD_SON:
                    error = cmdExecSON();
                    break;
                case CMD_SOFF:
                    error = cmdExecSOFF();
                    break;
                case CMD_HOME:
                    error = cmdExecHOME();
                    break;
                case CMD_READY:
                    error = cmdExecREADY();
                    break;
                case CMD_INIT:
                    error = cmdExecINIT();
                    break;
                case CMD_PICK:
                    error = cmdExecPICK(params);
                    break;
                case CMD_PLACE:
                    error = cmdExecPLACE(params);
                    break;
                case CMD_GOTO:
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
                    error = cmdExecGOTO_ATRA_SV(params); break;
#else
                    error = cmdExecGOTO(params); break;
#endif
                case CMD_PAUSE:
                    error = cmdExecPAUSE();
                    break;
                case CMD_RESUME:
                    error = cmdExecRESUME();
                    break;
                case CMD_STOP:
                    error = cmdExecSTOP();
                    break;
                case CMD_AWC:
                    error = cmdExecAWC(params);
                    break;
                case CMD_DPICK:
                    error = cmdExecDPICK(params);
                    break;
                case CMD_ACT:
                    error = cmdExecACT(params);
                    break;                    
                case CMD_MAP:
                    error = cmdExecMAP(params);
                    break;

                case CMD_EVENT:
                    error = cmdExecEVENT(params);
                    break;
                case CMD_RESET:
                    error = cmdExecRESET();
                    break;
                case CMD_WCHECK:
                    error = cmdExecWCHECK(params);
                    break;
                case CMD_RQ_MAP:
                    error = cmdExecRQMAP(params);                   
                    break;
                case CMD_RQ_DMAP:
                    error = cmdExecRQDMAP(params);
                    break;
                case CMD_RQ_POS:
                    error = cmdExecRQPOS();
                    break;
                case CMD_RQ_STATUS:
                    error = cmdExecRQSTATUS();
                    break;
                case CMD_RQ_PRESENT:
                    error = cmdExecRQPRESENT(params);
                    break;
                case CMD_RQ_SPEED:
                    error = cmdExecRQSPEED();
                    break;
                case CMD_RQ_STATION:
                    error = cmdExecRQSTATION(params);
                    break;
                case CMD_RQ_AWC:
                    error = cmdExecRQAWC();
                    break;
                case CMD_RQ_LOAD:
                    error = cmdExecRQLOAD();
                    break;
                case CMD_RQ_INTERLOCK:
                    error = cmdExecRQINTERLOCK();
                    break;
                case CMD_SET_STATION:
                    error = cmdExecSETSTATION(params);
                    break;
                case CMD_SET_SPEED:
                    error = cmdExecSETSPEED(params);
                    break;
                case CMD_SET_MAP:
                    error = cmdExecSETMAP(params);
                    break;
                case CMD_SET_INTERLOCK:
                    error = cmdExecSETINTERLOCK(params);
                    break;

                //2024_06_13_shha ATRA-SV
                case CMD_RQ_RMD: error = cmdExecRQRMD(params); break;
                case CMD_RQ_RMP: error = cmdExecRQRMP(params); break;
                //end 2024_06_13_shha ATRA-SV

                //2024_09_05_shha expick
                case CMD_EXPICK: error = cmdExecEXPICK(params); break;
                case CMD_EXPLACE: error = cmdExecEXPLACE(params); break;
                case CMD_REPICK: error = cmdExecREPICK(params); break;
                case CMD_REPLACE: error = cmdExecREPLACE(params); break;
                case CMD_AWCCAL: error = cmdExecAWCCAL(params); break;
                case CMD_SET_WAFER : error = cmdExecSetWafer(params); break;
                //end 2024_09_05_shha expick

                //2025_03_18_shha protocol add
                case CMD_RQ_STNPRM: error = cmdExecRQSTNPRM_ATRA(params); break;
                case CMD_SET_STNPRM: error = cmdExecSETSTNPRM_ATRA(params); break;
                //end 2025_03_18_shha protocol add

                default:
                    break;
            }

            if(error != ERR_NONE)
            {
                params.clear();
                params.append(QString::number(error, 10));
                response(CMD_RESPON_ERR, params);
                return;
            }
        }
        else
        {
            params.clear();
            params.append(QString::number(error, 10));
            response(CMD_RESPON_ERR, params);
            return;
        }
    }
}

void comm_version_01::response(int responId, QStringList params){

    QString retMsg = "";

    switch (responId) {
        case CMD_RESPON_ACK:
            retMsg.append(PARAM_RET_ACK);
            break;

        case CMD_RESPON_NAK:
            retMsg.append(PARAM_RET_NAK);
            break;

        case CMD_RESPON_DONE:
            retMsg.append(PARAM_RET_DONE);
            break;

        case CMD_RESPON_ERR:
            retMsg.append(PARAM_RET_ERR);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_WCHECK:
            retMsg.append(PARAM_RET_WAFER);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_POS:
            retMsg.append(PARAM_RET_POS);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_STATUS:
            retMsg.append(PARAM_RET_STATUS);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_PRESENT:
            retMsg.append(PARAM_RET_PRESENT);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_SPEED:
            retMsg.append(PARAM_RET_SPEED);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_STATION:
            retMsg.append(PARAM_RET_STATION);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_AWC:
            retMsg.append(PARAM_RET_AWC);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_LOAD:
            retMsg.append(PARAM_RET_LOAD);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_MAP:
            retMsg.append(tr("%1").arg(params[0]));

            for(int i=1; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_DMAP:

            retMsg.append(tr("%1").arg(params[0]));
            for(int i=1; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case CMD_RESPON_RQ_INTERLOCK:
            retMsg.append(PARAM_RET_INTERLOCK);

            for(int i=0; i<params.size(); i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;
        //2024_06_13_shha ATRA-SV
        case CMD_RESPON_RQ_RMD:
            retMsg.append("RMD");
            for(int i=0; i<params.size(); i++)
                retMsg.append(tr(" %1").arg(params[i]));
            break;
        case CMD_RESPON_RQ_RMP:
            retMsg.append("RMP");
            for(int i=0; i<params.size(); i++)
                retMsg.append(tr(" %1").arg(params[i]));
            break;
        //end 2024_06_13_shha ATRA-SV ATRA-SV
        default:
            break;
    }

    retMsg.append(SPLIT_CR);

    if(client != NULL)
    {
        client->write(retMsg.toUtf8());

        //2024_10_12_shha
        client->waitForBytesWritten();
    }

    emit writeLog(retMsg, LOG_TX);
}

void comm_version_01::onDone(const MACRO_STATUS &macroStatus)
{
    //qDebug(">>>> %s start", Q_FUNC_INFO);
    QStringList params;
    params.clear();

    //qDebug() << Q_FUNC_INFO << "onDone status: " <<  macroStatus;    ////2025_03_31_shha no signal test
    if(nrobo->isError())
    {
        isAWC = false;
        isMAPCAL = false;
        disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
            this, SLOT(onDone(MACRO_STATUS)));
        params.append(QString::number(commError->crError(), 10));

        //2024_10_31_shha CMD_RESPON_NAK => CMD_RESPON_ERR
        response(CMD_RESPON_ERR, params);
        return;
    }

    if(macroStatus == MACRO_READY){
        if(isAWC == true){ // in case of AWC Teaching
            awcCalDataSave();
            isAWC = false;
            isMAPCAL = false;
        }

        if(isMAPCAL == true){ // in case of AWC Teaching
            mapCalDataSave();
            isMAPCAL = false;
            isAWC = false;
        }

        disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
            this, SLOT(onDone(MACRO_STATUS)));
        response(CMD_RESPON_DONE, params);
    }
}

void comm_version_01::initCheck()
{

    int error = ERR_NONE;
    QStringList params;

    switch(g_iInitFlag){
        case 1 :
            if(system->isError())
            {
                system->errorReset();
            }
            else
            {
                delayInitTimer.remainTime = 1000;
                nrobo->setServoOn(true);
                g_iInitFlag = 2;
            }
            break;

        case 2 :
            if(system->isServo())
            {
                delayInitTimer.remainTime = 0;
                error = programRun(DEF_MACRO_HOME, false);

                if(error != ERR_NONE)
                {
                    //qDebug(">>> %s error %d", Q_FUNC_INFO, error);
                    params.clear();
                    params.append(QString::number(error, 10));
                    response(CMD_RESPON_NAK, params);

                    //2024_08_20_shha debug
                    g_iInitFlag = 0;
                    return;
                }

                g_iInitFlag = 0;

            }
            else
            {
                nrobo->setServoOn(true);
            }
            break;

        default :
            break;
    }
}

void comm_version_01::delayExecuter(){

    int servoError = 1042;
    QStringList params;

    //response delay was deleted : non used..

    if(watchdog.remainTime > 0)
    {
        if(--watchdog.remainTime == 0)
        {
            watchdog.remainTime = -1;

            params.append(QString::number(ERR_CORESYSTEM));
            //qDebug(">>> %s error case 1", Q_FUNC_INFO);
            response(CMD_RESPON_NAK, params);

            client->disconnectFromHost();
            client = NULL;

            commBuffer.clear();
        }
    }

    if(delayInitTimer.remainTime > 0)
    {
        if(--delayInitTimer.remainTime == 0)
        {
            g_iInitFlag = 0;
            delayInitTimer.params.insert(1, QString::number(servoError));
            //qDebug(">>> %s error case 2", Q_FUNC_INFO);
            response(CMD_RESPON_NAK,delayInitTimer.params);
        }
    }
}



int comm_version_01::ckParams(QStringList inputParams){

    bool isNum = true;
    unsigned int stnNo = 0;
    unsigned int slotNo = 0;
    unsigned int numSlot = 0;
    float x_offset = 0.0f;
    float y_offset = 0.0f;
    bool ck_ok = true;
    QString valName = "";
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    if(inputParams.size() < 3){
        return ERR_PARAMETER;
    }

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_COMMONMOVE;
    }

    stnNo = inputParams[0].toUInt(&isNum);

    if(!isNum){
        return ERR_STATION;
    }

    //2024_11_18_shha
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value) != 0)
        return ERR_STATION;

    if(value.val.f32 != 1.0f) return ERR_STATION;
    //end 2024_11_18_shha

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
        return ERR_STATION;
    }

    numSlot = value.val.f32;

    if(numSlot < 1){
        return ERR_STATION;
    }

    slotNo = inputParams[1].toUInt(&isNum);

    if(!isNum){
        return ERR_SLOTNO;
    }

    if(numSlot < slotNo){
        return ERR_SLOTNO;
    }

    valName = VAR_MOTION_CURRENTDUAL;

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || \
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

    if((inputParams[2] == PARAM_MSG_LOWERARM) || (inputParams[2] == PARAM_MSG_UPPERARM)){
        value.val.f32 = 0.0f;
    }
    else if(inputParams[2] == PARAM_MSG_DUALARM){
        value.val.f32 = 1.0f;
    }
    else
    {
        return ERR_HANDTYPE;
    }

#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
    if((inputParams[2] == PARAM_MSG_LEFT_LOWERARM) || (inputParams[2] == PARAM_MSG_LEFT_UPPERARM) ||
       (inputParams[2] == PARAM_MSG_RIGHT_LOWERARM) || (inputParams[2] == PARAM_MSG_RIGHT_UPPERARM)){
        value.val.f32 = 0.0f;
    }
    else if(inputParams[2] == PARAM_MSG_LOWER_DUALARM){
        value.val.f32 = 1.0f;
    }
    else if(inputParams[2] == PARAM_MSG_UPPER_DUALARM){
        value.val.f32 = 2.0f;
    }
    else{
        return ERR_HANDTYPE;
    }
#endif

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    valName = VAL_MOTION_CURRENTARM;

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)    ||\
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) ||\
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)    ||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)   ||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

    if((inputParams[2] == PARAM_MSG_LOWERARM) || (inputParams[2] == PARAM_MSG_DUALARM))
    {
        value.val.f32 = 0.0f;
    }
    else if(inputParams[2] == PARAM_MSG_UPPERARM){
        value.val.f32 = 1.0f;
    }
    else{
        return ERR_HANDTYPE;
    }
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
    if(inputParams[2] == PARAM_MSG_LEFT_LOWERARM){
        value.val.f32 = 0.0f;
    }
    else if(inputParams[2] == PARAM_MSG_LEFT_UPPERARM){
        value.val.f32 = 1.0f;
    }
    else if(inputParams[2] == PARAM_MSG_RIGHT_LOWERARM){
        value.val.f32 = 2.0f;
    }
    else if(inputParams[2] == PARAM_MSG_LEFT_LOWERARM){
        value.val.f32 = 3.0f;
    }
    else{
        return ERR_HANDTYPE;
    }
#endif

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    switch (inputParams.size())
    {
        case 4: //command : GOTO
            bool isPick;

            if(inputParams[3].length() < 2){
                return ERR_POSMATCH;
            }
            else if(inputParams[3].startsWith(PARAM_MSG_GOTOSTEP_GET)){
                isPick = true;
            }
            else if(inputParams[3].startsWith(PARAM_MSG_GOTOSTEP_PUT)){
                isPick = false;
            }
            else{
                return ERR_POSMATCH;
            }

            g_iGotoStep = inputParams[3].mid(1).toUInt(&isNum);

            valName = QString::number(g_iGotoStep);

            if(!isNum){
                return ERR_POSMATCH;
            }

            valNames.append(VAR_MOTION_CURRENTCMD);
            value.type = CNVAR_FLOAT;

            if(isPick)
            {
                value.val.f32 = 0;
            }
            else{
                value.val.f32 = 1;
            }

            values.append(value);

            break;
        default:
            break;
    }

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnNo;
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = slotNo;
    values.append(value);

    nrobo->setVariables(valNames, values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    return ERR_NONE;
}


int comm_version_01::ckDeltaPickParams(QStringList inputParams){

    bool isNum = true;
    unsigned int stnNo = 0;
    unsigned int slotNo = 0;
    unsigned int numSlot = 0;
    float x_offset = 0.0f;
    float y_offset = 0.0f;
    bool ck_ok = true;
    QString valName = "";
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    if( (inputParams.size() != 5) && (inputParams.size() != 4) )
    {
        return ERR_PARAMETER;
    }

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_COMMONMOVE;
    }

    stnNo = inputParams[0].toUInt(&isNum);

    if(!isNum)
    {
        return ERR_STATION;
    }

    //2024_11_18_shha
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value) != 0)
        return ERR_STATION;

    if(value.val.f32 != 1.0f) return ERR_STATION;
    //end 2024_11_18_shha

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
        return ERR_STATION;
    }

    numSlot = value.val.f32;

    if(numSlot < 1){
        return ERR_SLOTNO;
    }


    switch (inputParams.size()) {
        case 4: //command : DPICK 3 ARM U X 110 Y -500

            slotNo = 1;

            if(numSlot < slotNo){
                return ERR_SLOTNO;
            }

            valName = VAR_MOTION_CURRENTDUAL;

        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

            if((inputParams[1] == PARAM_MSG_LOWERARM) || (inputParams[1] == PARAM_MSG_UPPERARM)){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[1] == PARAM_MSG_DUALARM){
                value.val.f32 = 1.0f;
            }
            else{
                return ERR_HANDTYPE;
            }

        #elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
            if((inputParams[2] == PARAM_MSG_LEFT_LOWERARM) || (inputParams[2] == PARAM_MSG_LEFT_UPPERARM) ||
               (inputParams[2] == PARAM_MSG_RIGHT_LOWERARM) || (inputParams[2] == PARAM_MSG_RIGHT_UPPERARM)){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[1] == PARAM_MSG_LOWER_DUALARM){
                value.val.f32 = 1.0f;
            }
            else if(inputParams[1] == PARAM_MSG_UPPER_DUALARM){
                value.val.f32 = 2.0f;
            }
            else{
                return ERR_HANDTYPE;
            }
        #endif

            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

            valName = VAL_MOTION_CURRENTARM;

        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

            if((inputParams[1] == PARAM_MSG_LOWERARM) || (inputParams[1] == PARAM_MSG_DUALARM)){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[1] == PARAM_MSG_UPPERARM){
                value.val.f32 = 1.0f;
            }
            else{
                return ERR_HANDTYPE;
            }
        #elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
            if(inputParams[1] == PARAM_MSG_LEFT_LOWERARM){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[1] == PARAM_MSG_LEFT_UPPERARM){
                value.val.f32 = 1.0f;
            }
            else if(inputParams[1] == PARAM_MSG_RIGHT_LOWERARM){
                value.val.f32 = 2.0f;
            }
            else if(inputParams[1] == PARAM_MSG_LEFT_LOWERARM){
                value.val.f32 = 3.0f;
            }
            else{
                return ERR_HANDTYPE;
            }
        #endif

            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

            x_offset = inputParams[2].toFloat(&ck_ok)/1000;

            if(ck_ok){
                if( (x_offset > 5.000) || (x_offset < -5.000)){
                    return ERR_VALUE;
                }
                valNames.append(VAR_DPICK_OFFSET_X);
                value.type = CNVAR_FLOAT;
                value.val.f32 = x_offset;
                values.append(value);
            }
            else{
                return ERR_VALUE;
            }

            y_offset = inputParams[3].toFloat(&ck_ok)/1000;

            if(ck_ok){
                if( (y_offset > 5.000) || (y_offset < -5.000)){
                    return ERR_VALUE;
                }
                valNames.append(VAR_DPICK_OFFSET_Y);
                value.type = CNVAR_FLOAT;
                value.val.f32 = y_offset;
                values.append(value);
            }
            else{
                return ERR_VALUE;
            }

            break;

        case 5: //command : DPICK 3  SLOT 5 ARM U X 110 Y -500


            slotNo = inputParams[1].toUInt(&isNum);

            if(numSlot < slotNo){
                return ERR_SLOTNO;
            }



            valName = VAR_MOTION_CURRENTDUAL;

        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)     ||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

            if((inputParams[2] == PARAM_MSG_LOWERARM) || (inputParams[2] == PARAM_MSG_UPPERARM)){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[2] == PARAM_MSG_DUALARM){
                value.val.f32 = 1.0f;
            }
            else{
                return ERR_HANDTYPE;
            }

        #elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
            if((inputParams[2] == PARAM_MSG_LEFT_LOWERARM) || (inputParams[2] == PARAM_MSG_LEFT_UPPERARM) ||
               (inputParams[2] == PARAM_MSG_RIGHT_LOWERARM) || (inputParams[2] == PARAM_MSG_RIGHT_UPPERARM)){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[2] == PARAM_MSG_LOWER_DUALARM){
                value.val.f32 = 1.0f;
            }
            else if(inputParams[2] == PARAM_MSG_UPPER_DUALARM){
                value.val.f32 = 2.0f;
            }
            else{
                return ERR_HANDTYPE;
            }
        #endif

            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

            valName = VAL_MOTION_CURRENTARM;

        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
            (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

            if((inputParams[2] == PARAM_MSG_LOWERARM) || (inputParams[2] == PARAM_MSG_DUALARM)){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[2] == PARAM_MSG_UPPERARM)
            {
                value.val.f32 = 1.0f;
            }
            else{
                return ERR_HANDTYPE;
            }
        #elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
            if(inputParams[2] == PARAM_MSG_LEFT_LOWERARM){
                value.val.f32 = 0.0f;
            }
            else if(inputParams[2] == PARAM_MSG_LEFT_UPPERARM){
                value.val.f32 = 1.0f;
            }
            else if(inputParams[2] == PARAM_MSG_RIGHT_LOWERARM){
                value.val.f32 = 2.0f;
            }
            else if(inputParams[2] == PARAM_MSG_LEFT_LOWERARM){
                value.val.f32 = 3.0f;
            }
            else{
                return ERR_HANDTYPE;
            }
        #endif

            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);


            x_offset = inputParams[3].toFloat(&ck_ok)/1000;

            if(ck_ok){
                if( (x_offset > 5.000) || (x_offset < -5.000)){
                    return ERR_VALUE;
                }
                valNames.append(VAR_DPICK_OFFSET_X);
                value.type = CNVAR_FLOAT;
                value.val.f32 = x_offset;
                values.append(value);
            }
            else{
                return ERR_VALUE;
            }

            y_offset = inputParams[4].toFloat(&ck_ok)/1000;

            if(ck_ok){
                if( (y_offset > 5.000) || (y_offset < -5.000)){
                    return ERR_VALUE;
                }
                valNames.append(VAR_DPICK_OFFSET_Y);
                value.type = CNVAR_FLOAT;
                value.val.f32 = y_offset;
                values.append(value);
            }
            else{
                return ERR_VALUE;
            }

            break;

        default:
            return ERR_PARAMETER;
            break;
    }


    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnNo;
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = slotNo;
    values.append(value);

    nrobo->setVariables(valNames, values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    return ERR_NONE;
}





int comm_version_01::ckAWCParams(QStringList inputParams){

    QString valName;
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;
    bool isNum = false;
    unsigned int numSlot = 0;
    unsigned int slotNo = 0;
    unsigned int stnNo = 0;

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_COMMONMOVE;
    }

    stnNo = inputParams[0].toUInt(&isNum);
    if(!isNum){
        return ERR_STATION;
    }

    //2024_11_18_shha
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value) != 0)
        return ERR_STATION;

    if(value.val.f32 != 1.0f) return ERR_STATION;
    //end 2024_11_18_shha

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
        return ERR_STATION;
    }

    numSlot = value.val.f32;

    if(numSlot < 1){
        return ERR_STATION;
    }

    slotNo = 1.0f;

    valName = VAL_MOTION_CURRENTARM;

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)     ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)     ||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT) || (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT_PLUS)

    if(inputParams[1] == PARAM_MSG_LOWERARM){
        valName = VAL_MOTION_CURRENTARM;
        value.val.f32 = 0.0f;
    }
    else if(inputParams[1] == PARAM_MSG_UPPERARM){
        valName = VAL_MOTION_CURRENTARM;
        value.val.f32 = 1.0f;
    }
    else{
        return ERR_HANDTYPE;
    }
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
    if(inputParams[1] == PARAM_MSG_LEFT_LOWERARM){
        value.val.f32 = 0.0f;
    }
    else if(inputParams[1] == PARAM_MSG_LEFT_UPPERARM){
        value.val.f32 = 1.0f;
    }
    else if(inputParams[1] == PARAM_MSG_RIGHT_LOWERARM){
        value.val.f32 = 2.0f;
    }
    else if(inputParams[1] == PARAM_MSG_LEFT_LOWERARM){
        value.val.f32 = 3.0f;
    }
    else{
        return ERR_HANDTYPE;
    }
#endif

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    valName = VAR_MOTION_CURRENTDUAL;
    value.val.f32 = 0.0f; // only single_arm

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    if(inputParams.size() > 2){
        valName = VAR_AWCTEACH_COUNT;
        value.val.f32 = inputParams[2].toUInt(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
    }
    else{
        valName = VAR_AWCTEACH_COUNT;
        value.val.f32 = 3.0;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
    }

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnNo;
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = slotNo;
    values.append(value);

    nrobo->setVariables(valNames, values);

    return ERR_NONE;
}

int comm_version_01::ckMAPParams_ATRA(QStringList inputParams, QStringList &outputParams)
{

    QString valName = "";
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    QString strForm = "";
    QString strParam = "";

    float numFloatParam = 0.0f;
    int numTouchedSlot = 0;
    int numIntParam = 0;

    int mapArm = 0;
    int mapDual = 0;
    int mapCmd = 0;

    bool isNum = true;

    unsigned int stnNo = 1;
    unsigned int slotNo = 1;

    float isTeach = 0.0f;
    float isSafe = 0.0f;
    float fMax = 0.0f;
    float fMin = 0.0f;

    if(inputParams.size() == 1)//command : RQ MAP or RQ DMAP
    {

        if((inputParams[0] == PARAM_MSG_DIST) || (inputParams[0] == PARAM_MSG_MAXT) ||
           (inputParams[0] == PARAM_MSG_MINT) || (inputParams[0] == PARAM_MSG_UPMGN) ||
           (inputParams[0] == PARAM_MSG_DNMGN))
        {

            strForm.clear();

            if(inputParams[0] == PARAM_MSG_DIST)
            {

                strForm.append(PARAM_MSG_DIST);
                outputParams.append(strForm);

                valName = VAR_MAP_DISTANCE_OFFSET;
            }
            else if(inputParams[0] == PARAM_MSG_MAXT){
                strForm.append(PARAM_MSG_MAXT);
                outputParams.append(strForm);

                valName = VAR_MAP_WAFER_MAX_THRESHOLD;
            }
            else if(inputParams[0] == PARAM_MSG_MINT){
                strForm.append(PARAM_MSG_MINT);
                outputParams.append(strForm);

                valName = VAR_MAP_WAFER_MIN_THRESHOLD;
            }
            else if(inputParams[0] == PARAM_MSG_UPMGN){
                strForm.append(PARAM_MSG_UPMGN);
                outputParams.append(strForm);

                valName = VAR_MAP_Z_UP_MARGIN;
            }
            else if(inputParams[0] == PARAM_MSG_DNMGN){
                strForm.append(PARAM_MSG_DNMGN);
                outputParams.append(strForm);

                valName = VAR_MAP_Z_DOWN_MARGIN;
            }

            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numFloatParam = value.val.f32;
            strForm.clear();
            strForm.sprintf("%3.2f", numFloatParam);
            outputParams.append(strForm);
        }
        else if(inputParams[0] == PARAM_MSG_STATUS)
        {

            valName = tr(VAR_MAP_MAPED_SLOTS);

            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numTouchedSlot = (int)(value.val.f32);

            for(int i=1; i<=numTouchedSlot; i++){
                valNames.append(tr(VAR_MAP_WAFER_STATUS).arg(i));
            }

            nrobo->getVariables(valNames, values);

            strForm.append(PARAM_MSG_STATUS);
            outputParams.append(strForm);

            for(int i=0; i<numTouchedSlot; i++)
            {

                strForm.clear();
                strForm.sprintf("%02d",i+1);

                numFloatParam = values[i].val.f32;
                numIntParam = (unsigned int)(numFloatParam);

                if( (numIntParam >> 4) & 0x0001 ){
                    // crossed wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_THIN_MSG);
                }
                else if( (numIntParam >> 3) & 0x0001 ){
                    // crossed wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_CROSSED_MSG);
                }
                else if((numIntParam >> 2) & 0x0001 ){
                    // Double wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_DOUBLE_MSG);
                }
                else if((numIntParam >> 1) & 0x0001 ){
                    // One wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_ONE_MSG);
                }
                else if((numIntParam >> 0) & 0x0001 ){
                    // No wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_NO_MSG);
                }
                else{
                    // Unknown
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_UNKNOWN_MSG);
                }

                outputParams.append(strForm);
            }
        }
        else if(inputParams[0] == PARAM_MSG_THICK){

            valName = tr(VAR_MAP_MAPED_SLOTS);

            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numTouchedSlot = (int)(value.val.f32);

            for(int i=1; i<=numTouchedSlot; i++){
                valNames.append(tr(VAR_MAP_WAFER_THICKNESS).arg(i));
            }

            nrobo->getVariables(valNames, values);

            outputParams.append(PARAM_MSG_THICK);

            for(int i=0; i<numTouchedSlot; i++){

                numFloatParam = values[i].val.f32;

                strForm.clear();
                strForm.sprintf("%02d",i+1);
                outputParams.append(strForm);

                strForm.clear();
                strForm.sprintf("%3.2f",numFloatParam);
                outputParams.append(strForm);
            }
        }
        else{
            return ERR_COMMMATCH;
        }
    }    
    else if(inputParams.size() == 3){ //command : MAP

        stnNo = inputParams[0].toUInt(&isNum) ;

        if(!isNum){
            return ERR_COMMMATCH;
        }

        inputParams[2].toUInt(&isNum);

        if(isNum){
            return ERR_COMMMATCH;
        }

        strParam = inputParams[2];

        if(inputParams[1] == PARAM_MSG_TEACH){

            if (strParam == PARAM_MSG_ON){
                isTeach = 1.0f;
                isSafe = 1.0f;
            }
            else{
                return ERR_COMMMATCH;
            }
        }
        else if(inputParams[1] == PARAM_MSG_SAFE)
        {

            if (strParam == PARAM_MSG_ON){
                isTeach = 0.0f;
                isSafe = 1.0f;
            }
            else if (strParam == PARAM_MSG_OFF){
                isTeach = 0.0f;
                isSafe = 0.0f;
            }
            else{
                return ERR_COMMMATCH;
            }
        }
        else{
            return ERR_COMMMATCH;
        }

        valName = VAR_MAP_ARM;

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
            return ERR_COREVALUE;
        }

        mapArm = value.val.f32;

        valName = VAR_MAP_DUAL;

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
            return ERR_COREVALUE;
        }

        mapDual = value.val.f32;

        valName = VAR_MAP_CMD;

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
            return ERR_COREVALUE;
        }

        mapCmd = value.val.f32;

        valNames.append(VAR_STNPARAM_STNNO);
        value.type = CNVAR_FLOAT;
        value.val.f32 = stnNo;
        values.append(value);

        valNames.append(VAR_MOTION_SLOTNUM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = slotNo;
        values.append(value);

        valNames.append(VAL_MOTION_CURRENTARM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = mapArm;
        values.append(value);

        valNames.append(VAR_MOTION_CURRENTDUAL);
        value.type = CNVAR_FLOAT;
        value.val.f32 = mapDual;
        values.append(value);

        valNames.append(VAR_MOTION_CURRENTCMD);
        value.type = CNVAR_FLOAT;
        value.val.f32 = mapCmd;
        values.append(value);

        valNames.append(VAR_MAP_TEACH_OPTION);
        value.type = CNVAR_FLOAT;
        value.val.f32 = isTeach;
        values.append(value);

        valNames.append(VAR_MAP_SAFE_OPTION);
        value.type = CNVAR_FLOAT;
        value.val.f32 = isSafe;
        values.append(value);

        nrobo->setVariables(valNames, values);

    }
    else
    {
        return ERR_COMMMATCH;
    }

    return ERR_NONE;
}

#if 1
int comm_version_01::ckPresent(QStringList inputParams, QStringList &outputParams)
{
    int curStep = 0;
    int curArm = 0;
    int curCmdArm = 0;
    int curCmd = 0;
    int curStn = 0;
    int curDualArm = 0;

    QString armType = "";
    QString strForm = "";
    QStringList valNames;
    QList<cn_variant> values;

    outputParams.clear();

    armType = inputParams[0];

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)     ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

    if(armType == PARAM_MSG_LOWERARM) curCmdArm = LOWER_ARM;
    else if(armType == PARAM_MSG_UPPERARM) curCmdArm = UPPER_ARM;
    else if (armType == PARAM_MSG_DUALARM) curCmdArm = DUAL_ARM;
    else return ERR_COMMMATCH;

#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
    if(armType == PARAM_MSG_LEFT_LOWERARM){
        curCmdArm = LOWER_ARM;
    }
    else if(armType == PARAM_MSG_LEFT_UPPERARM){
        curCmdArm = LOWER_ARM;
    }
    else if(armType == PARAM_MSG_RIGHT_LOWERARM){
        curCmdArm = UPPER_ARM;
    }
    else if(armType == PARAM_MSG_LEFT_LOWERARM){
        curCmdArm = UPPER_ARM;
    }
    else{
        return ERR_COMMMATCH;
    }
#endif

    //2025_03_12_shha rq_present debug
    //valNames.append(VAR_MOTION_CURSTEP);
    valNames.append(VAR_STNPARAM_STNNO);
    valNames.append(VAR_MOTION_CURRENTCMD);
    valNames.append(VAL_MOTION_CURRENTARM);
    valNames.append(VAR_MOTION_CURRENTDUAL);

    valNames.append(VAR_ARM_POS_STATUS);
    valNames.append(VAR_Z_POS_STATUS);

    nrobo->getVariables(valNames,values);

    foreach(cn_variant val, values)
    {
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    //2025_03_12_shha rq_present debug
    //curStep = (int)values[0].val.f32;

    curStn = (int)values[0].val.f32;
    curCmd = (int)values[1].val.f32;
    curArm = (int)values[2].val.f32;
    curDualArm = (int)values[3].val.f32;

    int armStatus = (int)values[4].val.f32;
    int z_status = (int)values[5].val.f32;


    //qDebug("%s >>> case 11111 >>>> [ cur_step %d, stnno %d, cur_arm %d, cur_dual %d ]\n", Q_FUNC_INFO, curStep, curStn, curArm, curDualArm);
    //2025_03_12_shha rq_present debug
    if( /*(curStep != STEP_NONE) &&*/ (system->isHome()) && (curArm == curCmdArm) || (curDualArm == DUAL_ARM))
    {
        //station
        strForm.sprintf("%d", curStn);
        outputParams.append(strForm);

        //arm
        outputParams.append(armType);

        //arm status ex/re
        strForm.clear();
        if(armStatus == 1)  strForm="RE";
        else if(armStatus == 2)  strForm="EX";
        else strForm = "0";
        outputParams.append(strForm);

        //z status up/down
        strForm.clear();
        if(z_status == 1)  strForm="DOWN";
        else if(z_status == 2)  strForm="UP";
        else strForm = "0";
        outputParams.append(strForm);
    }
    else
    {
        //qDebug() << "case 2222" << endl ;
        outputParams.append("0");
        outputParams.append(armType);
        outputParams.append("0");
        outputParams.append("0");
    }
    return ERR_NONE;

}

#else
int comm_version_01::ckPresent(QStringList inputParams, QStringList &outputParams)
{

    int curStep = 0;
    int curArm = 0;
    int curCmdArm = 0;
    int curCmd = 0;
    int curStn = 0;
    int curDualArm = 0;
    QString armType = "";
    QString strForm = "";
    QStringList valNames;
    QList<cn_variant> values;

    outputParams.clear();

    armType = inputParams[0];

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)//(CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P_EX)//

    if(armType == PARAM_MSG_LOWERARM) curCmdArm = LOWER_ARM;
    else if(armType == PARAM_MSG_UPPERARM) curCmdArm = UPPER_ARM;
    else if (armType == PARAM_MSG_DUALARM) curCmdArm = DUAL_ARM;
    else return ERR_COMMMATCH;

#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
    if(armType == PARAM_MSG_LEFT_LOWERARM){
        curCmdArm = LOWER_ARM;
    }
    else if(armType == PARAM_MSG_LEFT_UPPERARM){
        curCmdArm = LOWER_ARM;
    }
    else if(armType == PARAM_MSG_RIGHT_LOWERARM){
        curCmdArm = UPPER_ARM;
    }
    else if(armType == PARAM_MSG_LEFT_LOWERARM){
        curCmdArm = UPPER_ARM;
    }
    else{
        return ERR_COMMMATCH;
    }
#endif

    valNames.append(VAR_MOTION_CURSTEP);
    valNames.append(VAR_STNPARAM_STNNO);
    valNames.append(VAR_MOTION_CURRENTCMD);
    valNames.append(VAL_MOTION_CURRENTARM);
    valNames.append(VAR_MOTION_CURRENTDUAL);

    nrobo->getVariables(valNames,values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    curStep = (int)values[0].val.f32;
    curStn = (int)values[1].val.f32;
    curCmd = (int)values[2].val.f32;
    curArm = (int)values[3].val.f32;
    curDualArm = (int)values[4].val.f32;

    //qDebug("%s >>> [ cur_step %d, stnno %d, cur_cmd %d, cur_arm %d, cur_dual %d ], [home %d, curcmdarm %d ]\n", Q_FUNC_INFO, curStep, curStn, curCmd, curArm, curDualArm, system->isHome(), curCmdArm);
    if( (curStep != STEP_NONE) && (system->isHome()) && (curArm == curCmdArm) || (curDualArm == DUAL_ARM))
    {
        //qDebug("%s >>> case 11111 >>>> [ cur_step %d, stnno %d, cur_arm %d, cur_dual %d ]\n", Q_FUNC_INFO, curStep, curStn, curArm, curDualArm);
        strForm.sprintf("%d", curStn);

        outputParams.append(strForm);
        outputParams.append(armType);

        if((curStep == STEP_SAFEPOSE) || (curStep == STEP_WAITPOSE) || (curStep == STEP_RETRACT))
        {
            outputParams.append(PARAM_MSG_GOTOSTEP_RETRACT);//RE
        }
        else if((curStep == STEP_EXTEND) || (curStep == STEP_UP) || (curStep == STEP_DOWN) || (curStep == STEP_TEACHPOSE))
        {
            outputParams.append(PARAM_MSG_GOTOSTEP_EXTEND);//EX
        }
        else{
            outputParams.append("0");
        }

        if (curCmd == PICK_MOTION)
        {   //PICK
            if((curStep == STEP_WAITPOSE) || (curStep == STEP_EXTEND) || (curStep == STEP_DOWN))
            {
                outputParams.append(PARAM_MSG_GOTOSTEP_DOWN);//DOWN
            }
            else if((curStep == STEP_UP) || (curStep == STEP_RETRACT))
            {
                outputParams.append(PARAM_MSG_GOTOSTEP_UP);//UP
            }
            else
            {
                outputParams.append("0");
            }

        }
        else if(curCmd == PLACE_MOTION){//PLACE
            if((curStep == STEP_WAITPOSE) || (curStep == STEP_EXTEND) || (curStep == STEP_UP)){
                outputParams.append(PARAM_MSG_GOTOSTEP_UP);
            }
            else if((curStep == STEP_DOWN) || (curStep == STEP_RETRACT)){
                outputParams.append(PARAM_MSG_GOTOSTEP_DOWN);
            }
            else{
                outputParams.append("0");
            }

        }
        else
        {
            outputParams.append("0");
        }
    }
    else
    {
        //qDebug() << "case 2222" << endl ;
        outputParams.append("0");
        outputParams.append(armType);
        outputParams.append("0");
        outputParams.append("0");
    }

    return ERR_NONE;
}
#endif


int comm_version_01::ckStation(QStringList inputParams, QStringList &outputParams){

    int error = ERR_NONE;
    int stnNo = 0;
    float CheckValue = 0.0f;
    float axisInfo[4];
    bool isNum = true;
    QString strForm = "";
    QString valName = "";
    cn_variant value;

    outputParams.clear();
    stnNo = inputParams[0].toInt(&isNum);

    if((!isNum) || (stnNo > DEF_MAX_NUM_STATION) || (stnNo < 1)){
        error = ERR_STATION;
        return error;
    }

    if(inputParams.size() < NUM_OF_PARAM1){
        return ERR_PARAMETER;
    }

    if(inputParams[1] == PARAM_RET_POS)
    {

        if(inputParams.size() != NUM_OF_PARAM3)
        {
            return ERR_PARAMETER;
        }
        if(inputParams[2] == PARAM_MSG_LOWERARM)
        {
            valName = (tr(VAR_STNPARAM_LOCA1).arg(stnNo));
        }
        else if(inputParams[2] == PARAM_MSG_UPPERARM)
        {
            valName = (tr(VAR_STNPARAM_LOCA2).arg(stnNo));
        }
        else{
            return ERR_COMMMATCH;
        }

        nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,valName,&value);

        axisInfo[0] = value.val.trans.p[0];
        axisInfo[1] = value.val.trans.p[1];
        axisInfo[2] = value.val.trans.p[2];
        axisInfo[3] = value.val.trans.eu[0];

        strForm.sprintf("%d X %.3f Y %.3f Z %.3f T %.3f",stnNo,axisInfo[0],axisInfo[1],axisInfo[2],axisInfo[3]);
    }
    else if(inputParams[1] == PARAM_RET_UP){

        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d UP %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_DOWN){

        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d DOWN %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_SLOT){

        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SLOT %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_PITCH){

        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d PITCH %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_SPEED){

        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SPEED %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_AWC){

        valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;

        if(CheckValue > 0){
            strForm.sprintf("%d AWC ON",stnNo);
        }
        else{
            strForm.sprintf("%d AWC OFF",stnNo);
        }
    }
    else if(inputParams[1] == PARAM_RET_EDGE){

        valName = (tr(VAR_STNPARAM_EDGE_IDT).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d GRIP_OFFSET %.3f",stnNo,CheckValue);
    }
    else{
        error = ERR_COMMMATCH;
        return error;
    }

    outputParams.append(strForm);

    return error;
}

int comm_version_01::changeStation(QStringList inputParams){

    int error = ERR_NONE;
    int stnNo = 0;
    bool isNum = true;
    float comval;
    float comParam[4];//Coordinate data

    QString valName;
    cn_variant value;

    if(inputParams.size() < NUM_OF_PARAM2){
        error = ERR_PARAMETER;
        return error;
    }

    stnNo = inputParams[0].toUInt(&isNum);

    if((!isNum) || (stnNo > DEF_MAX_NUM_STATION) || (stnNo < 1)){
        error = ERR_STATION;
        return error;
    }

    if(inputParams[1] == PARAM_RET_POS)
    {
        if(inputParams.size() != NUM_OF_PARAM7){//1(num_station) + 1(POS) + 1(L or U) + 4(Coordinate data X,Y,Z,T)
            return ERR_PARAMETER;
        }

        for(int i= 0; i<(sizeof(comParam)/ sizeof(float)); i++){
            comParam[i] = inputParams[i+3].toFloat(&isNum);

            if(!isNum){
                return ERR_COMMMATCH;
            }
        }//Coordinate data

        if(inputParams[2] == PARAM_MSG_LOWERARM){
            valName = (tr(VAR_STNPARAM_LOCA1).arg(stnNo));
        }
        else if(inputParams[2] == PARAM_MSG_UPPERARM){
            valName = (tr(VAR_STNPARAM_LOCA2).arg(stnNo));
        }
        else{
            return ERR_COMMMATCH;
        }

        value.val.trans.p[0] = comParam[0];//x
        value.val.trans.p[1] = comParam[1];//y
        value.val.trans.p[2] = comParam[2];//z
        value.val.trans.eu[0] = comParam[3];//t
        value.val.trans.eu[1] = 0;
        value.val.trans.eu[2] = 0;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_TRANS,valName,value,true);

        valName = VAR_STNPARAM_STATION_SAVE_FLAG;
        value.val.f32 = 1.0;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

        valName = VAR_STNPARAM_STATION_NUMBER_BG;
        value.val.f32 = stnNo;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_UP){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_DOWN){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_SLOT){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_PITCH){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_SPEED){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_AWC){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        if(inputParams[2] == PARAM_MSG_ON){
            comval = 1.0;
            valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            }
        else if(inputParams[2] == PARAM_MSG_OFF){
            comval = 0.0;
            valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            }
        else{
            return ERR_COMMMATCH;
        }
    }
    else if(inputParams[1] == PARAM_RET_LIMIT){

        if(inputParams.size() != 4){
            return ERR_PARAMETER;
        }

        if(inputParams[2] == PARAM_MSG_AWCLIMIT_MAXX)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(inputParams[2] == PARAM_MSG_AWCLIMIT_MAXY)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(inputParams[2] == PARAM_MSG_AWCLIMIT_MINX)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(inputParams[2] == PARAM_MSG_AWCLIMIT_MINY)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else{
            return ERR_COMMMATCH;
        }
    }


//    nrobo->saveVariable();
    if(gque_pop_cnt == (gque_push_cnt + 1) % (QUE_MAX_CNT)){

        return ERR_CORESYSTEM;
    }

    gque_push_cnt = ((gque_push_cnt+1) % (QUE_MAX_CNT));

    station->RefreshData();

    return error;
}


int comm_version_01::programRun(const QString &progName, bool ckHome)
{

    //qDebug() << Q_FUNC_INFO << "Program : " <<progName  ;    ////2025_03_31_shha no signal test
    if(system->getMacroSt() == MACRO_RUNNING)
    {
        return ERR_COMMONMOVE;
    }
    else if(system->isError()){
        return ERR_COMMONALARM;
    }
    else if(!system->isServo()){
        return ERR_COMMNONSERVO;
    }
    else if((!system->isHome()) && ckHome){
        return ERR_ORIPOS;
    }
    else if(system->getMode() != TEACH_REMOTE){
        return ERR_ROBOTMODE;
    }
    else if(progName == DEF_MACRO_AWCTEACH){
        isAWC = true;
        isMAPCAL = false;
    }
    else if( progName == DEF_MACRO_MAP_TEACH ) //2024_11_14_shha
    {
        isMAPCAL = true;
        isAWC = false;
    }

    //qDebug(">>> %s progname %s, ckhome %d", Q_FUNC_INFO, progName.toLocal8Bit().data(), ckHome);
    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)), this, SLOT(onDone(MACRO_STATUS)));

    if(nrobo->executeProgram(0, progName, 1) != 0)
    {
        disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)), this, SLOT(onDone(MACRO_STATUS)));
        return ERR_MACROFAIL;
    }

    return ERR_NONE;
}

void comm_version_01::awcCalDataSave(){

    QString valName;
    cn_variant value;
    int stnNo;
    dlg_awcteach_static awcTeachData;

    valName = VAR_STNPARAM_STNNO;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value);

    stnNo = value.val.f32;

    awcTeachData.dataSave(stnNo);

    //21.06.24 MUN
    //change to call the function
}

void comm_version_01::mapCalDataSave()
{
#if 0
    QString valName;
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;
    int stnNo;

    //bottom
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_BOTTOM_WAFER_CENTER).arg(stnNo));

    valNames.append(tr(VAR_STN_MAP_MID_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_MID_WAFER_CENTER).arg(stnNo));

    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_UP_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_DN_POS).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_THICK).arg(stnNo));
    valNames.append(tr(VAR_STN_MAP_TOP_WAFER_CENTER).arg(stnNo));

    nrobo->getVariables(valNames, values);

    value.type = CNVAR_FLOAT;
    value.val.f32 = ;



    nrobo->setVariables(valNames, values);
#endif

    nrobo->saveVariable();
}


int comm_version_01::encodeStatus(QStringList &outputParams)
{

    QString status;
    QString valName;
    cn_variant value;

    if(system->isError()){
        status.sprintf("%04x", commError->crError());
    }
    else{
        status.sprintf("%04x", 0);
    }

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)
    valName = "b_sen_l_ungrip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}

    valName = "b_sen_l_grip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}

    valName = "b_sen_u_ungrip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}

    valName = "b_sen_u_grip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}

#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
      (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) || \
      (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)

    valName = DEF_VAR_IS_LOWWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);


    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}

    status.append("0");

    valName = DEF_VAR_IS_UPWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);


    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}

    status.append("0");
#else

#endif
    // check is home position
    if(system->isHome()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // check is ready position
    if(system->isSafePose()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // servo status
    if(system->isServo()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // running status
    if(system->getMacroSt() == MACRO_RUNNING){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // interlock status
    if(system->getInterLockFlag() == 0){
        status.append("0");
    }
    else{
        status.append("1");
    }

    // event status
    if(isAutoResponse){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // mode status
    if(system->getMode() != TEACH_REMOTE){
        status.append("0");
    }
    else{
        status.append("1");
    }

    // ems status
    if(system->isEmergency()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // backup Battery status
    if(sdoMonitor->isBackupBatWarning()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    outputParams.clear();
    outputParams.append(status);

    return ERR_NONE;
}


int comm_version_01::getInterlock(QStringList &outputParams){

    QString status;
    QString valName;
    cn_variant value;
    int flag;

    valName = DEF_VAL_INTERLOCK;

    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)){
        flag = value.val.f32;
    }
    else{
        return ERR_VALUE;
    }

    interlockSize = interlock->getNumberOfInterlock();

    status = QString::number(flag,2).rightJustified(interlockSize,'0');

    outputParams.clear();
    outputParams.append(status);

    return ERR_NONE;
}

int comm_version_01::setInterlock(QStringList inputParams)
{

    QString valName;
    cn_variant value;
    int flag = 0;
    int bitIndex = 0;
    int interlockSize = 0;

    valName = DEF_VAL_INTERLOCK;
    interlockSize = interlock->getNumberOfInterlock();

    if(inputParams.size() != interlockSize){
        return ERR_PARAMETER;
    }

    for(int i=interlockSize; i>0; i--){

        if(inputParams[i-1] == "1"){
            flag |= (int)pow(2,bitIndex);
        }

        bitIndex++;
    }

    value.val.f32 = flag;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
    //nrobo->saveVariable();

    if(gque_pop_cnt == (gque_push_cnt + 1) % (QUE_MAX_CNT)){
        return ERR_CORESYSTEM;
    }

    gque_push_cnt = ((gque_push_cnt+1) % (QUE_MAX_CNT));

    return ERR_NONE;
}

void comm_version_01::onError(const bool &isError){

    if(isError){
        QStringList errMsg;

        errMsg.append(QString::number(commError->crError(), 16));

        response(CMD_RESPON_NAK, errMsg);
    }
}



int comm_version_01::cmdExecHELLO(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);
    return error;
}

int comm_version_01::cmdExecSON(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    if(system->isError()){
        error = ERR_COMMONALARM;
        return error;
    }
    else{
        nrobo->setServoOn(true);
    }

    response(CMD_RESPON_ACK, nullParams);
    return error;
}

int comm_version_01::cmdExecSOFF(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    nrobo->setServoOn(false);
    response(CMD_RESPON_ACK, nullParams);
    return error;
}

int comm_version_01::cmdExecHOME(){

    int error = ERR_NONE;
    QStringList nullParams;
    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    error = programRun(DEF_MACRO_HOME, false);

    return error;
}

int comm_version_01::cmdExecREADY()
{

    int error = ERR_NONE;
    QStringList nullParams;
    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

    error = programRun(DEF_MACRO_SAFEPOSE, false);


    return error;
}

int comm_version_01::cmdExecINIT(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    g_iInitFlag = 1;

    return error;
}

int comm_version_01::cmdExecPICK(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

//2024_08_09_shha
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    if((error = ckParams_ATRA_SV(inputParams)) == ERR_NONE)
#else
    if((error = ckParams(inputParams)) == ERR_NONE)
#endif
    {
        error = programRun(DEF_MACRO_PICK);
    }

    return error;
}

int comm_version_01::cmdExecPLACE(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

//2024_08_09_shha
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    if((error = ckParams_ATRA_SV(inputParams)) == ERR_NONE)
#else
    if((error = ckParams(inputParams)) == ERR_NONE)
#endif
    {
        error = programRun(DEF_MACRO_PLACE);
    }

    return error;
}

int comm_version_01::cmdExecGOTO(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;
    QString valName = "";
    cn_variant value;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

    if((error = ckParams(inputParams)) == ERR_NONE)
    {
        valName = VAR_MOTION_GOTOFLAG;
        value.val.f32 = 1.0f;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

        switch (g_iGotoStep)
        {
            case 1:
                error = programRun(DEF_MACRO_WAITPOS);
                break;

            case 2 :
                error = programRun(DEF_MACRO_EXTEND);
                break;

            case 3 :
                valName = (tr(VAR_MOTION_CURRENTCMD));
                nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
//2024_08_20_shha
#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) ||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
                error = programRun(DEF_MACRO_TEACH);
#else
                if(value.val.f32 < 1){
                    error = programRun(DEF_MACRO_UP);
                }
                else{
                    error = programRun(DEF_MACRO_DOWN);
                }
#endif
                break;

            case 4 :
                valName = (tr(VAR_MOTION_CURRENTCMD));
                nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

                if(value.val.f32 < 1){
                    error = programRun(DEF_MACRO_UP);
                }
                else{
                    error = programRun(DEF_MACRO_DOWN);
                }
                break;

            case 5 :
                error = programRun(DEF_MACRO_RETRACT);
                break;

            default:
                error = ERR_POSMATCH;
                break;
        }
    }

    return error;
}

int comm_version_01::cmdExecPAUSE(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    if(nrobo->holdProgram(0) != ERR_NONE){
        error = ERR_MACROFAIL;
        return error;
    }

    response(CMD_RESPON_ACK, nullParams);
    return error;
}

int comm_version_01::cmdExecRESUME(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    if(nrobo->continueProgram(0) != ERR_NONE){
        error = ERR_MACROFAIL;
        return error;
    }

    response(CMD_RESPON_ACK, nullParams);
    return error;
}

int comm_version_01::cmdExecSTOP(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    if(coreProgStop(0) != ERR_NONE){
        error = ERR_MACROFAIL;
        return error;
    }

    response(CMD_RESPON_ACK, nullParams);
    return error;
}

int comm_version_01::cmdExecAWC(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

    if((error = ckAWCParams(inputParams)) == ERR_NONE){
        error = programRun(DEF_MACRO_AWCTEACH);
    }

    return error;
}

int comm_version_01::cmdExecDPICK(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

    qDebug("%s >>>>> inputparam size %d", Q_FUNC_INFO, inputParams.size());
    for(int i=0; i<inputParams.size(); i++) qDebug("[%d]%s", i, inputParams[i].toLocal8Bit().data());

    if(inputParams.size() == 4 ){// DPICK 3 ARM U X 110 Y -500
        if((error = ckDeltaPickParams(inputParams)) == ERR_NONE){
            error = programRun(DEF_MACRO_DPICK);
        }
    }
    else if(inputParams.size() == 5 ){// DPICK 3 SLOT 5 ARM U X 110 Y -500
        if((error = ckDeltaPickParams(inputParams)) == ERR_NONE){
            error = programRun(DEF_MACRO_DPICK);
        }
    }
    else
    {
        error = ERR_PARAMETER;
    }

    return error;
}

int comm_version_01::cmdExecACT(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    QString valName = "";
    cn_variant value;

    valName = VAR_GRIP_CUR_CK_DUAL;
    value.val.f32 = 0.0f;
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    if(inputParams[1] == PARAM_MSG_LOWERARM){
        valName = VAR_GRIP_CUR_CK_ARM;
        value.val.f32 = 0.0f;
    }
    else if(inputParams[1] == PARAM_MSG_UPPERARM){
        valName = VAR_GRIP_CUR_CK_ARM;
        value.val.f32 = 1.0f;
    }
    else if(inputParams[1] == PARAM_MSG_DUALARM){
        valName = VAR_GRIP_CUR_CK_DUAL;
        value.val.f32 = 1.0f;
    }
    else{
        error = ERR_PARAMETER;
        return error;
    }

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    valName = VAR_GRIP_CK_MODE;
    value.val.f32 = 0.0f;//no_check

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    if(inputParams[0] == PARAM_MSG_ON){
        error = programRun(DEF_MACRO_GRIP);
    }
    else if(inputParams[0] == PARAM_MSG_OFF){
        error = programRun(DEF_MACRO_UNGRIP);
    }
    else{
        error = ERR_PARAMETER;
        return error;
    }

    return error;
}

int comm_version_01::cmdExecMAP(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) ||(CURRENT_ROBOT == ROBOT_NO_ATRA_SC)||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    if((error = ckMapParams_ATRA(inputParams)) == ERR_NONE)
#else
    if((error = ckMAPParams(inputParams, nullParams)) == ERR_NONE)
#endif
    {
        if(inputParams[1]==PARAM_MSG_TEACH)
            error = programRun(DEF_MACRO_MAP_TEACH);
        else
            error = programRun(DEF_MACRO_MAP);
    }

    return error;
}

int comm_version_01::cmdExecEVENT(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    if(inputParams[0] == PARAM_MSG_ON){
        connect(system, SIGNAL(errorStChanged(bool)), this, SLOT(onError(bool)));
        isAutoResponse = true;
    }
    else if(inputParams[0] == PARAM_MSG_OFF){
        isAutoResponse = false;
        disconnect(system, SIGNAL(errorStChanged(bool)), this, SLOT(onError(bool)));
    }
    else{
        error = ERR_PARAMETER;
        return error;
    }

    response(CMD_RESPON_ACK, nullParams);

    return error;
}

int comm_version_01::cmdExecRESET(){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    system->errorReset();

    response(CMD_RESPON_ACK, nullParams);

    return error;
}

int comm_version_01::cmdExecWCHECK(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    //system->errorReset();

    //2025_03_24_shha w_check
    error = programRun(DEF_MACRO_WAFERCHECK);

    response(CMD_RESPON_ACK, nullParams);

    return error;
}

int comm_version_01::cmdExecRQMAP(QStringList inputParams){

    int error = ERR_NONE;
    QStringList outputParams;
    outputParams.clear();

#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P)||(CURRENT_ROBOT == ROBOT_NO_ATRA_SC)||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    if((error = ckRqMapParams_ATRA(inputParams, outputParams)) == ERR_NONE)
#else
    if((error = ckMAPParams(inputParams, outputParams)) == ERR_NONE)
#endif
    {
        response(CMD_RESPON_RQ_DMAP, outputParams);
    }

    return error;
}

int comm_version_01::cmdExecRQDMAP(QStringList inputParams){

    int error = ERR_NONE;
    QStringList outputParams;

    outputParams.clear();

#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    if((error = ckRqDMapParams_ATRA(inputParams, outputParams)) == ERR_NONE)
#else
    if((error = ckMAPParams(inputParams, outputParams)) == ERR_NONE)
#endif
    {
        response(CMD_RESPON_RQ_DMAP, outputParams);
    }

    return error;
}

int comm_version_01::cmdExecSETMAP(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    if((error = ckSETMAPParams_ATRA(inputParams, nullParams)) == ERR_NONE)
#else
    if((error = ckMAPParams(inputParams, nullParams)) == ERR_NONE)
#endif
    {
        response(CMD_RESPON_ACK, nullParams);
    }

    return error;
}

int comm_version_01::cmdExecRQPOS(){

    int error = ERR_NONE;
    QStringList data;
    QString strForm;
    float* fTrans;

    data.clear();

    fTrans = nrobo->getCurTrans();

    strForm.sprintf("X %.3f", fTrans[0]);
    data.append(strForm);
    strForm.sprintf("Y %.3f", fTrans[1]);
    data.append(strForm);
    strForm.sprintf("Z %.3f", fTrans[2]);
    data.append(strForm);
    strForm.sprintf("T %.3f", fTrans[3]);
    data.append(strForm);

    response(CMD_RESPON_RQ_POS, data);

    return error;
}

int comm_version_01::cmdExecRQSTATUS(){

    int error = ERR_NONE;
    QStringList outputParams;

    outputParams.clear();

#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) || (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    //2024_08_09_shha
    if( ( error = encodeStatus_ATRA(outputParams) ) == ERR_NONE)
#else
    if((error = encodeStatus(outputParams)) == ERR_NONE)
#endif
    {
        response(CMD_RESPON_RQ_STATUS, outputParams);
    }

    return error;
}

int comm_version_01::cmdExecRQPRESENT(QStringList inputParams){

    int error = ERR_NONE;
    QStringList outputParams;

    outputParams.clear();

    if((error = ckPresent(inputParams, outputParams)) == ERR_NONE ){
        response(CMD_RESPON_RQ_PRESENT, outputParams);
    }

    return error;
}

int comm_version_01::cmdExecRQSPEED(){

    int error = ERR_NONE;
    QStringList data;
    QString speedName;
    float speed = 0.0f;

    data.clear();

    speed = nrobo->getOverrideSpeed();


    //if(speed == (float)DEF_ROBOT_SPEED_LOW)
    if(speed ==((float)robot_info.MainSpeedTable.value(LOW_SPEED)) ) //2025_01_23_shha SpeedTable
    {
        speedName = PARAM_MSG_SPEED_LOW;
    }
    //else if(speed == (float)DEF_ROBOT_SPEED_MID)
    else if(speed ==((float)robot_info.MainSpeedTable.value(MID_SPEED)) ) //2025_01_23_shha SpeedTable
    {
        speedName = PARAM_MSG_SPEED_MID;
    }
    //else if(speed == (float)DEF_ROBOT_SPEED_HIGH)
    else if(speed ==((float)robot_info.MainSpeedTable.value(HIGH_SPEED)) ) //2025_01_23_shha SpeedTable
    {
        speedName = PARAM_MSG_SPEED_HIGH;
    }
    else{
        speedName = QString::number(speed);
    }

    data.append(speedName);

    response(CMD_RESPON_RQ_SPEED, data);

    return error;
}

int comm_version_01::cmdExecRQSTATION(QStringList inputParams){

    int error = ERR_NONE;
    QStringList outputParams;

    outputParams.clear();
    if((error = ckStation(inputParams, outputParams)) == ERR_NONE)
    {
        response(CMD_RESPON_RQ_STATION, outputParams);
    }

    return error;
}

int comm_version_01::cmdExecRQAWC()
{
    int error = ERR_NONE;
    int xpos;
    int ypos;
    QString strForm;
    QStringList data;
    QString valName;
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    data.clear();

    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, VAR_STNPARAM_STNNO, &value);

    valName = tr(VAR_WAFER_DETECT_MODE).arg(value.val.f32);
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, &value );
    if(value.val.f32==0)
    {
        xpos = 0;
        ypos = 0;
    }
    else
    {
        valNames.append(DEF_VAR_AWCXPOS);
        valNames.append(DEF_VAR_AWCYPOS);

        nrobo->getVariables(valNames, values);

        xpos = values[0].val.f32;
        ypos = values[1].val.f32;
    }

    strForm.sprintf("X %.3f", xpos);
    data.append(strForm);
    strForm.sprintf("Y %.3f", ypos);
    data.append(strForm);

    response(CMD_RESPON_RQ_AWC, data);

    return error;
}

int comm_version_01::cmdExecRQLOAD()
{
    int error = ERR_NONE;
    QString strForm;
    QStringList data;

    short load[DEF_MAX_NUM_AXIS];
    data.clear();

    sdoMonitor->getOverload(load);
    for(int i=0; i<5; i++)
    {
        //strForm.sprintf("J%d %.1f", (int)i, (float)(sdoMonitor->sdoThread->g_saLoad[i])*0.1);
        strForm.sprintf("J%d %.1f", (int)i, load[i]*0.1);
        qDebug("%s >>>>>>>>>>> %s", Q_FUNC_INFO, strForm.toLocal8Bit().data());
        data.append(strForm);
    }

    response(CMD_RESPON_RQ_LOAD, data);

    return error;
}

int comm_version_01::cmdExecRQINTERLOCK(){

    int error = ERR_NONE;
    QStringList outputParams;

    outputParams.clear();

    if((error = getInterlock(outputParams)) == ERR_NONE){
        response(CMD_RESPON_RQ_INTERLOCK, outputParams);
    }

    return error;
}

int comm_version_01::cmdExecSETSTATION(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();
    if((error = changeStation(inputParams)) == ERR_NONE)
    {
        response(CMD_RESPON_ACK, nullParams);
    }

    return error;
}

int comm_version_01::cmdExecSETSPEED(QStringList inputParams){

    int error = ERR_NONE;
    float speed = 0.0f;
    QStringList nullParams;
    QString speedName;

    nullParams.clear();

    speedName = inputParams[0];

    if(speedName == PARAM_MSG_SPEED_LOW)
    {
        //2025_01_23_shha SpeedTable
        speed = (float)robot_info.MainSpeedTable.value(LOW_SPEED);//DEF_ROBOT_SPEED_LOW;
    }
    else if(speedName == PARAM_MSG_SPEED_MID)
    {
        //2025_01_23_shha SpeedTable
        speed = (float)robot_info.MainSpeedTable.value(MID_SPEED);//DEF_ROBOT_SPEED_MID;
    }
    else if(speedName == PARAM_MSG_SPEED_HIGH)
    {
        //2025_01_23_shha SpeedTable
        speed = (float)robot_info.MainSpeedTable.value(HIGH_SPEED);//DEF_ROBOT_SPEED_HIGH;
    }
    else{
        error = ERR_PARAMETER;
        return error;
    }

    if(coreSetSpeed(speed) != ERR_NONE){
        error = ERR_MACROFAIL;
        return error;
    }

    response(CMD_RESPON_ACK, nullParams);

    return error;
}

int comm_version_01::cmdExecSETINTERLOCK(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    if((error = setInterlock(inputParams)) == ERR_NONE)
    {
        response(CMD_RESPON_ACK, nullParams);
    }

    return error;
}
/****************************************************************************
 * //2024_06_13_shha ATRA-SV start
 * *************************************************************************/

//2024_06_13_shha
int comm_version_01::ckMapParams_ATRA(QStringList inputParams)
{

    QString valName = "";
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    QString strForm = "";
    QString strParam = "";

    int safe = 0;
    int mapCmd = 0;

    bool isNum = true;
    unsigned int stnNo = 1;
    unsigned int slotNo = 1;

    //qDebug("%s >>> QstringList Size %d, %s, %s\n", Q_FUNC_INFO, inputParams.size(), inputParams[0].toLocal8Bit().data(), inputParams[1].toLocal8Bit().data());

    if(inputParams.size() != 3)
        return ERR_COMMMATCH;

    stnNo = inputParams[0].toUInt(&isNum) ;
    if(!isNum)  return ERR_COMMMATCH;

    inputParams[2].toUInt(&isNum);
    if(isNum)  return ERR_COMMMATCH;

    //2024_11_18_shha
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value) != 0)
        return ERR_STATION;
    if(value.val.f32 != 1.0f) return ERR_STATION;

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNo), &value) != 0)
        return ERR_MAP_NOT_SET;

    if(value.val.f32 != 1.0f) return ERR_MAP_NOT_SET;
    //end 2024_11_18_shha

    strParam = inputParams[2];  //

    if (strParam == "ON")    safe=1;
    else if (strParam == "OFF") safe=0;
    else return ERR_COMMMATCH;

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnNo;
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 1;//slotNo;
    values.append(value);

    valNames.append(VAR_MOTION_CURRENTCMD);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 100;
    values.append(value);
    nrobo->setVariables(valNames, values);

    return ERR_NONE;
}
//

int comm_version_01 :: cmdExecRQRMD(QStringList inputParams)
{
    int error = ERR_NONE;
    QStringList outputParams;

    outputParams.clear();

    if((error = ckRQRMDParams(inputParams, outputParams)) == ERR_NONE)
    {
        response(CMD_RESPON_RQ_RMD, outputParams);
    }

    return error;
}

//2024_06_13_shha
int comm_version_01::ckRQRMDParams(QStringList inputParams, QStringList &outputParams)
{

    QString valName = "";
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    QString strForm = "";
    QString strParam = "";

    int mapArm = 0;
    int mapDual = 0;
    int mapCmd = 0;
    int ret=0, addr=0;

    bool isNum = true;
    unsigned int stnNo = 1;
    unsigned int slotNo = 1;
    unsigned int maxSlot;

    unsigned int status=0;
    float thick=0,center=0, wtow=0;

    //qDebug("%s >>> QstringList Size %d, %s, %s\n", Q_FUNC_INFO, inputParams.size(), inputParams[0].toLocal8Bit().data(), inputParams[1].toLocal8Bit().data());
    if(inputParams.size() != 2)
    {
        return ERR_COMMMATCH;
    }

    //station
    stnNo = inputParams[0].toUInt(&isNum) ;
    if(!isNum)
    {
        return ERR_COMMMATCH;
    }
    if(stnNo < 1 || stnNo > 20)
    {
        return ERR_COMMMATCH;
    }

    //slot
    slotNo = inputParams[1].toUInt(&isNum);
    if(!isNum)
    {
        return ERR_COMMMATCH;
    }
    if( nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_STNPARAM_NUMSLOT).arg(stnNo), &value) != 0)
        return ERR_VALUE;

    maxSlot = (unsigned int)value.val.f32;
    if(slotNo < 1 || slotNo > maxSlot)
    {
        return ERR_COMMMATCH;
    }

    addr = ((stnNo-1)*100)+slotNo;

    //station
    strForm.sprintf("%d", stnNo);
    outputParams.append(strForm);

    //max slot
    strForm.sprintf("%d", maxSlot);
    outputParams.append(strForm);


    //slot
    strForm.sprintf("%d", slotNo);
    outputParams.append(strForm);

    //status
    if( nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_STATUS).arg(addr), &value) != 0)
        return ERR_VALUE;
    if(isnan(value.val.f32))    outputParams.append("-");
    else
    {
        status=(unsigned int)value.val.f32;
        switch(status)
        {
            case 1:  strForm = "1"; break;
            case 2:  strForm = "2"; break;
            case 4:  strForm = "4"; break;
            case 0:  strForm = "0"; break;
            default:
                strForm = "0"; break;// "--"
        }
        outputParams.append(strForm);
    }

    //thick
    if( nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_THICKNESS).arg(addr), &value) != 0)
        return ERR_VALUE;

    if(isnan(value.val.f32))    outputParams.append("-");
    else
        strForm.sprintf("%.2f", value.val.f32);

    outputParams.append(strForm);

    //center
    if( nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_CENTER).arg(addr), &value) != 0)
        return ERR_VALUE;

    if(isnan(value.val.f32))    outputParams.append("-");
    else
        strForm.sprintf("%.2f", value.val.f32);

    outputParams.append(strForm);

    //wtow
    if( nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_WTOW).arg(addr), &value) != 0)
        return ERR_VALUE;

    if(isnan(value.val.f32))    outputParams.append("-");
    else
        strForm.sprintf("%.2f", value.val.f32);

    outputParams.append(strForm);

    return ERR_NONE;
}

//
int comm_version_01 :: cmdExecRQRMP(QStringList inputParams)
{
    int error = ERR_NONE;
    QStringList outputParams;

    outputParams.clear();

    if((error = ckRQRMPParams(inputParams, outputParams)) == ERR_NONE)
    {
        response(CMD_RESPON_RQ_RMP, outputParams);
    }

    return error;
}

//2024_06_13_shha
int comm_version_01::ckRQRMPParams(QStringList inputParams, QStringList &outputParams)
{
    QString valName = "";
    QString strForm = "";
    QString str = "";
    cn_variant value;

    int ret=0, addr=0;
    bool isNum = true;
    unsigned int stnNo = 1;
    unsigned int maxSlot;
    unsigned int status=0;

    if(inputParams.size() != 1) return ERR_COMMMATCH;

    //station
    stnNo = inputParams[0].toUInt(&isNum) ;
    if(!isNum) return ERR_COMMMATCH;

    if(stnNo < 1 || stnNo > 20) return ERR_COMMMATCH;

    if( nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_STNPARAM_NUMSLOT).arg(stnNo), &value) != 0)
        return ERR_VALUE;

    maxSlot = (unsigned int)value.val.f32;

    //cmd station max_slot
    str.sprintf("%d %d", stnNo, maxSlot);
    outputParams.append(str);

    //status
    for(int i=0; i < maxSlot; i++)
    {
        addr = ((stnNo-1)*100)+i+1;
        if( nrobo->getVariableData(CNVAR_FLOAT, tr(VAR_MAP_WAFER_STATUS).arg(addr), &value) != 0)
        {
            outputParams.append("-");
            continue;
        }

        if(isnan(value.val.f32))    outputParams.append("-");
        else
        {
            status=(unsigned int)value.val.f32;            
            strForm += QString::number(status);
        }
    }

    outputParams.append(strForm);

    return ERR_NONE;
}

/****************************************************************************
 * //end 2024_06_13_shha ATRA-SV 
*****************************************************************************/

/****************************************************************************
 * //2024_08_09_shha Start
 * //2024_08_20_shha
*****************************************************************************/
int comm_version_01 :: DecodeCommPickPlace_ATRA_SV(QStringList commSplit, QString &cmdId, QStringList &params)
{
    //qDebug("%s >>> size %d\n", Q_FUNC_INFO, commSplit.size());
    if(((commSplit.size() - 1) != NUM_OF_PARAM7) )
    {
        //qDebug("%s Err case 1 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
        return ERR_PARAMETER;
    }
    else
    {
        if((commSplit[2] == PARAM_MSG_SLOT) && (commSplit[4] == PARAM_MSG_ARM) && commSplit[6] == PARAM_MSG_WAFER_HANDLING_COUNT)
        {
            cmdId = commSplit[0];
            params.append(commSplit[1]);
            params.append(commSplit[3]);
            params.append(commSplit[5]);
            params.append(commSplit[7]);
        }
        else
        {
            //qDebug("%s Err case 2 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
            return ERR_COMMMATCH;
        }

    }

    //qDebug("%s >>> CMD %s, param : %s, %s, %s, %s", Q_FUNC_INFO, cmdId.toLocal8Bit().data(), params[0].toLocal8Bit().data(), params[1].toLocal8Bit().data(), params[2].toLocal8Bit().data(), params[3].toLocal8Bit().data());
    return ERR_NONE;
}



int comm_version_01::ckParams_ATRA_SV(QStringList inputParams)
{
    int ret = 0;
    bool isNum = true;
    unsigned int stnNo = 0;
    unsigned int slotNo = 0;
    unsigned int numSlot = 0;

    QString valName = "";
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    if(inputParams.size() < 4){
        return ERR_PARAMETER;
    }

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_COMMONMOVE;
    }

    //station
    stnNo = inputParams[0].toUInt(&isNum);

    if(!isNum){
        return ERR_STATION;
    }

    //2024_11_18_shha
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value) != 0)
        return ERR_STATION;

    if(value.val.f32 != 1.0f) return ERR_STATION;
    //end 2024_11_18_shha

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
        return ERR_STATION;
    }

    numSlot = value.val.f32;

    if(numSlot < 1){
        return ERR_STATION;
    }

    //slot
    slotNo = inputParams[1].toUInt(&isNum);

    if(!isNum){
        return ERR_SLOTNO;
    }

    if(numSlot < slotNo){
        return ERR_SLOTNO;
    }

    //arm
    if(inputParams[2] != PARAM_MSG_DUALARM && inputParams[2] != PARAM_MSG_LOWERARM && inputParams[2] != PARAM_MSG_UPPERARM)
            return ERR_HANDTYPE;

    //wafer handling count
    if(inputParams[3].toInt() < 1)
        return ERR_PARAMETER;

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnNo;
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = slotNo;
    values.append(value);

    if(inputParams[2] == PARAM_MSG_DUALARM)
    {
        valNames.append(VAR_MOTION_CURRENTDUAL);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 1.0f;
        values.append(value);

        valNames.append(VAL_MOTION_CURRENTARM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);
    }
    else if(inputParams[2]==PARAM_MSG_LOWERARM)
    {
        valNames.append(VAR_MOTION_CURRENTDUAL);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);

        valNames.append(VAL_MOTION_CURRENTARM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);
    }
    else //(inputParams[2]==PARAM_MSG_UPPERARM)
    {
        valNames.append(VAR_MOTION_CURRENTDUAL);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);

        valNames.append(VAL_MOTION_CURRENTARM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 1.0f;
        values.append(value);
    }

    //wafer handling count
    valNames.append(VAR_SET_WAFER_HANDLING_NUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = inputParams[3].toInt();
    values.append(value);

    ret = nrobo->setVariables(valNames, values);
    if(ret!=0)
    {
        //QString err_msg;
        //err_msg.sprintf("%s >>> setVariables return %d\n", Q_FUNC_INFO, ret);
        //qDebug() << err_msg;
        //writeLog(err_msg, LOG_SYS);
        return ERR_VALUE;
    }

    foreach(cn_variant val, values)
    {
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    return ERR_NONE;
}


int comm_version_01::encodeStatus_ATRA(QStringList &outputParams)
{

    QString status;
    QString valName;
    cn_variant value;

    if(system->isError()){
        status.sprintf("%04x", commError->crError());
    }
    else{
        status.sprintf("%04x", 0);
    }
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)//(CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P_EX)//

    //lower hand
    valName = DEF_VAR_IS_LOWWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    status.append("0");     //4
    status.append("0");     //3
    status.append("0");     //2

    if(value.val.f32 != 0)  //1
        status.append("1");
    else
        status.append("0");

    //upper hand
    valName = DEF_VAR_IS_UPWAFER;//_4;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
    if( ((int)value.val.f32 >> 3) != 0 ){status.append("1");}
    else{status.append("0");}

    valName = DEF_VAR_IS_UPWAFER;//_3;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
    if( ((int)value.val.f32 >> 2) & 0x01 ){status.append("1");}
    else{status.append("0");}

    valName = DEF_VAR_IS_UPWAFER;//_2;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
    if( ((int)value.val.f32 >> 1) & 0x01 ){status.append("1");}
    else{status.append("0");}

    valName = DEF_VAR_IS_UPWAFER;//1
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
    if( (int)value.val.f32 & 0x01 ) {status.append("1");}
    else{status.append("0");}

#else //grip or passive

  #if TOOL_TYPE == GRIP
    //lower grip
    //valName = "b_sen_l_grip";
    //nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    //if(value.val.f32 != 0){status.append("1");}
    //else{status.append("0");}
    status.append("0");

    //lower wafer
    valName = DEF_VAR_IS_LOWWAFER; //"g_wfr_exist_l";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
    qDebug(">>>>> %s lower %d, %f", Q_FUNC_INFO, value.val.f32, value.val.f32);
    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}

    //upper grip
    //valName = "b_sen_u_grip";
    //nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    //if(value.val.f32 != 0){status.append("1");}
    //else{status.append("0");}
    status.append("0");

    //upper wafer
    valName = DEF_VAR_IS_UPWAFER;//"g_wfr_exist_u";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}
  #else //passive
    //lower wafer
    valName = DEF_VAR_IS_LOWWAFER; //"g_wfr_exist_l";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}
    status.append("0");

    //upper wafer
    valName = DEF_VAR_IS_UPWAFER;//"g_wfr_exist_u";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){status.append("1");}
    else{status.append("0");}
    status.append("0");

  #endif

#endif
    // check is home position
    if(system->isHome()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // check is ready position
    if(system->isSafePose())    status.append("1");
    else status.append("0");


    // servo status
    if(system->isServo()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // running status
    if(system->getMacroSt() == MACRO_RUNNING){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // interlock status
    if(system->getInterLockFlag() == 0){
        status.append("0");
    }
    else{
        status.append("1");
    }

    // event status
    if(isAutoResponse){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // mode status
    if( (system->getMode() != TEACH_REMOTE) && (system->getMode() != TEACH_AUTO))
        status.append("0");
    else
        status.append("1");

    // ems status
    if(system->isEmergency()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // backup Battery status
    if(sdoMonitor->isBackupBatWarning()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    outputParams.clear();
    outputParams.append(status);

    return ERR_NONE;
}

/****************************************************************************
 * End //2024_08_09_shha
*****************************************************************************/

/****************************************************************************
 * //2024_08_20_shha
*****************************************************************************/
int comm_version_01 :: DecodeCommMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params)
{

    //qDebug("%s >>> size %d, %s\n", Q_FUNC_INFO, commSplit.size());
    if(((commSplit.size() - 1) != NUM_OF_PARAM3) )
    {
        //qDebug("%s Err case 1 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
        return ERR_PARAMETER;
    }
    else
    {        
        if( (commSplit[2] != PARAM_MSG_SAFE ) && (commSplit[2] != PARAM_MSG_TEACH) )
        {
            //qDebug("%s Err case 2 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
            return ERR_COMMMATCH;
        }

        cmdId = commSplit[0];
        params.append(commSplit[1]);
        params.append(commSplit[2]);
        params.append(commSplit[3]);

    }

    //qDebug("%s >>> %s, %s, %s, %s", Q_FUNC_INFO, commSplit[0].toLocal8Bit().data(), commSplit[1].toLocal8Bit().data(), commSplit[2].toLocal8Bit().data(), commSplit[3].toLocal8Bit().data());
    //qDebug("%s >>> CMD %s, param : %s, %s", Q_FUNC_INFO, cmdId.toLocal8Bit().data(), params[0].toLocal8Bit().data(), params[1].toLocal8Bit().data());
    return ERR_NONE;
}

int comm_version_01 :: DecodeCommRQMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params)
{
    //qDebug("%s >>> size %d", Q_FUNC_INFO, commSplit.size());
    //for(int i=0; i < commSplit.size(); i++) qDebug("[%d]%s", i, commSplit[i].toLocal8Bit().data());

    if(((commSplit.size() - 1) != NUM_OF_PARAM2) )
    {
        //qDebug("%s Err case 1 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
        return ERR_PARAMETER;
    }
    else
    {                                               //2025_02_28_shha comm_debug
        if( (commSplit[2] == PARAM_MSG_DIST ) ||(commSplit[2] == PARAM_MSG_MINT)|| (commSplit[2] == PARAM_MSG_MAXT) || (commSplit[2] == PARAM_MSG_DNMGN) || (commSplit[2] == PARAM_MSG_UPMGN) ||//(commSplit[2] == PARAM_MSG_UPMGN) || (commSplit[2] == PARAM_MSG_DNMGN) ||
            (commSplit[2] == PARAM_MSG_MAP_USED ) ||(commSplit[2] == PARAM_MSG_MAP_ALARM)|| (commSplit[2] == PARAM_MSG_MAP_AREA_DN) || (commSplit[2] == PARAM_MSG_MAP_AREA_UP) || (commSplit[2] == PARAM_MSG_MAP_SAFE1) ||
            (commSplit[2] == PARAM_MSG_MAP_SAFE2 ) ||(commSplit[2] == PARAM_MSG_MAP_SAFE_COUNT)|| (commSplit[2] == PARAM_MSG_MAP_SPEED) || (commSplit[2] == PARAM_MSG_MAP_WTOW_MIN) || (commSplit[2] == PARAM_MSG_MAP_WTOW_MAX) || PARAM_MSG_MAP_SENSOR_DIST)
        {
            cmdId = commSplit[0]; //"RQ MAP"
            params.append(commSplit[1]); //station no.
            params.append(commSplit[2]); //MSG.
        }
        else
        {
            //qDebug("%s Err case 2 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
            return ERR_COMMMATCH;
        }

    }

    //qDebug("%s >>> size %d", Q_FUNC_INFO, params.size());
    //for(int i=0; i < params.size(); i++) qDebug("[%d]%s", i, params[i].toLocal8Bit().data());

    return ERR_NONE;
}

int comm_version_01::ckRqMapParams_ATRA(QStringList inputParams, QStringList &outputParams)
{

    QString valName = "";
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    QString strForm = "";
    QString strParam = "";

    float numFloatParam = 0.0f;
    bool isNum = true;
    unsigned int stnNo = 1;
    float ThickOffset=0.0;

    //qDebug("%s >>> size %d", Q_FUNC_INFO, inputParams.size());
    //for(int i=0; i < inputParams.size(); i++) qDebug("[%d]%s", i, inputParams[i].toLocal8Bit().data());

    if(inputParams.size() == 2)//command : RQ MAP or RQ DMAP
    {
        stnNo = inputParams[0].toUInt(&isNum) ;
        if(!isNum)  return ERR_COMMMATCH;

        strForm.clear();
        if(inputParams[1] == PARAM_MSG_DIST)    //1
        {
            valName = tr(VAR_STNPARAM_MAP_DIST_DETECT).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MINT)//2
        {
            //valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN).arg(stnNo);
            valName = tr(VAR_STNPARAM_MAP_WAFER_THICKNESS_MIN).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAXT)//3
        {
            //valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP).arg(stnNo);
            valName = tr(VAR_STNPARAM_MAP_WAFER_THICKNESS_MAX).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_UPMGN)//4 //(inputParams[1] == PARAM_MSG_UPMGN)
        {
            valName = tr(VAR_STNPARAM_MAP_OFFSET_Z_UP).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_DNMGN)//5 //(inputParams[1] == PARAM_MSG_DNMGN)
        {

            valName = tr(VAR_STNPARAM_MAP_OFFSET_Z_DOWN).arg(stnNo);
        }//2025_03_18_shha protocol add
        else if(inputParams[1] == PARAM_MSG_MAP_USED)//6
        {
            valName = tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_ALARM)//7
        {
            valName = tr(VAR_STNPARAM_STATION_MAP_ALARM_USE).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_SPEED)//8
        {
            valName = tr(VAR_STNPARAM_MAP_SPEED).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_AREA_DN)//9
        {
            valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_AREA_UP)//10
        {
            strForm.append(PARAM_MSG_MAP_AREA_UP);
            valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_SAFE_COUNT)//11
        {
            valName = tr(VAR_STNPARAM_MAP_SAFE_COUNT).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_SAFE1)//12
        {
            valName = tr(VAR_STNPARAM_MAP_SAFE1_DIST).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_SAFE2)//13
        {
            valName = tr(VAR_STNPARAM_MAP_SAFE2_DIST).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_WTOW_MIN)//14
        {
            valName = tr(VAR_STNPARAM_MAP_WTOW_MIN).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_WTOW_MAX)//15
        {
            valName = tr(VAR_STNPARAM_MAP_WTOW_MAX).arg(stnNo);
        }
        else if(inputParams[1] == PARAM_MSG_MAP_SENSOR_DIST)//16
        {
            valName = tr(VAR_STNPARAM_MAP_PAD_TO_SENSOR).arg(stnNo);
        }
        //end 2025_03_18_shha protocol add
        else
        {
            return ERR_COMMMATCH;
        }

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0)  return ERR_COREVALUE;
        outputParams.append(inputParams[1]);
        numFloatParam = value.val.f32;

        strForm.clear();
#if 1
        strForm.sprintf("%3.2f", numFloatParam);
#else
        for(int i=0; i < m_listDataList1.size(); i++)
        {
            if(m_listDataList1[i].bUseValue && valName == m_listDataList1[i].strValName)
            {
                if(m_listDataList1[i].bUseCombo == true)
                {


                }
                else if(m_listDataList1[i].bUseBtn == true)
                {
                    QString strTrue, strFalse;
                    if(m_listDataList1[i].)


                    strForm = (int)value.val.f32? "";
                }
                else
                {

                    strForm.sprintf("%3.2f", numFloatParam);
                }
                break;
            }
        }
#endif
        outputParams.append(strForm);

    }
    else
    {
        return ERR_COMMMATCH;
    }

    return ERR_NONE;
}

int comm_version_01 :: DecodeCommSETMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params)
{
    //qDebug("%s >>> size %d", Q_FUNC_INFO, commSplit.size());
    //for(int i=0; i < commSplit.size(); i++) qDebug("[%d]%s ", i, commSplit[i].toLocal8Bit().data());

    if(((commSplit.size() - 1) != NUM_OF_PARAM3) )
    {
        qDebug("%s Err case 1 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
        return ERR_PARAMETER;
    }
    else
    {                                               //2025_02_28_shha comm_debug
        if( ( (commSplit[2] == PARAM_MSG_DIST ) ||(commSplit[2] == PARAM_MSG_MINT)|| (commSplit[2] == PARAM_MSG_MAXT) || (commSplit[2] == PARAM_MSG_UPMGN) || (commSplit[2] == PARAM_MSG_DNMGN) ||//(commSplit[2] == PARAM_MSG_UPMGN) || (commSplit[2] == PARAM_MSG_DNMGN) ||
              (commSplit[2] == PARAM_MSG_MAP_USED ) ||(commSplit[2] == PARAM_MSG_MAP_ALARM)|| (commSplit[2] == PARAM_MSG_MAP_AREA_DN) || (commSplit[2] == PARAM_MSG_MAP_AREA_UP) || (commSplit[2] == PARAM_MSG_MAP_SAFE1) ||
              (commSplit[2] == PARAM_MSG_MAP_SAFE2 ) ||(commSplit[2] == PARAM_MSG_MAP_SAFE_COUNT)|| (commSplit[2] == PARAM_MSG_MAP_SPEED) || (commSplit[2] == PARAM_MSG_MAP_WTOW_MIN) || (commSplit[2] == PARAM_MSG_MAP_WTOW_MAX) || PARAM_MSG_MAP_SENSOR_DIST))
        {
            cmdId = commSplit[0]; //"SET MAP"
            params.append(commSplit[1]); //station no.
            params.append(commSplit[2]); //MSG.
            params.append(commSplit[3]); //value
        }
        else
        {
            qDebug("%s Err case 2 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
            return ERR_COMMMATCH;
        }

    }

    //qDebug("%s >>> size %d", Q_FUNC_INFO, params.size());
    //for(int i=0; i < params.size(); i++) qDebug("[%d]%s", i, params[i].toLocal8Bit().data());

    return ERR_NONE;
}

//rq dmap
//decode comm
int comm_version_01 :: DecodeCommRQDMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params)
{
    //qDebug("%s >>> size %d", Q_FUNC_INFO, commSplit.size());
    //for(int i=0; i < commSplit.size(); i++) qDebug("[%d]%s", i, commSplit[i].toLocal8Bit().data());

    if(((commSplit.size() - 1) != NUM_OF_PARAM2) )
    {
#ifdef EUGENE_FALCON_EFEM_DUMMY_CASSETTE
        if(((commSplit.size() - 1) != NUM_OF_PARAM1) )
        {
            if( (commSplit[1] == PARAM_MSG_STATUS) || (commSplit[1] == PARAM_MSG_THICK) )
            {
                cmdId = "RQ DMAP";
                params.append("20");            //Dummy : station no.20 (fix)
                params.append(commSplit[2]);    //MSG.
            }
            else
                return ERR_PARAMETER;
        }
        else
            return ERR_PARAMETER;

#else
        return ERR_PARAMETER;
#endif

    }
    else
    {
        if( (commSplit[2] == PARAM_MSG_STATUS) || (commSplit[2] == PARAM_MSG_THICK) )
        {
            cmdId = "RQ DMAP";
            params.append(commSplit[1]);    //station no.
            params.append(commSplit[2]);    //MSG.
        }
        else
        {
            //qDebug("%s Err case 2 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
            return ERR_COMMMATCH;
        }

    }

    //qDebug("%s >>> size %d", Q_FUNC_INFO, params.size());
    //for(int i=0; i < params.size(); i++) qDebug("[%d]%s", i, params[i].toLocal8Bit().data());

    return ERR_NONE;
}

int comm_version_01 :: ckRqDMapParams_ATRA(QStringList inputParams, QStringList &outputParams)
{
    QString valName = "";
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    QString strForm = "";
    QString strParam = "";

    float numFloatParam = 0.0f;
    int numTouchedSlot = 0;
    int numIntParam = 0;

    int mapArm = 0;
    int mapDual = 0;
    int mapCmd = 0;

    bool isNum = true;

    unsigned int stnNo = 1;
    unsigned int slotNo = 1;
    int maxSlot=0;

    float isTeach = 0.0f;
    float isSafe = 0.0f;
    float fMax = 0.0f;
    float fMin = 0.0f;

    //qDebug("%s >>> size %d", Q_FUNC_INFO, inputParams.size());
    //for(int i=0; i < inputParams.size(); i++) qDebug("[%d]%s", i, inputParams[i].toLocal8Bit().data());

    if(inputParams.size() == 2)
    {
        stnNo = inputParams[0].toUInt(&isNum) ;
        if(!isNum)
        {
            //qDebug("%s >>> err case 1", Q_FUNC_INFO);
            return ERR_COMMMATCH;
        }

        //2024_11_18_shha
        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value) != 0)
            return ERR_STATION;

        if(value.val.f32 != 1.0f) return ERR_STATION;

        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNo), &value) != 0)
            return ERR_MAP_NOT_SET;

        if(value.val.f32 != 1.0f) return ERR_MAP_NOT_SET;
        //end 2024_11_18_shha

        //slot
        valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);
        if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0)
        {
            //qDebug("%s >>> err case 2", Q_FUNC_INFO);
            return ERR_COREVALUE;
        }
        maxSlot = (int)value.val.f32;
        //

        if( inputParams[1] == PARAM_MSG_STATUS )
        {
            for(int i=0; i<maxSlot; i++)
            {
                slotNo = ((stnNo-1)*100) +i+1;
                valNames.append(tr(VAR_MAP_WAFER_STATUS).arg(slotNo));
            }
            nrobo->getVariables(valNames, values);
            //
            strForm.append(PARAM_MSG_STATUS);
            outputParams.append(strForm);

            for(int i=0; i<maxSlot; i++)
            {

                strForm.clear();
                strForm.sprintf("%02d",i+1);

                numFloatParam = values[i].val.f32;
                numIntParam = (unsigned int)(numFloatParam);

                if(numIntParam == 4)
                {
                    // crossed wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_CROSSED_MSG);
                }
                else if(numIntParam == 2)
                {
                    // Double wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_DOUBLE_MSG);
                }
                else if(numIntParam == 1)
                {
                    // One wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_ONE_MSG);
                }
                else if(numIntParam == 0 )
                {
                    // No wafer
                    strForm.append(" ");
                    strForm.append(COM_WAFER_STATUS_NO_MSG);
                }
               //else
               //{
               //     // Unknown
               //     strForm.append(" ");
               //     strForm.append(COM_WAFER_STATUS_UNKNOWN_MSG);
               // }

                outputParams.append(strForm);
            }
        }
        else if(inputParams[1] == PARAM_MSG_THICK)
        {

            for(int i=0; i<maxSlot; i++)
            {
                slotNo = ((stnNo-1)*100) +i+1;
                valNames.append(tr(VAR_MAP_WAFER_THICKNESS).arg(slotNo));
            }

            nrobo->getVariables(valNames, values);

            outputParams.append(PARAM_MSG_THICK);

            for(int i=0; i<maxSlot; i++)
            {

                numFloatParam = values[i].val.f32;

                strForm.clear();
                strForm.sprintf("%02d",i+1);
                outputParams.append(strForm);

                strForm.clear();
                strForm.sprintf("%3.2f",numFloatParam);
                outputParams.append(strForm);
            }
        }
        else
        {
            //qDebug("%s >>> err case 3", Q_FUNC_INFO);
            return ERR_COMMMATCH;
        }
    }
    else
    {
        return ERR_COMMMATCH;
    }

    return ERR_NONE;
}

//

//2024_09_05_shha expick
int comm_version_01::cmdExecEXPICK(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

//2024_08_09_shha
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    if((error = ckParams_ATRA_SV(inputParams)) == ERR_NONE)
#else
    if((error = ckParams(inputParams)) == ERR_NONE)
#endif
    {
        error = programRun(DEF_MACRO_EXPICK);
    }

    return error;
}

int comm_version_01::cmdExecEXPLACE(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;
//2024_08_09_shha
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    if((error = ckParams_ATRA_SV(inputParams)) == ERR_NONE)
#else
    if((error = ckParams(inputParams)) == ERR_NONE)
#endif
    {
        error = programRun(DEF_MACRO_EXPLACE);
    }

    return error;
}

int comm_version_01::cmdExecREPICK(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

//2024_08_09_shha
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    if((error = ckParams_ATRA_SV(inputParams)) == ERR_NONE)
#else
    if((error = ckParams(inputParams)) == ERR_NONE)
#endif
    {
        error = programRun(DEF_MACRO_REPICK);
    }

    return error;
}

int comm_version_01::cmdExecREPLACE(QStringList inputParams){

    int error = ERR_NONE;
    QStringList nullParams;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

//2024_08_09_shha
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    if((error = ckParams_ATRA_SV(inputParams)) == ERR_NONE)
#else
    if((error = ckParams(inputParams)) == ERR_NONE)
#endif
    {
        error = programRun(DEF_MACRO_REPLACE);
    }

    return error;
}
//end 2024_09_05_shha expick

/****************************************************************************
 * //shha
*****************************************************************************/
int comm_version_01 :: DecodeCommGoto_ATRA_SV(QStringList commSplit, QString &cmdId, QStringList &params)
{
    //qDebug("%s >>> size %d\n", Q_FUNC_INFO, commSplit.size());
    if(((commSplit.size() - 1) != NUM_OF_PARAM9) )
    {
        //qDebug("%s Err case 1 >>> size %d\n", Q_FUNC_INFO, commSplit.size());
        return ERR_PARAMETER;
    }
    else
    {
        if((commSplit[2] == PARAM_MSG_SLOT) && (commSplit[4] == PARAM_MSG_ARM) && (commSplit[6] == PARAM_MSG_GOTOSTEP) && (commSplit[8] == PARAM_MSG_WAFER_HANDLING_COUNT))
        {
            cmdId = commSplit[0];
            params.append(commSplit[1]);
            params.append(commSplit[3]);
            params.append(commSplit[5]);
            params.append(commSplit[7]);
            params.append(commSplit[9]);
        }
        else
        {
            return ERR_COMMMATCH;
        }
    }

    //qDebug("%s >>> CMD %s, param : %s, %s, %s, %s", Q_FUNC_INFO, cmdId.toLocal8Bit().data(), params[0].toLocal8Bit().data(), params[1].toLocal8Bit().data(), params[2].toLocal8Bit().data(), params[3].toLocal8Bit().data());
    return ERR_NONE;
}
//
/****************************************************************************
 * //shha
*****************************************************************************/
int comm_version_01::cmdExecGOTO_ATRA_SV(QStringList inputParams)
{

    int error = ERR_NONE;
    QStringList nullParams;
    QString valName = "";
    cn_variant value;

    nullParams.clear();

    response(CMD_RESPON_ACK, nullParams);

    //2024_10_31_shha
    if(system->isHome() != true) return ERR_ORIPOS;

    if((error = ckParams_GOTO_ATRA_SV(inputParams)) == ERR_NONE)
    {
        valName = VAR_MOTION_GOTOFLAG;
        value.val.f32 = 1.0f;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

        switch (g_iGotoStep)
        {
            case 1:
                error = programRun(DEF_MACRO_WAITPOS);
                break;

            case 2 :
                error = programRun(DEF_MACRO_EXTEND);
                break;

            case 3 :
                valName = (tr(VAR_MOTION_CURRENTCMD));
                nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
//2024_08_20_shha
#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) \
     || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) \
     || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)\
     || (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)

                error = programRun(DEF_MACRO_TEACH);
#else
                if(value.val.f32 < 1){
                    error = programRun(DEF_MACRO_UP);
                }
                else{
                    error = programRun(DEF_MACRO_DOWN);
                }
#endif
                break;

            case 4 :
                valName = (tr(VAR_MOTION_CURRENTCMD));
                nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

                if(value.val.f32 < 1){
                    error = programRun(DEF_MACRO_UP);
                }
                else{
                    error = programRun(DEF_MACRO_DOWN);
                }
                break;

            case 5 :
                error = programRun(DEF_MACRO_RETRACT);
                break;

            default:
                error = ERR_POSMATCH;
                break;
        }
    }

    return error;
}

int comm_version_01::ckParams_GOTO_ATRA_SV(QStringList inputParams)
{
    int ret = 0;
    bool isNum = true;
    unsigned int stnNo = 0;
    unsigned int slotNo = 0;
    unsigned int numSlot = 0;

    QString valName = "";
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    //qDebug("%s params size %d", Q_FUNC_INFO, inputParams.size());
    //for(int i=0; i < inputParams.size(); i++) qDebug("[param %d] %s", i, inputParams[i].toLocal8Bit().data());

    if(inputParams.size() < 5){
        return ERR_PARAMETER;
    }

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_COMMONMOVE;
    }

    //station
    stnNo = inputParams[0].toUInt(&isNum);
    if(!isNum){
        return ERR_STATION;
    }

    //2024_11_18_shha
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tr(VAR_STNPARAM_STATION_USE_FLAG).arg(stnNo), &value) != 0)
        return ERR_STATION;

    if(value.val.f32 != 1.0f) return ERR_STATION;
    //end 2024_11_18_shha

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
        return ERR_STATION;
    }

    numSlot = value.val.f32;

    if(numSlot < 1){
        return ERR_STATION;
    }

    //slot
    slotNo = inputParams[1].toUInt(&isNum);

    if(!isNum){
        return ERR_SLOTNO;
    }

    if(numSlot < slotNo){
        return ERR_SLOTNO;
    }

    //arm
    if(inputParams[2] != PARAM_MSG_DUALARM && inputParams[2] != PARAM_MSG_LOWERARM && inputParams[2] != PARAM_MSG_UPPERARM)
            return ERR_HANDTYPE;

    if(inputParams[2] != PARAM_MSG_DUALARM && inputParams[2] != PARAM_MSG_LOWERARM && inputParams[2] != PARAM_MSG_UPPERARM)
            return ERR_HANDTYPE;

    //R
    bool isPick;
    if(inputParams[3].length() < 2){
        return ERR_POSMATCH;
    }
    else if(inputParams[3].startsWith(PARAM_MSG_GOTOSTEP_GET)){
        isPick = true;
    }
    else if(inputParams[3].startsWith(PARAM_MSG_GOTOSTEP_PUT)){
        isPick = false;
    }
    else{
        return ERR_POSMATCH;
    }

    g_iGotoStep = inputParams[3].mid(1).toUInt(&isNum);

    valName = QString::number(g_iGotoStep);

    if(!isNum){
        return ERR_POSMATCH;
    }

    valNames.append(VAR_MOTION_CURRENTCMD);
    value.type = CNVAR_FLOAT;

    if(isPick)
    {
        value.val.f32 = 0;
    }
    else{
        value.val.f32 = 1;
    }

    values.append(value);

    //wafer handling count
    if(inputParams[4].toInt() < 1)
        return ERR_PARAMETER;

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnNo;
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = slotNo;
    values.append(value);

    if(inputParams[2] == PARAM_MSG_DUALARM)
    {
        valNames.append(VAR_MOTION_CURRENTDUAL);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 1.0f;
        values.append(value);

        valNames.append(VAL_MOTION_CURRENTARM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);
    }
    else if(inputParams[2]==PARAM_MSG_LOWERARM)
    {
        valNames.append(VAR_MOTION_CURRENTDUAL);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);

        valNames.append(VAL_MOTION_CURRENTARM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);
    }
    else //(inputParams[2]==PARAM_MSG_UPPERARM)
    {
        valNames.append(VAR_MOTION_CURRENTDUAL);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 0.0f;
        values.append(value);

        valNames.append(VAL_MOTION_CURRENTARM);
        value.type = CNVAR_FLOAT;
        value.val.f32 = 1.0f;
        values.append(value);
    }

    //wafer handling count
    valNames.append(VAR_SET_WAFER_HANDLING_NUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = inputParams[4].toInt();
    values.append(value);

    ret = nrobo->setVariables(valNames, values);
    if(ret!=0)
    {
        //QString err_msg;
        //err_msg.sprintf("%s >>> setVariables return %d\n", Q_FUNC_INFO, ret);
        //qDebug() << err_msg;
        //writeLog(err_msg, LOG_SYS);
        return ERR_VALUE;
    }

    foreach(cn_variant val, values)
    {
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    return ERR_NONE;
}


int comm_version_01::awcCalParamSetting(QStringList inputParams)
{
    unsigned int stnNo = 0;
    unsigned int slotNo = 0;
    unsigned int numSlot = 0;
    unsigned int masterArm = 0;
    unsigned int awcCount = 0;
    QString valName = "";
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    if(system->getMacroSt() == MACRO_RUNNING)
    {
        return ERR_COMMONMOVE;
    }

    stnNo = inputParams[0].toUInt();

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);
    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0)
    {
        return ERR_STATION;
    }
    numSlot = value.val.f32;
    if(numSlot < 1){
        return ERR_STATION;
    }
    slotNo = 1.0f;

#if (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT_PLUS)
    if(inputParams[1] == PARAM_MSG_LOWERARM){
        masterArm = 0.0f;
    }
    else if(inputParams[1] == PARAM_MSG_UPPERARM){
        masterArm = 1.0f;
    }
    else
    {
        return ERR_HANDTYPE;
    }
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
    if(inputParams[1] == PARAM_MSG_LEFT_LOWERARM){
        value.val.f32 = 0.0f;
    }
    else if(inputParams[1] == PARAM_MSG_LEFT_UPPERARM){
        value.val.f32 = 1.0f;
    }
    else if(inputParams[1] == PARAM_MSG_RIGHT_LOWERARM){
        value.val.f32 = 2.0f;
    }
    else if(inputParams[1] == PARAM_MSG_LEFT_LOWERARM){
        value.val.f32 = 3.0f;
    }
    else{
        return ERR_HANDTYPE;
    }
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
    if(inputParams[1] == RECV_PARAM_UPPER){
        masterArm = COM_MASTER_UPPER;
    }
    else if(inputParams[1] == RECV_PARAM_LOWER){
        masterArm = COM_MASTER_LOWER;
    }
    else
    {
        return ERR_ARMMODE;
    }
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_PINNACLE)
    if(inputParams[1] == RECV_PARAM_UPPER){
        masterArm = PINNACLE_MASTER_UPPER;
    }
    else if(inputParams[1] == RECV_PARAM_LOWER){
        masterArm = PINNACLE_MASTER_LOW;
    }
    else
    {
        return ERR_ARMMODE;
    }
#endif

    awcCount = inputParams[2].toUInt();

    valNames.append(VAR_STNPARAM_STNNO);
    value.type = CNVAR_FLOAT;
    value.val.f32 = stnNo;
    values.append(value);

    valNames.append(VAR_MOTION_SLOTNUM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = slotNo;
    values.append(value);

    valNames.append(VAL_MOTION_CURRENTARM);
    value.type = CNVAR_FLOAT;
    value.val.f32 = masterArm;
    values.append(value);

    valNames.append(VAR_MOTION_CURRENTDUAL);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0;
    values.append(value);

    valNames.append(VAR_AWCTEACH_COUNT);
    value.type = CNVAR_FLOAT;
    value.val.f32 = awcCount;
    values.append(value);

    nrobo->setVariables(valNames, values);

    return ERR_NONE;
}
//
int comm_version_01 ::cmdExecAWCCAL(QStringList inputParams)
{
    int error = ERR_NONE;
    QStringList nullParams;
    nullParams.clear();
    response(CMD_RESPON_ACK, nullParams);

    if((error = awcCalParamSetting(inputParams)) == ERR_NONE)
    {
         error = programRun(DEF_MACRO_AWCTEACH);
    }
    return error;
}

int comm_version_01 :: cmdExecSetWafer(QStringList inputParams)
{
    int error = ERR_NONE;
    cn_variant value;
    QString valName;
    QStringList nullParams;
    nullParams.clear();
    response(CMD_RESPON_ACK, nullParams);

    //lower
    if(inputParams[0] == "L")
    {
        valName=DEF_VAR_IS_LOWWAFER;
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
        if(inputParams[1] == "ON")
        {
            value.val.f32 = (unsigned int)(value.val.f32) | 0x01;
        }
        else if(inputParams[1] == "OFF")
        {
            value.val.f32 = (unsigned int)(value.val.f32) & 0x0E;
        }
        else
            error = ERR_PARAMETER;
    }
    //upper
    else if(inputParams[0] == "U")
    {
        valName=DEF_VAR_IS_UPWAFER;
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
        if(inputParams[1] == "ON")
        {
            value.val.f32 = (unsigned int)(value.val.f32) | 0x01;
        }
        else if(inputParams[1] == "OFF")
        {
            value.val.f32 = (unsigned int)(value.val.f32) & 0x0E;
        }
        else
            error = ERR_PARAMETER;
    }
    else
    {
        error = ERR_HANDTYPE;
    }

    if(error != ERR_NONE)
    {
        return error;
    }

    value.type = CNVAR_FLOAT;
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

    nrobo->saveVariable();
    response(CMD_RESPON_ACK, nullParams);
    return error;
}

//2025_03_18_shha protocol add
int comm_version_01 :: ckSETMAPParams_ATRA(QStringList inputParams, QStringList &outputParams)
{
    int ret=ERR_NONE, stnNo=1;
    bool isNum = true;
    QString valName, valName2;
    cn_variant value;

    //qDebug("%s >>>> size %d", Q_FUNC_INFO, inputParams.size());
    //for(int i=0; i < inputParams.size(); i++) qDebug("%s ", inputParams[i].toLocal8Bit().data());

    stnNo = inputParams[0].toUInt(&isNum);
    if(!isNum) return ERR_PARAMETER;

    value.type = CNVAR_FLOAT;
    value.val.f32 = inputParams[2].toFloat(&isNum);
    if(!isNum) return ERR_PARAMETER;

    if(inputParams[1] == PARAM_MSG_DIST)    //1
    {
        valName = tr(VAR_STNPARAM_MAP_DIST_DETECT).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_DIST_DETECT;
    }
    else if(inputParams[1] == PARAM_MSG_MINT)   //2
    {
        valName = tr(VAR_STNPARAM_MAP_WAFER_THICKNESS_MIN).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_WAFER_THICKNESS_MIN;
        //valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN).arg(stnNo);
        //valName2 = VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN;
    }
    else if(inputParams[1] == PARAM_MSG_MAXT)   //3
    {
        valName = tr(VAR_STNPARAM_MAP_WAFER_THICKNESS_MAX).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_WAFER_THICKNESS_MAX;
        //valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP).arg(stnNo);
        //valName2 = VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP;
    }
    else if(inputParams[1] == PARAM_MSG_UPMGN)  //4 //PARAM_MSG_UPMGN or PARAM_MSG_MAP_Z_OFFSET_UP
    {
        valName = tr(VAR_STNPARAM_MAP_OFFSET_Z_UP).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_OFFSET_Z_UP;
    }
    else if(inputParams[1] == PARAM_MSG_DNMGN)  //5 //PARAM_MSG_DNMGN or PARAM_MSG_MAP_Z_OFFSET_DN
    {
        valName = tr(VAR_STNPARAM_MAP_OFFSET_Z_DOWN).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_OFFSET_Z_DOWN;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_ALARM)  //6
    {
        valName = tr(VAR_STNPARAM_STATION_MAP_ALARM_USE).arg(stnNo);
        valName2 = VAR_STNPARAM_STATION_MAP_ALARM_USE;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_AREA_DN)    //7
    {
        valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN).arg(stnNo);
        valName2 = VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_AREA_UP)    //8
    {
        valName = tr(VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP).arg(stnNo);
        valName2 = VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_SAFE1)  //9
    {
        valName = tr(VAR_STNPARAM_MAP_SAFE1_DIST).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_SAFE1_DIST;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_SAFE2)  //10
    {
        valName = tr(VAR_STNPARAM_MAP_SAFE2_DIST).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_SAFE2_DIST;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_SAFE_COUNT) //11
    {
        valName = tr(VAR_STNPARAM_MAP_SAFE_COUNT).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_SAFE_COUNT;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_SPEED)  //12
    {
        valName = tr(VAR_STNPARAM_MAP_SPEED).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_SPEED;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_USED)   //13
    {
        valName = tr(VAR_STNPARAM_STATION_MAP_USE_FLAG).arg(stnNo);
        valName2 = VAR_STNPARAM_STATION_MAP_USE_FLAG;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_WTOW_MAX)   //14
    {
        valName = tr(VAR_STNPARAM_MAP_WTOW_MAX).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_WTOW_MAX;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_WTOW_MIN)   //15
    {
        valName = tr(VAR_STNPARAM_MAP_WTOW_MIN).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_WTOW_MIN;
    }
    else if(inputParams[1] == PARAM_MSG_MAP_SENSOR_DIST)    //16
    {
        valName = tr(VAR_STNPARAM_MAP_PAD_TO_SENSOR).arg(stnNo);
        valName2 = VAR_STNPARAM_MAP_PAD_TO_SENSOR;
    }
    else
        return ERR_PARAMETER;

    //2025_03_27_shha min max debug
    //2025_03_24_shha min max check
    for(int i=0; i < m_nDataCnt1; i++)
    {
        if(m_listDataList1[i].bUseValue && m_listDataList1[i].strValName == valName2)
        {
            if(m_listDataList1[i].bUseCombo == true)
            {
                //qDebug("%s >>>> case 11111 : %d, %f", Q_FUNC_INFO, (int)value.val.f32, value.val.f32);
                int size = m_listDataList1[i].listCombo.size();

                if((int)value.val.f32<0 || (int)value.val.f32 >= size)
                    ret = ERR_VALUE;
                else
                    ret = ERR_NONE;
            }
            else if(m_listDataList1[i].bUseBtn == true)
            {
                //qDebug("%s >>>> case 22222 : %d, %f", Q_FUNC_INFO, (int)value.val.f32, value.val.f32);
                if( (int)value.val.f32 != 0 && (int)value.val.f32 != 1)
                    ret = ERR_VALUE;
                else
                    ret = ERR_NONE;
            }
            else
            {
                //qDebug("%s >>>> %s %f ~ %f, %f", Q_FUNC_INFO, m_listDataList1[i].strValName.toLocal8Bit().data(), m_listDataList1[i].dMin, m_listDataList1[i].dMax, value.val.f32);
                if(value.val.f32 < (float)m_listDataList1[i].dMin || value.val.f32 > (float)m_listDataList1[i].dMax)
                    ret = ERR_VALUE;
                else
                    ret = ERR_NONE;

                break;
            }
        }
    }

    if(ret != ERR_NONE) return ret;
    //end 2025_03_24_shha min max check

    ret = nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    if(ret != 0) ret=ERR_COREVALUE;

    nrobo->saveVariable();

    return ret;
}



int comm_version_01 :: cmdExecRQSTNPRM_ATRA(QStringList inputParams)
{
    int ret=0;


    return ret;
}


int comm_version_01 :: cmdExecSETSTNPRM_ATRA(QStringList inputParams)
{
    int ret=0;

    return ret;
}
//end 2025_03_18_shha protocol add


//2025_03_31_shha Vactra orbit protocol add
int comm_version_01::encodeStatus_VACTRA_ORBIT(QStringList &outputParams)
{

    QString status;
    QString valName;
    cn_variant value;

    //error code
    if(system->isError()){
        status.sprintf("%04x", commError->crError());
    }
    else{
        status.sprintf("%04x", 0);
    }

    //lower wafer
    valName = DEF_VAR_IS_LOWWAFER; //"g_wfr_exist_l";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0)
    {
        status.append("1");
        status.append("1");
    }
    else
    {
        status.append("0");
        status.append("0");
    }

    //upper wafer
    valName = DEF_VAR_IS_UPWAFER;//"g_wfr_exist_u";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);


    if(value.val.f32 != 0)
    {
        status.append("1");
        status.append("1");
    }
    else
    {
        status.append("0");
        status.append("0");
    }

    // check is home position
    if(system->isHome()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // check is ready position
    if(system->isSafePose())    status.append("1");
    else status.append("0");


    // servo status
    if(system->isServo()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // running status
    if(system->getMacroSt() == MACRO_RUNNING){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // interlock status
    if(system->getInterLockFlag() == 0){
        status.append("0");
    }
    else{
        status.append("1");
    }

    // mode status
    if( (system->getMode() != TEACH_REMOTE) && (system->getMode() != TEACH_AUTO))
        status.append("0");
    else
        status.append("1");

    // ems status
    if(system->isEmergency()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    // backup Battery status
    if(sdoMonitor->isBackupBatWarning()){
        status.append("1");
    }
    else{
        status.append("0");
    }

    outputParams.clear();
    outputParams.append(status);

    return ERR_NONE;
}
//

//2025_03_31_shha Vactra orbit protocol add
int comm_version_01::ckStation_VACTRA_ORBIT(QStringList inputParams, QStringList &outputParams){

    int error = ERR_NONE;
    int stnNo = 0;
    float CheckValue = 0.0f;
    float axisInfo[4];
    bool isNum = true;
    QString strForm = "";
    QString valName = "";
    cn_variant value;

    outputParams.clear();
    stnNo = inputParams[0].toInt(&isNum);

    if((!isNum) || (stnNo > DEF_MAX_NUM_STATION) || (stnNo < 1)){
        error = ERR_STATION;
        return error;
    }

    if(inputParams.size() < NUM_OF_PARAM1){
        return ERR_PARAMETER;
    }

    if(inputParams[1] == PARAM_RET_POSL || inputParams[1] == PARAM_RET_POSU)
    {
        if(inputParams[1] == PARAM_RET_POSL)
            valName = (tr(VAR_STNPARAM_LOCA1).arg(stnNo));
        else
            valName = (tr(VAR_STNPARAM_LOCA2).arg(stnNo));

        nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,valName,&value);

        axisInfo[0] = value.val.trans.p[0];
        axisInfo[1] = value.val.trans.p[1];
        axisInfo[2] = value.val.trans.p[2];
        axisInfo[3] = value.val.trans.eu[0];

        strForm.sprintf("%d X %.3f Y %.3f Z %.3f T %.3f",stnNo,axisInfo[0],axisInfo[1],axisInfo[2],axisInfo[3]);
    }
    else if(inputParams[1] == PARAM_RET_UP){

        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d UP %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_DOWN){

        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d DOWN %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_SLOT){

        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SLOT %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_PITCH){

        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d PITCH %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_SPEED){

        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SPEED %.3f",stnNo,CheckValue);
    }
    else if(inputParams[1] == PARAM_RET_AWC){

        valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;

        if(CheckValue > 0){
            strForm.sprintf("%d AWC ON",stnNo);
        }
        else{
            strForm.sprintf("%d AWC OFF",stnNo);
        }
    }
    else if(inputParams[1] == PARAM_RET_EDGE){

        valName = (tr(VAR_STNPARAM_EDGE_IDT).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d GRIP_OFFSET %.3f",stnNo,CheckValue);
    }
    else{
        error = ERR_COMMMATCH;
        return error;
    }

    outputParams.append(strForm);

    return error;
}

//2025_03_31_shha Vactra orbit protocol add
int comm_version_01::changeStation_VACTRA_ORBIT(QStringList inputParams)
{

    int error = ERR_NONE;
    int stnNo = 0;
    bool isNum = true;
    float comval;
    float comParam[4];//Coordinate data

    QString valName;
    cn_variant value;

    if(inputParams.size() < NUM_OF_PARAM2){
        error = ERR_PARAMETER;
        return error;
    }

    stnNo = inputParams[0].toUInt(&isNum);

    if((!isNum) || (stnNo > DEF_MAX_NUM_STATION) || (stnNo < 1))
    {
        error = ERR_STATION;
        return error;
    }

    if(inputParams[1] == PARAM_RET_POSL || inputParams[1] == PARAM_RET_POSU)
    {
        if(inputParams.size() != NUM_OF_PARAM6){//1(num_station) + 1(POSL/POSU) + 4(Coordinate data X,Y,Z,T)
            //qDebug() << Q_FUNC_INFO << ">>>>> param size : " << inputParams.size();
            return ERR_PARAMETER;
        }

        for(int i= 0; i<(sizeof(comParam)/ sizeof(float)); i++)
        {
            comParam[i] = inputParams[i+2].toFloat(&isNum);

            if(!isNum){
                return ERR_COMMMATCH;
            }
        }//Coordinate data

        if(inputParams[1] == PARAM_RET_POSL)
            valName = (tr(VAR_STNPARAM_LOCA1).arg(stnNo));
        else
            valName = (tr(VAR_STNPARAM_LOCA2).arg(stnNo));

        value.val.trans.p[0] = comParam[0];//x
        value.val.trans.p[1] = comParam[1];//y
        value.val.trans.p[2] = comParam[2];//z
        value.val.trans.eu[0] = comParam[3];//t
        value.val.trans.eu[1] = 0;
        value.val.trans.eu[2] = 0;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_TRANS,valName,value,true);

        valName = VAR_STNPARAM_STATION_SAVE_FLAG;
        value.val.f32 = 1.0;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

        valName = VAR_STNPARAM_STATION_NUMBER_BG;
        value.val.f32 = stnNo;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_UP){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_DOWN){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_SLOT){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_PITCH){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(inputParams[1] == PARAM_RET_SPEED){

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        comval = inputParams[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    //["NONE", "BOTH", "LEFT", "RIGHT"],
    //stn_wf_det_mode[%1]
    else if(inputParams[1] == PARAM_RET_AWC)
    {

        if(inputParams.size() != 3){
            return ERR_PARAMETER;
        }

        if(inputParams[2] == PARAM_MSG_ON){
            comval = 1.0;
            valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            }
        else if(inputParams[2] == PARAM_MSG_OFF){
            comval = 0.0;
            valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            }
        else{
            return ERR_COMMMATCH;
        }
    }
    else if(inputParams[1] == PARAM_RET_LIMIT){

        if(inputParams.size() != 4){
            return ERR_PARAMETER;
        }

        if(inputParams[2] == PARAM_MSG_AWCLIMIT_MAXX)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(inputParams[2] == PARAM_MSG_AWCLIMIT_MAXY)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(inputParams[2] == PARAM_MSG_AWCLIMIT_MINX)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(inputParams[2] == PARAM_MSG_AWCLIMIT_MINY)
        {
            comval = inputParams[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else{
            return ERR_COMMMATCH;
        }
    }


//    nrobo->saveVariable();
    if(gque_pop_cnt == (gque_push_cnt + 1) % (QUE_MAX_CNT)){

        return ERR_CORESYSTEM;
    }

    gque_push_cnt = ((gque_push_cnt+1) % (QUE_MAX_CNT));

    station->RefreshData();

    return error;
}

//2025_03_31_shha Vactra orbit protocol add
int comm_version_01::cmdExecSETSPEED_VACTRA_ORBIT(QStringList inputParams){

    int error = ERR_NONE;
    bool isNum;
    float speed = 0.0f;
    QStringList nullParams;
    QString speedName;

    nullParams.clear();

    speed = inputParams[0].toInt(&isNum);
    if(!isNum)
    {
        error = ERR_PARAMETER;
        return error;
    }

    if(speed <= 0.0f || speed > 100.0f)
    {
        error = ERR_PARAMETER;
        return error;
    }

    if(coreSetSpeed(speed) != ERR_NONE){
        error = ERR_MACROFAIL;
        return error;
    }

    response(CMD_RESPON_ACK, nullParams);

    return error;
}

//2025_03_31_shha Vactra orbit protocol add
int comm_version_01::cmdExecRQSPEED_VACTRA_ORBIT()
{

    int error = ERR_NONE;
    QStringList data;
    QString speedName;
    float speed = 0.0f;

    data.clear();

    speed = nrobo->getOverrideSpeed();
    speedName = QString::number(speed);
    data.append(speedName);

    response(CMD_RESPON_RQ_SPEED, data);

    return error;
}
