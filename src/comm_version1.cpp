#include "comm_version1.h"
#include <QTimer>

ST_COMM comm_version1::nullComm = {COMM_NULL, "", 0, COMM_RET_NONE};

ST_COMM comm_version1::arrComm[] = {
    {COMM_MV_SON,           "SON",          0,  COMM_RET_ACK        },
    {COMM_MV_SOFF,          "SOFF",         0,  COMM_RET_ACK        },
    {COMM_MV_HOME,          "HOME",         0,  COMM_RET_DONE       },
    {COMM_MV_READY,         "READY",        0,  COMM_RET_DONE       },
    {COMM_MV_PICK,          "PICK",         3,  COMM_RET_DONE       },
    {COMM_MV_PLACE,         "PLACE",        3,  COMM_RET_DONE       },
    {COMM_MV_REPICK,        "REPICK",       3,  COMM_RET_DONE       },
    {COMM_MV_REPLACE,       "REPLACE",      3,  COMM_RET_DONE       },
    {COMM_MV_EXPICK,        "EXPICK",       3,  COMM_RET_DONE       },
    {COMM_MV_EXPLACE,       "EXPLACE",      3,  COMM_RET_DONE       },
    {COMM_MV_GOTO,          "GOTO",         4,  COMM_RET_DONE       },
    {COMM_MV_SWAP,          "SWAP",         3,  COMM_RET_DONE       },
    {COMM_MV_INIT,          "INIT",         0,  COMM_RET_DONE       },
    {COMM_MV_PAUSE,         "PAUSE",        0,  COMM_RET_ACK        },
    {COMM_MV_RESUME,        "RESUME",       0,  COMM_RET_ACK        },
    {COMM_MV_STOP,          "STOP",         0,  COMM_RET_ACK        },
    {COMM_MV_WCHECK,        "WCHECK",       0,  COMM_RET_DONE       },
    {COMM_RQ_POS,           "RQ POS",       0,  COMM_RET_POS        },
    {COMM_RQ_STATUS,        "RQ STATUS",    0,  COMM_RET_STATUS     },
    {COMM_RQ_PRESENT,       "RQ PRESENT",   3,  COMM_RET_PRESENT    },
    {COMM_RQ_SPEED,         "RQ SPEED",     0,  COMM_RET_SPEED      },
    {COMM_RQ_STATION,       "RQ STATION",   2,  COMM_RET_STATION    },
    {COMM_RQ_AWC,           "RQ AWC",       0,  COMM_RET_AWC        },
    {COMM_SET_HELLO,        "HELLO",        0,  COMM_RET_ACK        },
    {COMM_SET_SPEED,        "SET SPEED",    1,  COMM_RET_ACK        },
    {COMM_SET_EVENT,        "EVENT",        1,  COMM_RET_ACK        },
    {COMM_SET_RESET,        "RESET",        0,  COMM_RET_ACK        },
    {COMM_SET_STATION,      "SET STATION",  2,  COMM_RET_ACK        },
    {COMM_SET_WAFER,        "SET WAFER",    2,  COMM_RET_ACK        },
    {COMM_RQ_LOAD,          "RQ LOAD",      0,  COMM_RET_LOAD       },
    {COMM_RQ_COUNT,         "RQ COUNT",     0,  COMM_RET_COUNT      },
    {COMM_MV_AWCCAL,        "AWCCAL",       4,  COMM_RET_DONE       },
    {COMM_SET_DOOROPEN,     "DR OPEN",      1,  COMM_RET_ACK        },
    {COMM_SET_DOORCLOSE,    "DR CLOSE",     1,  COMM_RET_ACK        },
    {COMM_MV_DPICK,         "DPICK",        5,  COMM_RET_DONE       },
    {COMM_MV_ACT,           "ACT",          2,  COMM_RET_DONE       },
    {COMM_MV_MAP,           "MAP",          2,  COMM_RET_DONE       },
    {COMM_SET_MAP,          "SET MAP",      1,  COMM_RET_ACK        },
    {COMM_RQ_MAP,           "RQ MAP",       1,  COMM_RET_MAP        },
    {COMM_RQ_DMAP,          "RQ DMAP",      1,  COMM_RET_DMAP       }
};

ST_COMM comm_version1::arrRet[] = {
    {COMM_RET_ACK,          "ACK",          0,  COMM_RET_NONE       },
    {COMM_RET_DONE,         "DONE",         0,  COMM_RET_NONE       },
    {COMM_RET_NAK,          "_ERR",         1,  COMM_RET_NONE       },
    {COMM_RET_POS,          "POS",          4,  COMM_RET_NONE       },
    {COMM_RET_STATUS,       "STATUS",       1,  COMM_RET_NONE       },
    {COMM_RET_PRESENT,      "PRESENT",      4,  COMM_RET_NONE       },
    {COMM_RET_SPEED,        "SPEED",        1,  COMM_RET_NONE       },
    {COMM_RET_STATION,      "STATION",      1,  COMM_RET_NONE       },
    {COMM_RET_AWC,          "AWC",          2,  COMM_RET_NONE       },
    {COMM_RET_LOAD,         "LOAD",         5,  COMM_RET_NONE       },
    {COMM_RET_COUNT,        "COUNT",        3,  COMM_RET_NONE       },
    {COMM_RET_MAP,          "RQ MAP",       2,  COMM_RET_NONE       },
    {COMM_RET_DMAP,         "RQ DMAP",    100,  COMM_RET_NONE       }
};
//{COMM_RET_LOAD,         "LOAD",         axisNum,  COMM_RET_NONE       }
//axisNum 5 in ADS,VDS.., 4 in Vactra

comm_version1::comm_version1(QObject *parent){
    setParent(parent);

    server = new QTcpServer(this);
    system = SystemStatus::getInstance();
    stninfo  = job_test_station::getInstance();
    sdoMonitor = SDOreadThread::getInstance();
    commError = comm_errorcode_msg::getInstance();
    //awcStatic = dlg_awcteach_static::getInstance();

    isAutoResponse = false;
    isAWC = false;
    isMapTeach = false;
    client = NULL;
    portNo = 0;

    commIndex[0] = -1;
    commIndex[1] = -1;

    watchdog.waitTime = 300;
    watchdog.remainTime = -1;

    curExecute = nullComm;

    delayedResp.remainTime = -1;

    servoWait.isCheckOn = false;
    servoWait.waitTime = 1000;
    servoWait.remainTime = -1;

    delayInitTimer.remainTime = -1;

    errResetWait.waitTime = 20000;
    errResetWait.remainTime = -1;
    g_iGotoStep = 0;
    // SB 11.10 Init Flag Add
    g_iInitFlag = 0;



    map["POS"] = REV_MSG_POS;
    map["UP"] = REV_MSG_UP;
    map["DOWN"] = REV_MSG_DOWN;
    map["SLOT"] = REV_MSG_SLOT;
    map["PITCH"] = REV_MSG_PITCH;
    map["SPEED"] = REV_MSG_SPEED;
    map["AWC"] = REV_MSG_AWC;
    map["LIMIT"] = REV_MSG_LIMIT;

    QTimer* mainTimer = new QTimer(this);
    connect(mainTimer, SIGNAL(timeout()), this, SLOT(excuteComm()));
    connect(mainTimer, SIGNAL(timeout()), this, SLOT(delayExecuter()));
    mainTimer->start(1);
}

bool comm_version1::startListen(int port){

    bool retVal = false;
    portNo = port;

    if(server->listen(QHostAddress::Any, portNo)){
        connect(server, SIGNAL(newConnection()), this, SLOT(onNewConnect()));

        retVal = true;
    }

    return retVal;
}


bool comm_version1::reStartListen(){
    return startListen(portNo);
}


void comm_version1::stopListen(){
    server->close();

    if(client != NULL){
        client->disconnectFromHost();
        client = NULL;
    }
}

void comm_version1::onNewConnect(){

    QTcpSocket* oldClient = client;
    commBuffer.clear();
    client = server->nextPendingConnection();

    if(oldClient != NULL){
        oldClient->disconnectFromHost();
    }

    watchdog.commIndex = commIndex[0] - 1;

    connect(client, SIGNAL(disconnected()), this, SLOT(onDisconnect()));
    connect(client, SIGNAL(readyRead()), this, SLOT(onRequest()));

    /*
    disconnect(server, SIGNAL(newConnection()), this, SLOT(onNewConnect()));
    server->close();
    */

    emit writeLog(tr("client %1 [%2] connected")
                            .arg(client->peerAddress().toString())
                            .arg(client->peerPort()), LOG_SYS);
}

void comm_version1::onDisconnect(){

    if(QTcpSocket* oldClient = qobject_cast<QTcpSocket*>(sender())){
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

void comm_version1::onRequest(){

    if(client != NULL){
        QString readed = client->readAll().toUpper();
        commBuffer.append(readed);
        QStringList commLine = commBuffer.split(QRegExp("\n|\r\n|\r"));
        commBuffer.clear();

        if((!readed.endsWith('\r')) && (!readed.endsWith('\n'))){
            commBuffer.append(commLine.last());
            commLine.removeLast();

            if((commIndex[0] == commIndex[1]) && (watchdog.commIndex != commIndex[0])){
                watchdog.commIndex = commIndex[0];
                watchdog.remainTime = watchdog.waitTime;}
        }
        else{
            watchdog.remainTime = -1;
        }

        foreach(QString comm, commLine){
            if(comm.trimmed() != ""){

                if(comm.length() >= DEF_MAXLENGTH_COMM)
                {
                    comm.left(DEF_MAXLENGTH_COMM-1);
                    comm.append("");
                }

                int index = commIndex[0];

                if(++index >= DEF_SIZE_COMMBUFF){
                    index = 0;
                }

                strcpy(commLingBuffer[index], comm.toUtf8().constData());

                commIndex[0] = index;

                emit writeLog(comm, LOG_RX);
            }
        }
    }
}

int comm_version1::decodeComm(QString comm, ST_COMM &commSt, QStringList &params){

    int error = ERR_NONE;
    int size = sizeof(arrComm) / sizeof(ST_COMM);

    commSt.id = COMM_RET_NAK;
    params.clear();

    QStringList commSplit = comm.split(" ");
    int splitSize = commSplit.size();

    if(splitSize < 1){
        error = ERR_COMMMATCH;
        return error;
    }
    else if((commSplit[0] == COM_REV_RQ_MSG) || (commSplit[0] == COM_REV_SET_MSG)){
        if(splitSize < 2){
            error = ERR_COMMMATCH;
            return error;
        }
        else{
            commSplit[1] = commSplit[0] + COM_REV_SPACE_MSG + commSplit[1];
            commSplit.removeFirst();
            splitSize--;
        }
    }

    while(size-- > 0){
        if(arrComm[size].command == commSplit[0]){
            commSt = arrComm[size];
            break;
        }
    }

    switch(commSt.id){
        case COMM_MV_SON:
        case COMM_MV_SOFF:
        case COMM_MV_HOME:
        case COMM_MV_READY:
        case COMM_MV_PAUSE:
        case COMM_MV_RESUME:
        case COMM_MV_STOP:
        case COMM_MV_WCHECK:
        case COMM_MV_INIT:
        case COMM_RQ_POS:
        case COMM_RQ_STATUS:
        case COMM_RQ_SPEED:
        case COMM_RQ_AWC:
        case COMM_SET_HELLO:
        case COMM_SET_SPEED:
        case COMM_SET_EVENT:
        case COMM_SET_RESET:
        case COMM_SET_WAFER:
        case COMM_RQ_LOAD:
        case COMM_RQ_COUNT:
        case COMM_MV_ACT:
            if(commSt.paramSize != (splitSize - 1)){
                error = ERR_PARAMETER;
                return error;
            }
            params.append(commSplit.mid(1));
            break;

        case COMM_SET_STATION:

        //qDebug() << " COMM_SET_STATION   paramSize : "<< commSt.paramSize << "splitSize : "<<splitSize;
            if(commSt.paramSize > splitSize ){
                //check splitSize is less than min paramsize
                error = ERR_PARAMETER;
                return error;
            }


            switch(map[commSplit[2]])
            {
                case REV_MSG_UP :
                case REV_MSG_DOWN :
                case REV_MSG_SLOT :
                case REV_MSG_PITCH :
                case REV_MSG_SPEED :
                case REV_MSG_AWC :
                    if((commSt.paramSize * 2) != splitSize ){
                        //splitSize is min
                        error = ERR_PARAMETER;
                        return error;
                    }
                    else
                    {
                        params.append(commSplit.mid(1));
                    }
                    break;

                case REV_MSG_LIMIT :
                    if( (commSt.paramSize * 2) != splitSize ){
                        //splitSize is min + 1
                        error = ERR_PARAMETER;
                        return error;
                    }
                    else if((commSplit[3] == "MAXX")||(commSplit[3] == "MAXY")
                            ||(commSplit[3] == "MINX")||(commSplit[3] == "MINY"))
                    {
                        params.append(commSplit.mid(1));
                    }
                    else
                    {
                        error = ERR_COMMMATCH;
                        return error;
                    }
                        break;

                case REV_MSG_POS :
                    if( (commSt.paramSize + 6) != splitSize ){
                        //splitSize is max = min + 3
                        error = ERR_PARAMETER;
                        return error;
                    }
                    else if((commSplit[3] == "L")||(commSplit[3] == "U"))
                    {
                        params.append(commSplit.mid(1));
                    }
                    else
                    {
                        error = ERR_COMMMATCH;
                        return error;
                    }
                        break;
                default :
                    error = ERR_COMMMATCH;
                    return error;
            }
            break;


            break;
        case COMM_RQ_STATION:

        //qDebug() << " COMM_RQ_STATION   paramSize : "<< commSt.paramSize << "splitSize : "<<splitSize;
            if(commSt.paramSize > splitSize){
                //check splitSize is less than min paramsize
                error = ERR_PARAMETER;
                return error;
            }

            switch(map[commSplit[2]])
            {
                case REV_MSG_UP :
                case REV_MSG_DOWN :
                case REV_MSG_SLOT :
                case REV_MSG_PITCH :
                case REV_MSG_SPEED :
                case REV_MSG_AWC :
                    if( (commSt.paramSize + 1) != splitSize){
                        //splitSize is min
                        error = ERR_PARAMETER;
                        return error;
                    }
                    else
                    {
                        params.append(commSplit.mid(1));
                    }
                    break;

                case REV_MSG_LIMIT :

                    if( (commSt.paramSize + 1) != splitSize){
                        //splitSize is min + 1
                        error = ERR_PARAMETER;
                        return error;
                    }
                    else if((commSplit[3] == "MAXX")||(commSplit[3] == "MAXY")
                            ||(commSplit[3] == "MINX")||(commSplit[3] == "MINY"))
                    {
                        params.append(commSplit.mid(1));
                    }
                    else
                    {
                        error = ERR_COMMMATCH;
                        return error;
                    }
                    break;

                case REV_MSG_POS :
                    if( (commSt.paramSize + 2) != splitSize){
                        //splitSize is max = min + 1
                        error = ERR_PARAMETER;

                        return error;
                    }
                    else if((commSplit[3] == "L")||(commSplit[3] == "U"))
                    {
                        params.append(commSplit.mid(1));
                    }
                    else
                    {
                        error = ERR_COMMMATCH;
                        return error;
                    }
                        break;

                default :
                    error = ERR_COMMMATCH;
                    return error;
            }

            break;

        case COMM_MV_PICK:
        case COMM_MV_PLACE:
        case COMM_MV_GOTO:
        case COMM_MV_EXPICK:
        case COMM_MV_EXPLACE:
        case COMM_MV_REPICK:
        case COMM_MV_REPLACE:
        case COMM_MV_SWAP:
        case COMM_MV_DPICK:
            if((commSt.paramSize * 2) != splitSize){
                //qDebug() << (commSt.paramSize * 2) << splitSize;
                error = ERR_PARAMETER;
            }
            else if((commSplit[2] == COM_REV_SLOT_MSG) && (commSplit[4] == COM_REV_ARM_MSG)){
                if((commSt.id == COMM_MV_GOTO) && (commSplit[6] != "R")){
                    error = ERR_COMMMATCH;
                }
                else if((commSt.id == COMM_MV_DPICK) && ((commSplit[6] != "X") || (commSplit[8] != "Y") )){
                    error = ERR_COMMMATCH;
                }
                else{
                    for(int i=1; i<splitSize; i+=2){
                        params.append(commSplit[i]);
                    }
                }
            }
            else{
                error = ERR_COMMMATCH;
            }

            break;

        case COMM_MV_AWCCAL:

            if(commSt.paramSize > splitSize){
                error = ERR_PARAMETER;
            }
            else{
                if((commSplit[2] == COM_REV_ARM_MSG) ){
                    for(int i=1; i<splitSize; i+=2){
                        params.append(commSplit[i]);
                    }
                }
                if(splitSize > commSt.paramSize){
                    params.append(commSplit[splitSize-1]);
                }
            }
            break;

        case COMM_RQ_PRESENT:
            if(commSt.paramSize != splitSize){
                error = ERR_PARAMETER;
            }
            else{
                if(commSplit[1] == COM_REV_ARM_MSG){
                    params.append(commSplit[2]);
                }
                else{
                    error= ERR_COMMMATCH;
                }
            }

        case COMM_MV_MAP:
            if((commSt.paramSize * 2) != splitSize){
                error = ERR_PARAMETER;
            }
            else{
                    if(commSplit[2] == COM_REV_SAFE_MSG || commSplit[2] == COM_REV_MAP_TEACH_MSG){
                        params.append(commSplit.mid(1));
                    }
                    else{
                        error= ERR_COMMMATCH;
                    }
            }

            break;


        case COMM_SET_MAP:
            if((commSt.paramSize * 2) != splitSize-1){
                error = ERR_PARAMETER;
            }
            else{
                    if( (commSplit[1] == COM_REV_SAFE_DIST_MSG) \
                            || (commSplit[1] == COM_REV_MAX_THREHOLD_MSG) || (commSplit[1] == COM_REV_MIN_THREHOLD_MSG) \
                            || (commSplit[1] == COM_REV_MAP_Z_UP_MARGIN) || (commSplit[1] == COM_REV_MAP_Z_DOWN_MARGIN) ){
                        params.append(commSplit.mid(1));
                    }
                    else{
                        error= ERR_COMMMATCH;
                    }
            }

            break;


        case COMM_RQ_MAP:
            if((commSt.paramSize) != splitSize-1){
                error = ERR_PARAMETER;
            }
            else{
                    if( (commSplit[1] == COM_REV_SAFE_DIST_MSG) \
                            || (commSplit[1] == COM_REV_MAX_THREHOLD_MSG) || (commSplit[1] == COM_REV_MIN_THREHOLD_MSG)\
                            || (commSplit[1] == COM_REV_MAP_Z_UP_MARGIN) || (commSplit[1] == COM_REV_MAP_Z_DOWN_MARGIN) ){
                        params.append(commSplit.mid(1));
                    }
                    else{
                        error= ERR_COMMMATCH;
                    }
            }

            break;



        case COMM_RQ_DMAP:

            if((commSt.paramSize) != splitSize-1){
                error = ERR_PARAMETER;
            }
            else{
                    if(commSplit[1] == COM_REV_WAFER_STATUS_MSG| (commSplit[1] == COM_REV_WAFER_THICKNESS_MSG)){
                        params.append(commSplit.mid(1));
                    }
                    else{
                        error= ERR_COMMMATCH;
                    }
            }

            break;



        default :
            error = ERR_COMMMATCH;
            break;
    }
    return error;
}

int comm_version1::programRun(const QString &progName, bool ckHome){

    int error = ERR_NONE;

    if(system->getMacroSt() == MACRO_RUNNING){
        error = ERR_COMMONMOVE;
        return error;
    }
    else if(system->isError()){
        error = ERR_COMMONALARM;
        return error;
    }
    else if(!system->isServo()){
        error = ERR_COMMNONSERVO;
        return error;
    }
    else if((!system->isHome()) && ckHome){
        error = ERR_ORIPOS;
        return error;
    }
    else if(system->getMode() != TEACH_REMOTE){
        error = ERR_ROBOTMODE;
        return error;
    }

    if(progName == DEF_MACRO_AWCTEACH){
        isAWC = true;
    }
    if(progName == DEF_MACRO_MAP){
        isMapTeach = true;
    }


    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                this, SLOT(onDone(MACRO_STATUS)));

    if(nrobo->executeProgram(0, progName, 1) != 0){
        disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                   this, SLOT(onDone(MACRO_STATUS)));
        error = ERR_MACROFAIL;
        return error;
    }

    return error;
}


void comm_version1::excuteComm(){

    ST_COMM commSt;
    QStringList params;
    QStringList valNames;
    QString strForm;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;
    QString speedName;

    bool isNum = false;
    int error = ERR_NONE;
    float* fJoint;
    float* fTrans;
    float xpos = 0.0f;
    float ypos = 0.0f;
    float speed = 0.0f;
    float fIspick = 0.0f;
    int xCount = 0.0f;
    int tCount = 0.0f;
    int rCount = 0.0f;

    if(commIndex[0] != commIndex[1]){
        if(++commIndex[1] >= DEF_SIZE_COMMBUFF){
            commIndex[1] = 0;
        }

        QString command = tr("%1").arg(commLingBuffer[commIndex[1]]);

        if((error = decodeComm(command, commSt, params)) == ERR_NONE){
            if((commSt.id >= 0x1000) && (commSt.id < 0x2000) && !system->isLock()){
                error = ERR_COMMONMOVE;
            }
            else{
                if(commSt.retId == COMM_RET_DONE){
                    response(COMM_RET_ACK,params);
                }

                switch(commSt.id){
                    case COMM_MV_SON:
                        if(!system->isServo())
                        {
                            nrobo->setServoOn(true);
                        }
                        break;

                    case COMM_MV_SOFF:
                        if(system->isServo())
                        {
                            nrobo->setServoOn(false);
                        }
                        break;
                    // SB 18.11.09 INIT Command add
                    // INIT Com Routine : RESET -> SERVOON -> HOME

                    case COMM_MV_INIT:
                        system->errorReset();
                        delayInitTimer.remainTime = 3000;
                        g_iInitFlag = 1;
                        break;

                    case COMM_MV_HOME:
                        error = programRun(DEF_MACRO_HOME, false);
                        break;

                    case COMM_MV_READY:
                        error = programRun(DEF_MACRO_SAFEPOSE, false);
                        break;

                    case COMM_MV_PICK:
                        if((error = ckParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_PICK);
                        }
                        break;

                    case COMM_MV_PLACE:
                        if((error = ckParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_PLACE);
                        }
                        break;

                    case COMM_MV_EXPICK:
                        if((error = ckParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_EXPICK);
                        }
                    break;

                    case COMM_MV_EXPLACE:
                        if((error = ckParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_EXPLACE);
                        }
                    break;

                    case COMM_MV_SWAP:
                         if((error = ckParams(params)) == ERR_NONE){
                             error = programRun(DEF_MACRO_SWAP);
                         }
                    break;

                    case COMM_MV_REPICK:
                        if((error = ckParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_REPICK);
                        }
                    break;

                    case COMM_MV_REPLACE:
                        if((error = ckParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_REPLACE);
                        }
                    break;

                    case COMM_MV_GOTO:
                        if((error = ckParams(params)) == ERR_NONE){

                            valName = DEF_VAL_IS_GOTO_COMMAND;
                            value.val.f32 = 1.0f;
                            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

                            switch(g_iGotoStep){
                            case 1 :
                                error = programRun(DEF_MACRO_WAITPOS);
                                break;

                            case 2 :
                                error = programRun(DEF_MACRO_EXTEND);
                                break;



                            #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
                                (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
                                (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
                            case 3 :

                                valName = (tr(VAR_MOTION_CURRENTCMD));
                                nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
                                fIspick = value.val.f32;
                                if(fIspick != 1){
                                    error = programRun(DEF_MACRO_UP);
                                }
                                else{
                                    error = programRun(DEF_MACRO_DOWN);
                                }
                                break;

                            case 4 :

                                valName = (tr(VAR_MOTION_CURRENTCMD));
                                nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
                                fIspick = value.val.f32;
                                if(fIspick != 1){
                                    error = programRun(DEF_MACRO_UP);
                                }
                                else{
                                    error = programRun(DEF_MACRO_DOWN);
                                }
                                break;


                            case 5 :
                                error = programRun(DEF_MACRO_RETRACT);
                                break;
                            #else
                            case 3 :
                                valName = (tr(VAR_MOTION_ISPICK));
                                nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
                                fIspick = value.val.f32;
                                if(fIspick != 0){
                                    error = programRun(DEF_MACRO_UP);
                                }
                                else{
                                    error = programRun(DEF_MACRO_DOWN);
                                }
                                break;


                            case 4 :
                                error = programRun(DEF_MACRO_RETRACT);
                                break;

                            #endif
                            default :
                                error = ERR_POSMATCH;
                                break;
                            }
                        }
                        break;

                    case COMM_MV_PAUSE:
                        if(nrobo->holdProgram(0) != CN_ERR_NONE){
                            error = ERR_MACROFAIL;
                        }
                        break;

                    case COMM_MV_RESUME:
                        if(nrobo->continueProgram(0) != CN_ERR_NONE){
                            error = ERR_MACROFAIL;
                        }
                        break;

                    case COMM_MV_STOP:

                        if(coreProgStop(0) != CN_ERR_NONE){
                            error = ERR_MACROFAIL;
                        }
                        break;

                    case COMM_RQ_POS:
                        error = fnRequestPosCtrl(params);
                        break;

                    case COMM_RQ_STATUS:
                        error = encodeStatus(params);
                        break;

                    case COMM_RQ_PRESENT:
                            error = ckPresent(params);
                        break;

                    case COMM_RQ_STATION:
                            error = ckStation(params);
                        break;

                    case COMM_RQ_SPEED:

                        error = fnRequestSpdCtrl(params);
                        break;

                    case COMM_SET_HELLO:
                        break;

                    case COMM_RQ_AWC:

                        error = fnRequestAwcCtrl(params);

                        break;

                    case COMM_RQ_COUNT:

                        error = fnRequestCountCtrl(params);

                        break;

                    case COMM_RQ_LOAD:

                        error = fnRequestLoadCtrl(params);

                        break;


                    case COMM_MV_WCHECK:
                        // SB 18.10.22
                        // W_Check Station num delete
                        error = programRun(DEF_MACRO_WAFERCHECK);
                        break;

                    case COMM_SET_SPEED:
                        error = fnSetSpeedCtrl(params);

                        break;

                    case COMM_SET_WAFER:

                        error = fnSetWaferCtrl(params);

                        break;

                    case COMM_SET_EVENT:

                    error = fnSetEventCtrl(params);

                        break;

                    case COMM_SET_STATION:
                            error = changestation(params);
                            // *****************************************************************
                        break;

                    case COMM_SET_RESET:
                    if(system->isError())
                    {
                            system->errorReset();
                    }
                        break;


                    case COMM_MV_AWCCAL:
                        if((error = ckAWCParams(params)) == ERR_NONE){
                            // *****************************************************************
                            error = programRun(DEF_MACRO_AWCTEACH);
                        }
                        break;

                    case COMM_MV_ACT:

                        error = fnActCtrl(params);
                        break;


                    case COMM_MV_DPICK:
                        if((error = ckParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_DPICK);
                        }
                        break;

                    case COMM_MV_MAP:
                        if((error = ckMAPParams(params)) == ERR_NONE){
                            error = programRun(DEF_MACRO_MAP);
                        }
                        break;


                    case COMM_SET_MAP:
                        if((error = ckMAPParams(params)) == ERR_NONE){
                        }
                        break;

                    case COMM_RQ_MAP:
                        if((error = ckMAPParams(params)) == ERR_NONE){
                        }
                        break;


                    case COMM_RQ_DMAP:
                        if((error = ckMAPParams(params)) == ERR_NONE){
                        }
                        break;



                    default :
                        break;
                }

                if(error != ERR_NONE){
                    params.clear();
                    params.append(QString::number(error,10));
                    response(COMM_RET_NAK,params);
                    return;
                }

                if(commSt.retId != COMM_RET_DONE){
                    response(commSt.retId,params);
                }
            }
        }

        if(error != ERR_NONE){
            params.clear();
            params.append(QString::number(error, 10));
            response(COMM_RET_NAK, params);
            return;
        }
    }

    switch(g_iInitFlag){
        case 1 :
            if(system->isError()){
                system->errorReset();
            }
            else{
                delayInitTimer.remainTime = 1000;
                nrobo->setServoOn(true);
                g_iInitFlag = 2;
            }
        break;

        case 2 :
            if(system->isServo()){
                delayInitTimer.remainTime = 0;
                error = programRun(DEF_MACRO_HOME, false);
                g_iInitFlag = 0;
            }
            else{
                nrobo->setServoOn(true);
            }
        break;

        default :
        break;
    }
}

void comm_version1::response(int retId, QStringList params, int delay){
    ST_COMM retComm;
    int size = sizeof(arrRet) / sizeof(ST_COMM);
    QString retMsg;

    QString strForm;

    retComm.id = COMM_RET_UNDEFINED;

    if(delay > 0){
        delayedResp.id = retId;
        delayedResp.params = params;
        delayedResp.remainTime = delay;

        return;
    }
    while(size-- > 0){
        if(arrRet[size].id == retId){
            retComm = arrRet[size];
            break;
        }
    }
    if(retComm.id == COMM_RET_NONE){
        return;
    }
    if(retComm.paramSize > params.size()){
        //qDebug() << "too few ret params";
        if(retComm.id == COMM_RET_DMAP)
        {
        }
        else
        {
            return;
        }
    }


    retMsg.append(retComm.command);

    switch(retComm.id){
        case COMM_RET_ACK:
        case COMM_RET_DONE:
        case COMM_RET_NAK:
        case COMM_RET_POS:
        case COMM_RET_STATUS:
        case COMM_RET_SPEED:\
        case COMM_RET_AWC:
        case COMM_RET_STATION:
        case COMM_RET_COUNT:
        case COMM_RET_LOAD:
            for(int i=0; i<retComm.paramSize; i++){
                retMsg.append(tr(" %1").arg(params[i]));
            }
            break;

        case COMM_RET_PRESENT:
            retMsg.append(tr(" STATION %1").arg(params[0]));
            retMsg.append(tr(" ARM %1").arg(params[1]));
            retMsg.append(tr(" R %1").arg(params[2]));
            retMsg.append(tr(" Z %1").arg(params[3]));
            break;

        case COMM_RET_MAP:
            retMsg.append(params[0]);
            retMsg.append(params[1]);
            break;
        case COMM_RET_DMAP:

            retMsg.append(params[0]);
            for(int i=1; i<params.size(); i++){
                retMsg.append(params[i]);
            }
            break;

        default:
            //qDebug() << "undefined retId";
            return;
    }
    retMsg.append("\r");

    if(client != NULL){
        client->write(retMsg.toUtf8());
    }
    emit writeLog(retMsg, LOG_TX);
}

void comm_version1::onDone(const MACRO_STATUS &macroStatus){
    QStringList params;

    if(nrobo->isError()){
        disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
            this, SLOT(onDone(MACRO_STATUS)));
        params.append(QString::number(commError->crError(), 10));
        response(COMM_RET_NAK, params);
        return;
    }

    if(macroStatus == MACRO_READY){
        if(isAWC == true){
            awcCalDataSave();
            isAWC = false;
        }
        if(isMapTeach == true){
            nrobo->saveVariable();
            isMapTeach = false;
        }
            disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                this, SLOT(onDone(MACRO_STATUS)));
        response(COMM_RET_DONE, params);
    }
}

void comm_version1::onError(const bool &isError){
    if(isError){
        QStringList errMsg;

        errMsg.append(QString::number(commError->crError(), 16));

        response(COMM_RET_NAK, errMsg);
    }
}



int comm_version1::ckAWCParams(QStringList &params){

    QStringList valNames;
    QList<cn_variant> values;
    int size = params.size();

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_COMMONMOVE;
    }

    bool isNum;
    unsigned int stnNo = params[0].toUInt(&isNum);

    if(!isNum){
        return ERR_STATION;
    }

    QString valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);
    cn_variant value;

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
        return ERR_STATION;
    }

    unsigned int numSlot = value.val.f32;

    if(numSlot < 1){
        return ERR_STATION;
    }

    unsigned int slotNo = 1.0f;

    if(params[1] == "L")
    {
        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

        #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
            return ERR_HANDTYPE;
        #endif
            valName = VAL_MOTION_CURRENTARM;
            value.val.f32 = 0.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

            valName = VAR_MOTION_CURRENTDUAL;
            value.val.f32 = 0.0f;//single_arm
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
        #else
            valName = VAR_MOTION_ISLOWHAND;
            value.val.f32 = 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
        #endif
    }
    else if(params[1] == "U"){
        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
            valName = VAL_MOTION_CURRENTARM;
            value.val.f32 = 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            valName = VAR_MOTION_CURRENTDUAL;
            #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
            value.val.f32 = 1.1f;//dual_arm
            #else
            value.val.f32 = 0.0f;//single_arm
            #endif
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
        #else
            valName = VAR_MOTION_ISLOWHAND;
            value.val.f32 = 0.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
        #endif
    }
    else{
        return ERR_HANDTYPE;
    }

    if(size>2)
    {
        valName = VAR_AWCTEACH_COUNT;
        value.val.f32 = params[2].toUInt(&isNum);
        if(!isNum){
            return ERR_COMMMATCH;
        }
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        //qDebug()<<"NUM IS ABLE";
    }
    else
    {
        valName = VAR_AWCTEACH_COUNT;
        value.val.f32 = 3.0;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        //qDebug()<<"NUM IS DISABLE";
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


int comm_version1::ckMAPParams(QStringList &params){

    QStringList valNames;
    QString valName;
    cn_variant value;
    QList<cn_variant> values;
    int size = params.size();
    bool isNum;
    bool isStr;
    unsigned int stnNo;
    unsigned int slotNo = 1;
    int numIntParam ;
    float numFloatParam ;
    int numTouchedSlot ;
    QString strParam;
    QString strForm;

    int mapArm;
    int mapDual;
    int mapCmd;
    float isTeach = 0;
    float isSafe = 0;


    float fMax ;
    float fMin ;

    strForm.clear();



    if(size == 1)//RQ MAP, RQ DMAP
    {
        if(params[0] == COM_REV_SAFE_DIST_MSG){
            params.clear();
            strForm.clear();
            strForm.append(COM_REV_SPACE_MSG);
            strForm.append(COM_REV_SAFE_DIST_MSG);
            params.append(strForm);
//            params.append(" DIST");

            valName = VAR_MAP_DISTANCE_OFFSET;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }
            numFloatParam = value.val.f32;
            strForm.clear();
            strForm.sprintf("%3.2f", numFloatParam);
            strForm.insert(0,COM_REV_SPACE_MSG);
            params.append(strForm);

        }
        else if(params[0] == COM_REV_MAX_THREHOLD_MSG){
            params.clear();

            strForm.clear();
            strForm.append(COM_REV_SPACE_MSG);
            strForm.append(COM_REV_MAX_THREHOLD_MSG);
            params.append(strForm);
//            params.append(" THOLD");

            valName = VAR_MAP_WAFER_MAX_THRESHOLD;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numFloatParam = value.val.f32;
            strForm.clear();
            strForm.sprintf("%3.2f", numFloatParam);
            strForm.insert(0,COM_REV_SPACE_MSG);
            params.append(strForm);
        }
        else if(params[0] == COM_REV_MIN_THREHOLD_MSG){
            params.clear();

            strForm.clear();
            strForm.append(COM_REV_SPACE_MSG);
            strForm.append(COM_REV_MIN_THREHOLD_MSG);
            params.append(strForm);
//            params.append(" THOLD");

            valName = VAR_MAP_WAFER_MIN_THRESHOLD;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numFloatParam = value.val.f32;
            strForm.clear();
            strForm.sprintf("%3.2f", numFloatParam);
            strForm.insert(0,COM_REV_SPACE_MSG);
            params.append(strForm);
        }


        else if(params[0] == COM_REV_MAP_Z_UP_MARGIN){
            params.clear();

            strForm.clear();
            strForm.append(COM_REV_SPACE_MSG);
            strForm.append(COM_REV_MAP_Z_UP_MARGIN);
            params.append(strForm);
//            params.append(" THOLD");

            valName = VAR_MAP_Z_UP_MARGIN;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numFloatParam = value.val.f32;
            strForm.clear();
            strForm.sprintf("%3.2f", numFloatParam);
            strForm.insert(0,COM_REV_SPACE_MSG);
            params.append(strForm);
        }
        else if(params[0] == COM_REV_MAP_Z_DOWN_MARGIN){
            params.clear();

            strForm.clear();
            strForm.append(COM_REV_SPACE_MSG);
            strForm.append(COM_REV_MAP_Z_DOWN_MARGIN);
            params.append(strForm);
//            params.append(" THOLD");

            valName = VAR_MAP_Z_DOWN_MARGIN;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numFloatParam = value.val.f32;
            strForm.clear();
            strForm.sprintf("%3.2f", numFloatParam);
            strForm.insert(0,COM_REV_SPACE_MSG);
            params.append(strForm);
        }

        else if(params[0] == COM_REV_WAFER_STATUS_MSG){
            params.clear();

            valName = tr(VAR_MAP_MAPED_SLOTS);
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            numTouchedSlot = (int)(value.val.f32);

            for(int i=1; i<=numTouchedSlot; i++)
            {
                valNames.append(tr(VAR_MAP_WAFER_STATUS).arg(i));
            }
            nrobo->getVariables(valNames, values);

            strForm.append(COM_REV_SPACE_MSG);
            strForm.append(COM_REV_WAFER_STATUS_MSG);
            params.append(strForm);

            for(int i=0; i<numTouchedSlot; i++)
            {
                strForm.clear();
                strForm.sprintf("%02d",i+1);
                strForm.insert(0,COM_REV_SPACE_MSG);

                numFloatParam = values[i].val.f32;
                numIntParam = (unsigned int)(numFloatParam);
                if( (numIntParam >> 4) & 0x0001 ){
                    // crossed wafer
                    strForm.append(COM_REV_SPACE_MSG);
                    strForm.append(COM_WAFER_STATUS_THIN_MSG);
                }
                else if( (numIntParam >> 3) & 0x0001 ){
                    // crossed wafer
                    strForm.append(COM_REV_SPACE_MSG);
                    strForm.append(COM_WAFER_STATUS_CROSSED_MSG);
                }
                else if((numIntParam >> 2) & 0x0001 ){
                    // Double wafer
                    strForm.append(COM_REV_SPACE_MSG);
                    strForm.append(COM_WAFER_STATUS_DOUBLE_MSG);
                }
                else if((numIntParam >> 1) & 0x0001 ){
                    // One wafer
                    strForm.append(COM_REV_SPACE_MSG);
                    strForm.append(COM_WAFER_STATUS_ONE_MSG);
                }
                else if((numIntParam >> 0) & 0x0001 ){
                    // No wafer
                    strForm.append(COM_REV_SPACE_MSG);
                    strForm.append(COM_WAFER_STATUS_NO_MSG);
                }
                else{
                    // Unknown
                    strForm.append(COM_REV_SPACE_MSG);
                    strForm.append(COM_WAFER_STATUS_UNKNOWN_MSG);
                }

                params.append(strForm);
            }

        }
        else if(params[0] == COM_REV_WAFER_THICKNESS_MSG){

            params.clear();
            valName = tr(VAR_MAP_MAPED_SLOTS);
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }
            numTouchedSlot = (int)(value.val.f32);

            for(int i=1; i<=numTouchedSlot; i++)
            {
                valNames.append(tr(VAR_MAP_WAFER_THICKNESS).arg(i));
            }
            nrobo->getVariables(valNames, values);



            params.append(COM_REV_SPACE_MSG);
            params.append(COM_REV_WAFER_THICKNESS_MSG);
\
//            params.append(" THICK");

            for(int i=0; i<numTouchedSlot; i++)
            {
                numFloatParam = values[i].val.f32;

                strForm.clear();
                strForm.sprintf("%02d",i+1);
                strForm.insert(0,COM_REV_SPACE_MSG);
                params.append(strForm);


                strForm.clear();
                strForm.sprintf("%3.2f",numFloatParam);
                strForm.insert(0,COM_REV_SPACE_MSG);
                params.append(strForm);
            }
        }
        else
        {
            return ERR_COMMMATCH;
        }


    }
    else if(size == 2)//SET MAP
    {

        if(params[0] == COM_REV_SAFE_DIST_MSG){

            numFloatParam = params[1].toFloat(&isNum) ;

            if(!isNum){
                return ERR_COMMMATCH;
            }
            if (numFloatParam < 0)
            {
                // not safe
                return ERR_COMMMATCH;
            }

            valName = VAR_MAP_DISTANCE_OFFSET;
            value.val.f32 = numFloatParam;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);

            valName = VAR_MAP_DISTANCE_REFERENCE;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            valName = VAR_MAP_DISTANCE;
            value.val.f32 = value.val.f32 - numFloatParam;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
            nrobo->saveVariable();

        }
        else if(params[0] == COM_REV_MAX_THREHOLD_MSG){

            numFloatParam = params[1].toFloat(&isNum) ;

            if(!isNum){
                return ERR_COMMMATCH;
            }
            if( (numFloatParam < 0) || (numFloatParam > 5) )
            {
                // not good
                return ERR_VALUE;
            }


            valName = VAR_MAP_WAFER_MIN_THRESHOLD;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            fMax = numFloatParam;
            fMin = value.val.f32;

            if( fMax <= fMin ){
                return ERR_VALUE;
            }


            valName = VAR_MAP_WAFER_MAX_THRESHOLD;
            value.val.f32 = numFloatParam;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
            nrobo->saveVariable();
        }
        else if(params[0] == COM_REV_MIN_THREHOLD_MSG){

            numFloatParam = params[1].toFloat(&isNum) ;

            if(!isNum){
                return ERR_COMMMATCH;
            }
            if ((numFloatParam < 0) || (numFloatParam > 5) )
            {
                // not good
                return ERR_VALUE;
            }

            valName = VAR_MAP_WAFER_MAX_THRESHOLD;
            if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
                return ERR_COREVALUE;
            }

            fMax = value.val.f32;
            fMin = numFloatParam;

            if( fMax <= fMin ){
                return ERR_VALUE;
            }

            valName = VAR_MAP_WAFER_MIN_THRESHOLD;
            value.val.f32 = numFloatParam;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
            nrobo->saveVariable();
        }


        else if(params[0] == COM_REV_MAP_Z_UP_MARGIN){

            numFloatParam = params[1].toFloat(&isNum) ;

            if(!isNum){
                return ERR_COMMMATCH;
            }
            if( (numFloatParam < 0) || (numFloatParam > 10) )
            {
                // not good
                return ERR_VALUE;
            }


            valName = VAR_MAP_Z_UP_MARGIN;
            value.val.f32 = numFloatParam;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
            nrobo->saveVariable();
        }
        else if(params[0] == COM_REV_MAP_Z_DOWN_MARGIN){

            numFloatParam = params[1].toFloat(&isNum) ;

            if(!isNum){
                return ERR_COMMMATCH;
            }
            if( (numFloatParam < 0) || (numFloatParam > 10) )
            {
                // not good
                return ERR_VALUE;
            }


            valName = VAR_MAP_Z_DOWN_MARGIN;
            value.val.f32 = numFloatParam;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
            nrobo->saveVariable();
        }

        else
        {
            return ERR_COMMMATCH;
        }
    }
    else if(size == 3)//MAP
    {
        if(system->getMacroSt() == MACRO_RUNNING){
            return ERR_COMMONMOVE;
        }

        stnNo = params[0].toUInt(&isNum) ;

        if(!isNum){
            return ERR_COMMMATCH;
        }


        params[2].toUInt(&isNum);
        if(isNum){
            return ERR_COMMMATCH;
        }
        strParam = params[2];

        if(params[1] == COM_REV_MAP_TEACH_MSG)
        {
            if (strParam == COM_REV_ON_MSG)
            {
                isTeach = 1;
                isSafe = 1;
            }
            else
            {
                // pram err
                return ERR_COMMMATCH;
            }
        }
        else if(params[1] == COM_REV_SAFE_MSG)
        {
            if (strParam == COM_REV_ON_MSG)
            {
                isTeach = 0;
                isSafe = 1;
            }
            else if (strParam == COM_REV_OFF_MSG)
            {
                isTeach = 0;
                isSafe = 0;
            }
            else
            {
                // pram err
                return ERR_COMMMATCH;
            }
        }
        else
        {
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

int comm_version1::ckParams(QStringList params){

    QStringList valNames;
    QList<cn_variant> values;
    g_iGotoStep = 0;
    int size = params.size();
    bool ck_ok;
    float x_offset = 0.0;
    float y_offset = 0.0;

    if(size < 3){
        return ERR_PARAMETER;
    }

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_COMMONMOVE;
    }

    bool isNum;
    unsigned int stnNo = params[0].toUInt(&isNum);

    if(!isNum){
        return ERR_STATION;
    }

    QString valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);
    cn_variant value;

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value) != 0){
        return ERR_COREVALUE;
    }

    unsigned int numSlot = value.val.f32;

    if(numSlot < 1){
        return ERR_STATION;
    }

    unsigned int slotNo = params[1].toUInt(&isNum);

    if(!isNum){
        return ERR_SLOTNO;
    }

    if(numSlot < slotNo){
        return ERR_SLOTNO;
    }

    if(params[2] == "L")
    {
        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
        #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
            return ERR_HANDTYPE;
        #endif
            valName = VAR_MOTION_CURRENTDUAL;
            value.val.f32 = 0.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            valName = VAL_MOTION_CURRENTARM;
            value.val.f32 = 0.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
        #else
            valName = VAR_MOTION_ISLOWHAND;
            value.val.f32 = 1.0f;
        #endif

    }
    else if(params[2] == "U")
    {
        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
            valName = VAR_MOTION_CURRENTDUAL;

        #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
            value.val.f32 = 1.0f;
        #else
            value.val.f32 = 0.0f;
        #endif
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            valName = VAL_MOTION_CURRENTARM;
            value.val.f32 = 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
        #else
            valName = VAR_MOTION_ISLOWHAND;
            value.val.f32 = 0.0f;
        #endif
    }
    else if(params[2] == "D")
    {
        #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
            (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
            (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

        #if ((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) && (ROBOT_IS_SINGLE_UPPER_HAND == 1))
            return ERR_HANDTYPE;
        #endif

            valName = VAR_MOTION_CURRENTDUAL;
            value.val.f32 = 1.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            valName = VAL_MOTION_CURRENTARM;
            value.val.f32 = 0.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
        #else
            return ERR_HANDTYPE;
        #endif
    }
    else
    {
        return ERR_HANDTYPE;
    }


    if(size == 4){//GOTO
        bool isPick;

        if(params[3].length() < 2){
            return ERR_POSMATCH;
        }
        else if(params[3].startsWith('G')){
            isPick = true;
        }
        else if(params[3].startsWith('P')){
            isPick = false;
        }
        else{
            return ERR_POSMATCH;
        }

        g_iGotoStep = params[3].mid(1).toUInt(&isNum);
        //qDebug()<<g_iGotoStep;
        if(!isNum){
            return ERR_POSMATCH;
        }

    #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
        (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
        (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
        valNames.append(VAR_MOTION_CURRENTCMD);
        value.type = CNVAR_FLOAT;

        if(isPick){
            value.val.f32 = 0;
        }
        else{
            value.val.f32 = 1;
        }
    #else
        valNames.append(VAR_MOTION_ISPICK);
        value.type = CNVAR_FLOAT;

        if(isPick){
            value.val.f32 = 1;
        }
        else{
            value.val.f32 = 0;
        }


    #endif\


        values.append(value);
    }

    if(size == 5){//DPICK

        x_offset = params[3].toFloat(&ck_ok)/1000;

        if(ck_ok)
        {
            if( (x_offset > 5.000) || (x_offset < -5.000))
            {
                return ERR_VALUE;
            }
            valNames.append(DEF_VAL_DELTA_PICK_X_OFFSET);
            value.type = CNVAR_FLOAT;
            value.val.f32 = x_offset;
            values.append(value);
        }
        else
        {
            return ERR_VALUE;
        }

        y_offset = params[4].toFloat(&ck_ok)/1000;

        if(ck_ok)
        {
            if( (y_offset > 5.000) || (y_offset < -5.000))
            {
                return ERR_VALUE;
            }
            valNames.append(DEF_VAL_DELTA_PICK_Y_OFFSET);
            value.type = CNVAR_FLOAT;
            value.val.f32 = y_offset;
            values.append(value);
        }
        else
        {
            return ERR_VALUE;
        }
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

int comm_version1::ckPresent(QStringList &params){

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

//    step_none = 0
//    step_safe_pose = 1
//    step_wait_pose = 2
//    step_extend = 3
//    step_up = 4
//    step_down = 5
//    step_retract = 6
//    step_teach_pose = 7

//    pick = 0
//    place = 1


//    enum MOTION_STEP{
//        STEP_NONE,
//        STEP_SAFEPOSE,
//        STEP_WAITPOSE,
//        STEP_EXTEND,
//        STEP_UP,
//        STEP_DOWN,
//        STEP_RETRACT,
//        STEP_TEACHPOSE,
//    };

    int curStep;
    int curArm;
    int curCmdArm;
    int curCmd;
    int curStn;
    int curDualArm;
    QList<cn_variant> values;
    QString armType = params[0];
    QStringList valNames;
    QString strForm;

//    unsigned long  usStatus = 0;

    if( (armType == "L") ){
        curCmdArm = LOW_ARM;//LOW ARM
    }
    else if( (armType == "U") ){
        curCmdArm = UPPER_ARM;//Upper ARM
    }
    else{
        return ERR_COMMMATCH;
    }

    params.clear();

    valNames.append(VAR_MOTION_CURSTEP);//VAR_MOTION_PROGSTEP
    valNames.append(VAR_STNPARAM_STNNO);
    valNames.append(VAR_MOTION_CURRENTCMD);//VAR_MOTION_CURRENTCMD
    valNames.append(VAL_MOTION_CURRENTARM);//VAL_MOTION_CURRENTARM
    valNames.append(VAR_MOTION_CURRENTDUAL);

    nrobo->getVariables(valNames,values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    // RQ Present Packet PRESENT STATION [Stn] ARM[Arm] R [EX/RE] Z[UP/DOWN]

//    curStep = (int)values[0].val.f32;

    curStep = (int)values[0].val.f32;
    curStn = (int)values[1].val.f32;
    curCmd = (int)values[2].val.f32;
    curArm = (int)values[3].val.f32;
    curDualArm = (int)values[4].val.f32;

    if((curStep != STEP_NONE) && (system->isHome()) && ((curArm == curCmdArm) || curDualArm == DUAL_ARM) ){

        // RQ Present Station Num
        strForm.sprintf("%d", curStn);
        params.append(strForm);

        // RQ Present Arm
        params.append(armType);

        // RQ Present Arm State ( EX / RE )
        if( (curStep == STEP_SAFEPOSE) || (curStep == STEP_WAITPOSE) || (curStep == STEP_RETRACT) ){
            params.append("RE");
        }
        else if((curStep == STEP_EXTEND) || (curStep == STEP_UP) || (curStep == STEP_DOWN) || (curStep == STEP_TEACHPOSE) ){
            params.append("EX");
        }
        else
        {
            params.append("0");
        }

        // RQ Present Z Axis State ( Up / Down )
        if(curCmd == PICK_MOTION){
            if( (curStep == STEP_WAITPOSE) || (curStep == STEP_EXTEND) || (curStep == STEP_DOWN)){
                params.append("DOWN");
            }
            else if( (curStep == STEP_RETRACT) || (curStep == STEP_UP)){
                params.append("UP");
            }
            else
            {
                params.append("0");
            }
        }
        else if(curCmd == PLACE_MOTION){
            if( (curStep == STEP_WAITPOSE) || (curStep == STEP_EXTEND) || (curStep == STEP_UP)){
                params.append("UP");
            }
            else if( (curStep == STEP_RETRACT) || (curStep == STEP_DOWN)){
                params.append("DOWN");
            }
            else
            {
                params.append("0");
            }
        }
        else{
            params.append("0");
        }
    }
    else{
        params.append("0");
        params.append(armType);
        params.append("0");
        params.append("0");
    }

    return ERR_NONE;
#else

    int curStep;
    QString strForm;
    QStringList valNames;
    QList<cn_variant> values;
    QString armType = params[0];

    if((params[0] != "L") && (params[0] != "U")){
        return ERR_COMMMATCH;
    }
    params.clear();

    valNames.append(VAR_MOTION_CURSTEP);
    valNames.append(VAR_STNPARAM_STNNO);
    valNames.append(VAR_MOTION_SLOTNUM);
    valNames.append(VAR_MOTION_ISPICK);

    nrobo->getVariables(valNames, values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    curStep = (int)values[0].val.f32;

    // 18. 10.22
    // RQ Presnet Fixed
    // RQ Present Packet PRESENT STATION [Stn] ARM[Arm] R [EX/RE] Z[UP/DOWN]

    if((curStep != 0) && system->isHome()){
        // RQ Present Station Num
        strForm.sprintf("%d", (int)values[1].val.f32);
        params.append(strForm);

        // RQ Present Arm
        params.append(armType);

        // RQ Present Arm State ( EX / RE )
        if((curStep < 3) || (curStep > 4)){
            params.append("RE");
        }
        else{
            params.append("EX");
        }

        // RQ Present Z Axis State ( Up / Down )
        if((int)values[3].val.f32 == 1){
            if(curStep < 4){
                params.append("DOWN");
            }
            else{
                params.append("UP");
            }
        }
        else if((int)values[2].val.f32 == 0){
            if(curStep < 4){
                params.append("UP");
            }
            else{
                params.append("DOWN");
            }
        }
        else{
            params.append("0");
        }
    }
    else{
        params.append("0");
        params.append("0");
        params.append("0");
        params.append("0");
    }

    return ERR_NONE;
#endif
}

int comm_version1::changestation(QStringList params)
{
    int stnNo;
    float comval;
    float comParam[4];//Coordinate data

    bool isNum;
    QString valName;
    cn_variant value;
    int paramSize = params.size();

    if(paramSize < 2 ){
        return ERR_PARAMETER;
    }
    //qDebug()<<"params size"<<paramSize;

    stnNo = params[0].toUInt(&isNum);

    if((!isNum) || (stnNo > DEF_MAX_NUM_STATION) || (stnNo < 1)){
        return ERR_STATION;
    }
    //qDebug()<<"params"<<params;

    if(map[params[1]] == REV_MSG_POS){

        if(paramSize != 7){//1(num_station) + 1(POS) + 1(L or U) + 4(Coordinate data X,Y,Z,T)
            return ERR_PARAMETER;
        }

        for(int i= 0; i<( sizeof(comParam)/ sizeof(float)); i++){
            comParam[i] = params[i+3].toFloat(&isNum);
            if(!isNum){
                return ERR_COMMMATCH;
            }
        }//Coordinate data

        if(params[2] == "L"){
            valName = (tr(VAR_STNPARAM_LOCA1).arg(stnNo));
        }
        else if(params[2] == "U"){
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

    }
    else if(map[params[1]] == REV_MSG_UP){
        if(paramSize != 3){
            return ERR_PARAMETER;
        }

        comval = params[2].toFloat(&isNum);

        if(!isNum){
        return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(map[params[1]] == REV_MSG_DOWN){
        if(paramSize != 3){
            return ERR_PARAMETER;
        }
        comval = params[2].toFloat(&isNum);
        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    }
    else if(map[params[1]] == REV_MSG_SLOT){
        if(paramSize != 3){
            return ERR_PARAMETER;
        }
        comval = params[2].toFloat(&isNum);
        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(map[params[1]] == REV_MSG_PITCH){
        if(paramSize != 3){
            return ERR_PARAMETER;
        }
        comval = params[2].toFloat(&isNum);
        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(map[params[1]] == REV_MSG_SPEED){
        if(paramSize != 3){
            return ERR_PARAMETER;
        }
        comval = params[2].toFloat(&isNum);
        if(!isNum){
            return ERR_COMMMATCH;
        }

        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        value.val.f32 = comval;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(map[params[1]] == REV_MSG_AWC){
        if(paramSize != 3){
            return ERR_PARAMETER;
        }
        if(params[2] == "ON"){
            comval = 1.0;
            valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            }
        else if(params[2] == "OFF"){
            comval = 0.0;
            valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
            }
        else{
            return ERR_COMMMATCH;
        }
    }
    // SB 2018.10.08
    // add AWC Limit Min, Max Change Command add
    else if(map[params[1]] == REV_MSG_LIMIT){
        if(paramSize != 4){
            return ERR_PARAMETER;
        }

        if(params[2] == "MAXX")
        {
            comval = params[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(params[2] =="MAXY")
        {
            comval = params[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(params[2] =="MINX")
        {
            comval = params[3].toFloat(&isNum);
            if(!isNum)
            {
                return ERR_COMMMATCH;
            }
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
            value.val.f32 = comval;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
        }
        else if(params[2] =="MINY")
        {
            comval = params[3].toFloat(&isNum);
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
//    else if(map[params[1]] == "WAFER"){
//        return ERR_NONE;
//    }

//    else if(params[1] == "EDGE"){
//        return ERR_NONE;
//    }
    else{
        return ERR_PARAMETER;
    }

    valName = VAR_STNPARAM_STATION_SAVE_FLAG;
    value.val.f32 = 1.0;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

    valName = VAR_STNPARAM_STATION_NUMBER_BG;
    value.val.f32 = stnNo;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

    nrobo->saveVariable();

    stninfo->readStnParam(stnNo);
    stninfo->RefreshData();

    return ERR_NONE;
}

int comm_version1::ckStation(QStringList &params)
{
    int stnNo;
    float xAixs;
    float yAxis;
    float zAxis;
    float tAxis;
    float upOffset;
    float downOffset;
    float CheckValue;
    bool isNum;
    int paramSize = params.size();

    QString strForm;
    QString valName;
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    stnNo = params[0].toInt(&isNum);

    //qDebug() << "paramSize" << paramSize;

    if((!isNum) || (stnNo > DEF_MAX_NUM_STATION) || (stnNo < 1)){
        return ERR_STATION;
    }

    //qDebug() << "params" << params;
    // SB 18.10.22
    // Vactra2.0 RQ STATION POS L, U Add
    // POS L = LOW ARM Station Teaching Data, POS U = Upper Arm Station Teaching Data

    if(map[params[1]] == REV_MSG_POS)
    {
        if(paramSize != 3){
            return ERR_PARAMETER;
        }

        if(params[2] == "L"){
            valName = (tr(VAR_STNPARAM_LOCA1).arg(stnNo));
        }
        else if(params[2] == "U"){
            valName = (tr(VAR_STNPARAM_LOCA2).arg(stnNo));
        }
        else{
            return ERR_COMMMATCH;
        }

        nrobo->getVariableData(CN_ROBOT_VARIABLE_TRANS,valName,&value);

        xAixs = value.val.trans.p[0];
        yAxis = value.val.trans.p[1];
        zAxis = value.val.trans.p[2];
        tAxis = value.val.trans.eu[0];

        nrobo->getVariables(valNames, values);

        strForm.sprintf("%d X %.3f Y %.3f Z %.3f T %.3f",stnNo,xAixs,yAxis,zAxis,tAxis);

    }

    else if(map[params[1]] == REV_MSG_UP)
    {
        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d UP %.3f",stnNo,CheckValue);
    }

    else if(map[params[1]] == REV_MSG_DOWN)
    {
        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d DOWN %.3f",stnNo,CheckValue);
    }

    else if(map[params[1]] == REV_MSG_SLOT)
    {
        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SLOT %.3f",stnNo,CheckValue);
    }

    else if(map[params[1]] == REV_MSG_PITCH)
    {
        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d PITCH %.3f",stnNo,CheckValue);
    }

    else if(map[params[1]] == REV_MSG_SPEED){
        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SPEED %.3f",stnNo,CheckValue);
    }

    else if(map[params[1]] == REV_MSG_AWC){
        valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        if(CheckValue > 0)
        {
            strForm.sprintf("%d AWC ON",stnNo);
        }
        else
        {
            strForm.sprintf("%d AWC OFF",stnNo);
        }
    }



    // SB 2018.11.12
    // add AWC Limit Min, Max Change Command add
    else if(map[params[1]] == REV_MSG_LIMIT)
    {
        if(paramSize != 3){
            return ERR_PARAMETER;
        }

        if(params[2] == "MAXX")
        {
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MAXX %.3f",stnNo,CheckValue);
        }
        else if(params[2] == "MAXY")
        {
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MAXY %.3f",stnNo,CheckValue);
        }
        else if(params[2] == "MINX")
        {
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MINX %.3f",stnNo,CheckValue);
        }
        else if(params[2] == "MINY")
        {
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MINY %.3f",stnNo,CheckValue);
        }
        else{
            return ERR_COMMMATCH;
        }
    }
//    else if((params[1] == "WAFER") || (params[1] == "EDGE")){
//        return ERR_COMMMATCH;
//    }
    else{
        return ERR_COMMMATCH;
    }

    params.clear();
    params.append(strForm);
    return ERR_NONE;
}

int comm_version1::encodeStatus(QStringList &params){
    QString status;
    QString valName;
    cn_variant value;

    // error state 4 characters
    if(system->isError()){
        status.sprintf("%04x", commError->crError());
    }
    else{
        status.sprintf("%04x", 0);
    }


    #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)

//  it is not Done...

    valName = "b_sen_l_grip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){
        status.append("1");
    }
    else{
        status.append("0");
    }

    valName = "b_sen_l_ungrip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){
        status.append("1");
    }
    else{
        status.append("0");
    }

    valName = "b_sen_u_grip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){
        status.append("1");
    }
    else{
        status.append("0");
    }

    valName = "b_sen_u_ungrip";
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 != 0){
        status.append("1");
    }
    else{
        status.append("0");
    }
    #elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

        valName = DEF_VAR_IS_LOWWAFER;
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        status.append("0");
        if(value.val.f32 != 0){
            status.append("1");
        }
        else{
            status.append("0");
        }



        valName = DEF_VAR_IS_UPWAFER;
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        status.append("0");
        if(value.val.f32 != 0){
            status.append("1");
        }
        else{
            status.append("0");
        }





    #else




    // hand wafer detect status
    valName = DEF_VAR_IS_LOWWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 > 0){
        status.append("1");
    }
    else{
        status.append("0");
    }

    valName = DEF_VAR_IS_UPWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    if(value.val.f32 > 0){
        status.append("1");
    }
    else{
        status.append("0");
    }
    status.append("00");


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

    params.clear();
    params.append(status);

    return ERR_NONE;
}

void comm_version1::awcCalDataSave()
{

    dlg_messagebox msg;
    cn_variant value;
    QString valName;
    QStringList valNames;
    QList<cn_variant> values;
    int curMasterArm;
    int stnNo;

    float awc_avr_data[8];

    valName = VAR_STNPARAM_STNNO;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value);
    stnNo = value.val.f32;

    valNames.append(tr("awc_ext_atob_avr"));
    valNames.append(tr("awc_ext_ctod_avr"));
    valNames.append(tr("awc_ext_aplusb_avr"));
    valNames.append(tr("awc_ext_cplusd_avr"));
    valNames.append(tr("awc_ret_atob_avr"));
    valNames.append(tr("awc_ret_ctod_avr"));
    valNames.append(tr("awc_ret_aplusb_avr"));
    valNames.append(tr("awc_ret_cplusd_avr"));
    valNames.append(VAL_MOTION_CURRENTARM);

    nrobo->getVariables(valNames, values);

//    if(values.size() < valNames.size()){
//        msg.msgInfo(MSG_FORBID, "SAVE FAIL", "Save failed..\nProgram error");
//        msg.exec();
//        return;
//    }

//    foreach(cn_variant val, values){
//        if(val.type == CNVAR_NONE){
//            msg.msgInfo(MSG_FORBID, "SAVE FAIL", "Save failed..\nProgram error");
//            msg.exec();
//            return;
//        }
//    }


    awc_avr_data[0] = values[0].val.f32;
    awc_avr_data[1] = values[1].val.f32;
    awc_avr_data[2] = values[2].val.f32;
    awc_avr_data[3] = values[3].val.f32;
    awc_avr_data[4] = values[4].val.f32;
    awc_avr_data[5] = values[5].val.f32;
    awc_avr_data[6] = values[6].val.f32;
    awc_avr_data[7] = values[7].val.f32;

    curMasterArm = (int)values[8].val.f32;

    valNames.clear();
    values.clear();

    if(curMasterArm < 1){
        valNames.append(tr(VAR_AWC_DS_EXT_DIS_ATOB_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[0];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_DIS_CTOD_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[1];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_ANB_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[2];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_CND_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[3];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_ATOB_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[4];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_CTOD_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[5];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_ANB_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[6];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_CND_LOW).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[7];
        values.append(value);
    }
    else{
        valNames.append(tr(VAR_AWC_DS_EXT_DIS_ATOB_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[0];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_DIS_CTOD_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[1];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_ANB_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[2];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_CND_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[3];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_ATOB_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[4];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_CTOD_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[5];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_ANB_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[6];
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_CND_UP).arg(stnNo));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc_avr_data[7];
        values.append(value);
    }

    nrobo->setVariables(valNames, values);

//    foreach(cn_variant val, values){
//        if(val.type == CNVAR_NONE){
//            msg.msgInfo(MSG_FORBID, "SAVE FAIL", "Save failed..\nProgram error");
//            msg.exec();
//            return;
//        }
//    }

    nrobo->saveVariable();

//    msg.msgInfo(MSG_INFORM,"complete","Save Complete!");
//    msg.exec();
}

void comm_version1::delayExecuter(){
    int servoError = 1042;
    if(watchdog.remainTime > 0){
        if(--watchdog.remainTime == 0){
            serverError(SE_WATCHDOG);
        }
    }

    if(delayedResp.remainTime > 0){
        if(--delayedResp.remainTime == 0){
            response(delayedResp.id, delayedResp.params);
        }
    }

    if(delayInitTimer.remainTime > 0){
        if(--delayInitTimer.remainTime == 0){
            g_iInitFlag = 0;
//            delayInitTimer.params.insert(0, "_ERR");
            delayInitTimer.params.insert(1, QString::number(servoError));
            response(COMM_RET_NAK,delayInitTimer.params);
        }
    }
}

void comm_version1::setWatchdogTime(int mSec){
    watchdog.waitTime = mSec;
}

void comm_version1::serverError(const SERVER_ERR &errCode){

    switch(errCode){
        case SE_WATCHDOG:
            watchdog.remainTime = -1;
            //qDebug() << "watchdog timeout";
            break;

        case SE_ILLEGAL_COMM:
            //qDebug() << "illegal command";
            break;
        default :
            //qDebug() << "undefined code" << errCode;
            return;
    }

    QStringList params;

    params.append(QString::number(ERR_CORESYSTEM));

    response(COMM_RET_NAK, params);

    client->disconnectFromHost();
    client = NULL;

    commBuffer.clear();
}

bool comm_version1::isPanel(){
    QString valName = DEF_VAL_IS_PANEL;
    cn_variant value;

    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    return (value.val.f32 == 1.0) || isVacOn();
}

bool comm_version1::isVacOn(){
    QString valName = DEF_VAL_VAC_STATE;
    cn_variant value;

    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

    return value.val.f32 > 0;
}

int comm_version1::ckArmMode(QString param){
    bool isNum;
    int armMode = param.toInt(&isNum);

    if(!isNum){
        return -1;
    }

    return armMode;
}



int comm_version1::fnRequestStationCtrl(QStringList &params)
{
    int error = ERR_NONE;




    return error;

}

int comm_version1::fnRequsetPresent(QStringList &params)
{
    int error = ERR_NONE;




    return error;

}

int comm_version1::fnSetAwcCal(QStringList &params)
{
    int error = ERR_NONE;




    return error;

}

int comm_version1::fnRequestPosCtrl(QStringList &params)
{

    float* fTrans;
    float* fCurJoint;
    QString strForm;
    int error = ERR_NONE;

    params.clear();

    #if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
        (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
        (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

        fTrans = nrobo->getCurTrans();

        strForm.sprintf("X %.3f", fTrans[0]);
        params.append(strForm);
        strForm.sprintf("Y %.3f", fTrans[1]);
        params.append(strForm);
        strForm.sprintf("Z %.3f", fTrans[2]);
        params.append(strForm);
        strForm.sprintf("T %.3f", fTrans[3]);
        params.append(strForm);

    #else
        fJoint = nrobo->getCurJoint();

        strForm.sprintf("Z %.3f", fJoint[0]);
        params.append(strForm);
        strForm.sprintf("T %.3f", fJoint[1]);
        params.append(strForm);
        strForm.sprintf("L %.3f", fJoint[2]);
        params.append(strForm);
        strForm.sprintf("U %.3f", fJoint[3]);
        params.append(strForm);
    #endif
        return error;
}

int comm_version1::fnRequestSpdCtrl(QStringList &params)
{


    QString speedName;
    float speed = 0.0f;
    int error = ERR_NONE;

    params.clear();


#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

    speed = nrobo->getOverrideSpeed();


    if(speed == (float)DEF_ROBOT_SPEED_LOW)
    {
        speedName = "L";
    }
    else if(speed == (float)DEF_ROBOT_SPEED_MID)
    {
        speedName = "M";
    }
    else if(speed == (float)DEF_ROBOT_SPEED_HIGH)
    {
        speedName = "H";
    }
    else
    {
        speedName = QString::number(speed);
    }
    params.append(speedName);

#else
    params.clear();
    speed = nrobo->getOverrideSpeed();
    params.append(QString::number(speed));

#endif

    return error;

}

int comm_version1::fnRequestAwcCtrl(QStringList &params)
{
    QStringList valNames;
    QList<cn_variant> values;
    QString strForm;
    int error = ERR_NONE;

    float xpos = 0.0f;
    float ypos = 0.0f;

    params.clear();

    valNames.append(DEF_VAR_AWCXPOS);
    valNames.append(DEF_VAR_AWCYPOS);

    if(nrobo->getVariables(valNames, values)!= ERR_NONE)
    {
        error = ERR_COREVALUE;
    }

    xpos = values[0].val.f32;
    ypos = values[1].val.f32;

    strForm.sprintf("X %.4f", xpos);
    params.append(strForm);
    strForm.sprintf("Y %.4f", ypos);
    params.append(strForm);

    return error;
}

int comm_version1::fnRequestLoadCtrl(QStringList &params)
{
    QString strForm;

    int error = ERR_NONE;

    params.clear();

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
    //int axisNo = 5;//system->getNumAxis();
    for(int i=0; i<5; i++){
        strForm.sprintf("J%d %.1f",(int)i,(float)(sdoMonitor->g_saLoad[i])*0.1);
        params.append(strForm);
    }
#else

    strForm.sprintf("Z %.1f",(float)(sdoMonitor->g_saLoad[0])*0.1/1.5);
    params.append(strForm);
    strForm.sprintf("T %.1f",(float)(sdoMonitor->g_saLoad[1])*0.1/1.5);
    params.append(strForm);
    strForm.sprintf("L %.1f",(float)(sdoMonitor->g_saLoad[2])*0.1/1.5);
    params.append(strForm);
    strForm.sprintf("U %.1f",(float)(sdoMonitor->g_saLoad[3])*0.1/1.5);
    params.append(strForm);

#endif

    return error;
}

int comm_version1::fnRequestCountCtrl(QStringList &params)
{

    QStringList valNames;
    QList<cn_variant> values;
    QString strForm;


    params.clear();

    int iXcount = 0;
    int iTcount = 0;
    int iRcount = 0;
    int error = ERR_NONE;

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)


    error = ERR_COMMMATCH;

#else

    valNames.append(DEF_VAL_ZAXISCOUNT);
    valNames.append(DEF_VAL_TAXISCOUNT);
    valNames.append(DEF_VAL_RAXISCOUNT);

    if(nrobo->getVariables(valNames,values)!= ERR_NOERROR)
    {
        error = ERR_COREVALUE;
    }

    xCount = (int)values[0].val.f32;
    tCount = (int)values[1].val.f32;
    rCount = (int)values[2].val.f32;

    strForm.sprintf("Z %d",xCount);
    params.append(strForm);
    strForm.sprintf("T %d",tCount);
    params.append(strForm);
    strForm.sprintf("R %d",rCount);
    params.append(strForm);

#endif

<<<<<<< HEAD

//    msg.msgInfo(MSG_INFORM,"complete","Save Complete!");
//    msg.exec();
=======
    return error;
>>>>>>> cd09a3afc0bfc3075b54a2437c38ce5b4f286f38
}

int comm_version1::fnSetSpeedCtrl(QStringList &params)
{
    float speed = 0.0f;
    bool isNum = false;
    int error = ERR_NONE;
    int paramsize = params.size();
    QString speedName;


#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)

    speedName = params[0];

    if(speedName == "L")
    {
        speed = DEF_ROBOT_SPEED_LOW;
    }
    else if(speedName == "M")
    {
        speed = DEF_ROBOT_SPEED_MID;
    }
    else if(speedName == "H")
    {
        speed = DEF_ROBOT_SPEED_HIGH;
    }
    else
    {
        error = ERR_PARAMETER;
        return error;
    }

    if(coreSetSpeed(speed) != CN_ERR_NONE){
        error = ERR_MACROFAIL;
        return error;
    }

#else


    speed = params[0].toFloat(&isNum);
    if(!isNum){
        error = ERR_PARAMETER;
        return error;
    }

    if(coreSetSpeed(speed) != CN_ERR_NONE){
        error = ERR_MACROFAIL;
        return error;
    }


#endif
    return error;
}

int comm_version1::fnSetEventCtrl(QStringList &params)
{
    int error = ERR_NONE;
    int paramsize = params.size();

    if(paramsize < 1)
    {
        return ERR_SIZE;
    }

    if(params[0] == COM_REV_ON_MSG){
        connect(system, SIGNAL(errorStChanged(bool)),
        this, SLOT(onError(bool)));
        isAutoResponse = true;
    }
    else if(params[0] == COM_REV_OFF_MSG){
        isAutoResponse = false;
        disconnect(system, SIGNAL(errorStChanged(bool)),
        this, SLOT(onError(bool)));
    }
    else{
        error = ERR_PARAMETER;
    }

    return error;
}

int comm_version1::fnChangeStation(QStringList &params)
{

    int error = ERR_NONE;





    return error;
}

int comm_version1::fnSetWaferCtrl(QStringList &params)
{
    QString valName;
    cn_variant value;
    int error = ERR_NONE;
    int paramsize = params.size();

    if(params[0] == "L")
    {
        if(params[1] == "ON")
        {
            valName = DEF_VAR_IS_LOWWAFER;
            value.val.f32 = 1.0f;
            if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true)!=ERR_NONE)
            {
                return ERR_COREVALUE;
            }
        }
        else if(params[1] == "OFF")
        {
            valName = DEF_VAR_IS_LOWWAFER;
            value.val.f32 = 0.0f;
            if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true)!=ERR_NONE)
            {
                return ERR_COREVALUE;
            }
        }
        else
        {
            error = ERR_PARAMETER;
        }
    }
    else if(params[0] == "U")
    {
        if(params[1] == "ON")
        {
            valName = DEF_VAR_IS_UPWAFER;
            value.val.f32 = 1.0f;
            if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true)!=ERR_NONE)
            {
                return ERR_COREVALUE;
            }
        }
        else if(params[1] == "OFF")
        {
            valName = DEF_VAR_IS_UPWAFER;
            value.val.f32 = 0.0f;
            if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true)!=ERR_NONE)
            {
                return ERR_COREVALUE;
            }
        }
        else
        {
            error = ERR_PARAMETER;
        }
    }
    else
    {
        error = ERR_PARAMETER;
    }

    return error;
}

int comm_version1::fnSetGotoMotion(QStringList &params)
{
    int error = ERR_NONE;





    return error;
}

int comm_version1::fnActCtrl(QStringList &params)
{
    QString valName;
    cn_variant value;
    int error = ERR_NONE;


    if(params[1] == "L")
    {
        valName = "cur_ck_grip_arm";
        value.val.f32 = 0.0f;
    }
    else if(params[1] == "U")
    {
        valName = "cur_ck_grip_arm";
        value.val.f32 = 1.0f;
    }
    else if(params[1] == "D")
    {
        valName = "cur_ck_grip_dual";
        value.val.f32 = 1.0f;
    }
    else
    {
        error = ERR_PARAMETER;
        return error;
    }

    if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true)!=ERR_NONE)
    {
        return ERR_COREVALUE;
    }

    valName = "grip_ck_mode";
    value.val.f32 = 0.0f;//no_check
    if(nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true)!=ERR_NONE)
    {
        return ERR_COREVALUE;
    }

    if(params[0] == "ON")
    {
        error = programRun("grip");
        return error;
    }
    else if(params[0] == "OFF")
    {
        error = programRun("ungrip");
        return error;
    }
    else
    {
        error = ERR_PARAMETER;
        return error;
    }


    return error;
}

