#include "comm_version2.h"
#include <QTimer>

ST_COMM comm_version2::nullComm = {COMM_NULL, "", 0, COMM_RET_NONE};

ST_COMM comm_version2::arrComm[] = {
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
    {COMM_MV_INIT,          "INIT",         0,  COMM_RET_DONE       },
    {COMM_MV_PAUSE,         "PAUSE",        0,  COMM_RET_ACK        },
    {COMM_MV_RESUME,        "RESUME",       0,  COMM_RET_ACK        },
    {COMM_MV_STOP,          "STOP",         0,  COMM_RET_ACK        },
    {COMM_MV_WCHECK,        "WCHECK",       1,  COMM_RET_DONE       },
    {COMM_RQ_POS,           "RQ POS",       0,  COMM_RET_POS        },
    {COMM_RQ_STATUS,        "RQ STATUS",    0,  COMM_RET_STATUS     },
    {COMM_RQ_PRESENT,       "RQ PRESENT",   1,  COMM_RET_PRESENT    },
    {COMM_RQ_SPEED,         "RQ SPEED",     0,  COMM_RET_SPEED      },
    {COMM_RQ_STATION,       "RQ STATION",   3,  COMM_RET_STATION    },
    {COMM_RQ_AWC,           "RQ AWC",       0,  COMM_RET_AWC        },
    {COMM_SET_HELLO,        "HELLO",        0,  COMM_RET_ACK        },
    {COMM_SET_SPEED,        "SET SPEED",    1,  COMM_RET_ACK        },
    {COMM_SET_EVENT,        "EVENT",        1,  COMM_RET_ACK        },
    {COMM_SET_RESET,        "RESET",        0,  COMM_RET_ACK        },
    {COMM_SET_STATION,      "SET STATION",  2,  COMM_RET_ACK        },
    {COMM_SET_WAFER,        "SET WAFER",    2,  COMM_RET_ACK        },
    {COMM_RQ_LOAD,          "RQ LOAD",      0,  COMM_RET_LOAD       },
    {COMM_RQ_COUNT,         "RQ COUNT",     0,  COMM_RET_COUNT      },
    {COMM_MV_AWCCAL,        "AWCCAL",       3,  COMM_RET_DONE       },
    {COMM_SET_CONNECT,      "CONNECT",      0,  COMM_RET_ACK        }
};

ST_COMM comm_version2::arrRet[] = {
    {COMM_RET_ACK,          "ACK",          0,  COMM_RET_NONE       },
    {COMM_RET_DONE,         "DONE",         0,  COMM_RET_NONE       },
    {COMM_RET_NAK,          "_ERR",         1,  COMM_RET_NONE       },
    {COMM_RET_POS,          "POS",          4,  COMM_RET_NONE       },
    {COMM_RET_STATUS,       "STATUS",       1,  COMM_RET_NONE       },
    {COMM_RET_PRESENT,      "PRESENT",      4,  COMM_RET_NONE       },
    {COMM_RET_SPEED,        "SPEED",        1,  COMM_RET_NONE       },
    {COMM_RET_STATION,      "STATION",      1,  COMM_RET_NONE       },
    {COMM_RET_AWC,          "AWC",          2,  COMM_RET_NONE       },
    {COMM_RET_LOAD,         "LOAD",         4,  COMM_RET_NONE       },
    {COMM_RET_COUNT,        "COUNT",        3,  COMM_RET_NONE       }
};

ECATreadThread* ECATreadThread::instance = NULL;

ECATreadThread* ECATreadThread::getInstance(){
    if(instance == NULL){
        instance = new ECATreadThread();
    }
    return instance;
}

comm_version2* comm_version2::instance = NULL;

comm_version2* comm_version2::getInstance(){
    if(instance == NULL){
        instance = new comm_version2();
    }
    return instance;
}

comm_version2::comm_version2(QObject *parent){
    setParent(parent);
    pECATThread = ECATreadThread::getInstance();
    system = SystemStatus::getInstance();
    stninfo  = job_test_station::getInstance();
    sdoMonitor = SDOreadThread::getInstance();
    commError = comm_errorcode_msg::getInstance();

    readFlag = 0;
    readIndex = 0;
    isAWC = false;
    isConnect = false;
    isAutoResponse = false;
    commEnable= false;

    commIndex[0] = 0;
    commIndex[1] = 0;

    delayInitTimer.remainTime = -1;

    g_iGotoStep = 0;
    g_iInitFlag = 0;

    memset(prevDataBuffer,0x00,sizeof(char)*COMMAND_PACKET_SIZE);
    QTimer* delayTimer = new QTimer(this);

    pECATThread->moveToThread(&thReadThread);
    connect(&thReadThread, SIGNAL(started()),pECATThread,SLOT(ECATReadPacket()));
    connect(pECATThread,SIGNAL(ECatThreadRun()),this,SLOT(dataRead()));
    connect(delayTimer, SIGNAL(timeout()), this, SLOT(delayExecuter()));
    connect(delayTimer,SIGNAL(timeout()),this, SLOT(excuteComm()));

    delayTimer->start(10);
    startThread();
}

void ECATreadThread::ECATReadPacket(){
    while(1){
        usleep(10000);
        emit ECatThreadRun();
    }
}

void comm_version2::startThread(){
    thReadThread.start();
}

bool comm_version2::startListen(int port){
}

void comm_version2::stopListen(){
}

void comm_version2::setWatchdogTime(int mSec){

}


void comm_version2::dataRead(){

    char* streamIn = NULL;
    int streamInSize = 0;
    char readDataBuffer[COMMAND_PACKET_SIZE];
    QString readData = NULL;

    if(nrobo->getStreamInDataPtr(0, &streamIn, &streamInSize) == 0){

        memcpy(readDataBuffer,streamIn,sizeof(char)*COMMAND_PACKET_SIZE);
        if(readDataBuffer[COMMAND_PACKET_SIZE -1] == readFlag){
            return;
        }
        readFlag = readDataBuffer[COMMAND_PACKET_SIZE -1];

        if(readFlag <= 0){
            isConnect = false;
        }

        if(commIndex[0] != ((commIndex[1] + 1) % DEF_SIZE_COMMBUFF)){
            memcpy(commLingBuffer[commIndex[1]],readDataBuffer,sizeof(char)*(COMMAND_PACKET_SIZE -1));
            readData = QString::fromUtf8(readDataBuffer).toUpper(); //char* to QString
            emit writeLog(readData, LOG_RX);
            //readData.claer();
            sendIndex[commIndex[1]] = readFlag;
            commIndex[1] = ((commIndex[1] + 1) % DEF_SIZE_COMMBUFF);
        }
    }
    else{
        return;
    }
}

int comm_version2::decodeComm(QString comm, ST_COMM &commSt, QStringList &params){

    int error = ERR_NOERROR;
    int size = sizeof(arrComm) / sizeof(ST_COMM);

    commSt.id = COMM_RET_NAK;
    params.clear();

    QStringList commSplited = comm.split(" ");
    int splitedSize = commSplited.size();

    if(splitedSize < 1){
        error = ERR_COMMAND;
        return error;
    }
    else if((commSplited[0] == "RQ") || (commSplited[0] == "SET")){

        if(splitedSize < 2){
            error = ERR_COMMAND;
            return error;
        }
        else{
            commSplited[1] = commSplited[0] + " " + commSplited[1];
            commSplited.removeFirst();
            splitedSize--;
        }
    }

    while(size-- > 0){
        if(arrComm[size].command == commSplited[0]){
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
        case COMM_SET_CONNECT:
        case COMM_RQ_LOAD:
        case COMM_RQ_COUNT:

            if(commSt.paramSize != (splitedSize - 1)){
                error = ERR_FEWARG;
            }
            else{
                params.append(commSplited.mid(1));
            }

            break;

        case COMM_SET_STATION:
        case COMM_RQ_STATION:

            params.append(commSplited.mid(1));
            break;

        case COMM_MV_PICK:
        case COMM_MV_PLACE:
        case COMM_MV_GOTO:
        case COMM_MV_EXPICK:
        case COMM_MV_EXPLACE:
        case COMM_MV_REPICK:
        case COMM_MV_REPLACE:

            if((commSt.paramSize * 2) != splitedSize){
                error = ERR_FEWARG;
            }
            else if((commSplited[2] == "SLOT") &&
                    (commSplited[4] == "ARM")){

                if((commSt.id == COMM_MV_GOTO) &&
                   (commSplited[6] != "R")){
                    error = ERR_COMMAND;
                }
                else{
                    for(int i=1; i<splitedSize; i+=2){
                        params.append(commSplited[i]);
                    }
                }
            }
            else{
                error = ERR_COMMAND;
            }

            break;

        case COMM_MV_AWCCAL:

            if(commSplited[2] == "ARM"){
                for(int i=1; i<splitedSize; i+=2){
                    params.append(commSplited[i]);
                }

                if(splitedSize > 4){
                    params.append(commSplited[splitedSize-1]);
                }
            }
            else{
                error = ERR_COMMAND;
            }

            break;

        case COMM_RQ_PRESENT:

            if(splitedSize < 3){
                error = ERR_FEWARG;
            }
            else if(commSplited[1] == "ARM"){
                params.append(commSplited[2]);
            }
            else{
                error = ERR_COMMAND;
            }

            break;

        default:
            error = ERR_COMMAND;
            break;
    }

    return error;
}

int comm_version2::programRun(const QString &progName, bool ckHome){

    int error = ERR_NOERROR;

    if(system->getMacroSt() == MACRO_RUNNING){
        error = ERR_RUNNING;
    }
    else if(system->isError()){
        error = ERR_ROBOTERR;
    }
    else if(!system->isServo()){
        error = ERR_SERVOOFF;
    }
    else if((!system->isHome()) && ckHome){
        error = ERR_NOTHOME;
    }
    else if(system->getMode() == TEACH_REMOTE){

        connect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                    this, SLOT(onDone(MACRO_STATUS)));

        if(nrobo->executeProgram(0, progName, 1) != 0){
            disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                       this, SLOT(onDone(MACRO_STATUS)));

            error = ERR_EXECUTE;
        }
    }
    else{
        error = ERR_OFFLINE;
    }

    return error;
}

int comm_version2::updateRqData()
{


    ST_COMM commSt;
    QStringList params;
    QStringList slrqParams;
    QStringList valNames;
    QString strForm = NULL;

    QString valName = NULL;
    QList<cn_variant> values;

    int error = ERR_NOERROR;


    float* fJoint;
    float xpos = 0.0f;
    float ypos = 0.0f;
    int zCount = 0.0f;
    int tCount = 0.0f;
    int rCount = 0.0f;
    int nSpeed = 0;
    unsigned long usStatus = 0;



    //01 RQ STATUS
    //4Byte : 2Byte(Error) + 2Byte(ohters)
    encodeStatus(slrqParams,usStatus);
//    usStatus = 0x12345678;
    RQ_Data.ulRqStatusParam = (unsigned long)usStatus;

    //02 RQ SPEED
    //1Byte
    nSpeed = nrobo->getOverrideSpeed();
//    nSpeed = 55;
    RQ_Data.ucRqSpeedParam = (char) ((nSpeed) & 0xff);

    //03 RQ PRESENT
    //4Byte : 2Byte X 2(UPPER,LOWER)
    ckPresent(usStatus);
//    usStatus = 0xfedcba98;

    RQ_Data.ulRqRresentParam = (unsigned long)usStatus;

    //04 RQ POS
    //16Byte : 4Byte(float) X 4(Z,T,L,U)
    fJoint = nrobo->getCurJoint();

//    fJoint[0] = 0.1;
//    fJoint[1] = 0.2;
//    fJoint[2] = 0.3;
//    fJoint[3] = 0.4;

    RQ_Data.faRqPosParam[0] = (float)fJoint[0];//Z
    RQ_Data.faRqPosParam[1] = (float)fJoint[1];//T
    RQ_Data.faRqPosParam[2] = (float)fJoint[2];//L
    RQ_Data.faRqPosParam[3] = (float)fJoint[3];//U

    //05 RQ AWC
    //8Byte : 4Byte(float) X 2(X,Y)

    valNames.append(DEF_VAR_AWCXPOS);
    valNames.append(DEF_VAR_AWCYPOS);
    nrobo->getVariables(valNames, values);
    xpos = values[0].val.f32;//X
    ypos = values[1].val.f32;//Y
    valNames.clear();
    values.clear();

//    xpos = 0.1;
//    ypos = 0.2;

    RQ_Data.faRqAwcParam[0] = (float)xpos;//XPOS
    RQ_Data.faRqAwcParam[1] = (float)ypos;//XPOS

    //06 RQ LOAD
    // 4Byte : 1Byte X 4(Z,T,L,U)

    RQ_Data.scaRqLoadParam[0] = (char) (((sdoMonitor->g_saLoad[0])*0.1));//Z
    RQ_Data.scaRqLoadParam[1] = (char) (((sdoMonitor->g_saLoad[1])*0.1));//T
    RQ_Data.scaRqLoadParam[2] = (char) (((sdoMonitor->g_saLoad[2])*0.1));//L
    RQ_Data.scaRqLoadParam[3] = (char) (((sdoMonitor->g_saLoad[3])*0.1));//U

    //07 RQ COUNT
    // 12Byte : 4Byte X 3(Z,T,R)
    valNames.append(DEF_VAL_ZAXISCOUNT);
    valNames.append(DEF_VAL_TAXISCOUNT);
    valNames.append(DEF_VAL_RAXISCOUNT);

    nrobo->getVariables(valNames,values);

    zCount = (int)values[0].val.f32;//Z
    tCount = (int)values[1].val.f32;//T
    rCount = (int)values[2].val.f32;//R

    valNames.clear();
    values.clear();

//    zCount = 2378;
//    tCount = 87435;
//    rCount = 6556;

    RQ_Data.slaRqCountParam[0] = (int)zCount;//Z
    RQ_Data.slaRqCountParam[1] = (int)tCount;//Y
    RQ_Data.slaRqCountParam[2] = (int)rCount;//R

    return error;

}

void comm_version2::excuteComm(){


    ST_COMM commSt;
    QStringList params;
    QStringList slrqParams;
    QStringList valNames;
    QString strForm = NULL;

    QString valName = NULL;
    cn_variant value;
    QList<cn_variant> values;

    int error = ERR_NOERROR;

    bool isNum = false;

    float* fJoint;
    float xpos = 0.0f;
    float ypos = 0.0f;
    float fIspick = 0.0f;
    int zCount = 0.0f;
    int tCount = 0.0f;
    int rCount = 0.0f;
    char* cpStreamOut = 0;
    int nStramOutSize = 0;
    //int nSpeed = 0;
    int speed = 0;
    //unsigned long usStatus = 0;


    updateRqData();//uptate RQ_Data

    if(nrobo->getStreamOutDataPtr(0, &cpStreamOut, &nStramOutSize) == 0){
        memcpy(&cpStreamOut[COMMAND_PACKET_SIZE],&RQ_Data,sizeof(RQ_Data));
    }

    if(commIndex[0] != commIndex[1]){
        QString command = tr("%1").arg(commLingBuffer[commIndex[0]]);
        gisendIndex = sendIndex[commIndex[0]];
        commIndex[0] = ((commIndex[0] + 1) % DEF_SIZE_COMMBUFF);

        //qDebug()<<"Command : "<<command;
        if((error = decodeComm(command,commSt,params)) == ERR_NOERROR){
            if(commSt.id == COMM_SET_CONNECT){
                isConnect = true;
            }

            if(isConnect != true){
                return;
            }

            if(commSt.retId == COMM_RET_DONE){
                response(COMM_RET_ACK, params);
            }

            switch(commSt.id){
                case COMM_MV_SON:
                    nrobo->setServoOn(true);
                    break;

                case COMM_MV_SOFF:
                    nrobo->setServoOn(false);
                    break;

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
                    if((error = ckParams(params)) == ERR_NOERROR){
                        error = programRun(DEF_MACRO_PICK);
                    }
                    break;

                case COMM_MV_PLACE:
                    if((error = ckParams(params)) == ERR_NOERROR){
                        error = programRun(DEF_MACRO_PLACE);
                    }
                    break;

                case COMM_MV_EXPICK:
                    if((error = ckParams(params)) == ERR_NOERROR){
                        error = programRun(DEF_MACRO_EXPICK);
                    }
                break;

                case COMM_MV_EXPLACE:
                    if((error = ckParams(params)) == ERR_NOERROR){
                        error = programRun(DEF_MACRO_EXPLACE);
                    }
                break;

                case COMM_MV_REPICK:
                    if((error = ckParams(params)) == ERR_NOERROR){
                        error = programRun(DEF_MACRO_REPICK);
                    }
                break;

                case COMM_MV_REPLACE:
                    if((error = ckParams(params)) == ERR_NOERROR){
                        error = programRun(DEF_MACRO_REPLACE);
                    }
                break;

                case COMM_MV_GOTO:
                    if((error = ckParams(params)) == ERR_NOERROR){

                        switch(g_iGotoStep){
                            case 1 :
                                error = programRun(DEF_MACRO_WAITPOS);
                                break;

                            case 2 :
                                error = programRun(DEF_MACRO_EXTEND);
                                break;

                            case 3 :
                                valName = VAR_MOTION_ISPICK;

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

                            default :
                                error = ERR_GOTOPOS;
                                break;
                        }
                    }
                    break;

                case COMM_MV_PAUSE:

                    if(nrobo->holdProgram(0) != CN_ERR_NONE){
                        error = ERR_EXECUTE;
                    }
                    break;

                case COMM_MV_RESUME:

                    if(nrobo->continueProgram(0) != CN_ERR_NONE){
                        error = ERR_EXECUTE;
                    }
                    break;

                case COMM_MV_STOP:

                    if(coreProgStop(0) != CN_ERR_NONE){
                        error = ERR_EXECUTE;
                    }
                    break;

                case COMM_RQ_POS:

                    params.clear();
                    fJoint = nrobo->getCurJoint();

                    strForm.sprintf("Z %.3f", fJoint[0]);
                    params.append(strForm);
                    strForm.sprintf("T %.3f", fJoint[1]);
                    params.append(strForm);
                    strForm.sprintf("L %.3f", fJoint[2]);
                    params.append(strForm);
                    strForm.sprintf("U %.3f", fJoint[3]);
                    params.append(strForm);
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
                    params.clear();
                    speed = nrobo->getOverrideSpeed();
                    params.append(QString::number(speed));
                    break;

                case COMM_SET_HELLO:

                    break;

                case COMM_RQ_AWC:

                    valNames.append(DEF_VAR_AWCXPOS);
                    valNames.append(DEF_VAR_AWCYPOS);

                    nrobo->getVariables(valNames, values);

                    xpos = values[0].val.f32;
                    ypos = values[1].val.f32;

                    strForm.sprintf("X %.4f", xpos);
                    params.append(strForm);
                    strForm.sprintf("Y %.4f", ypos);
                    params.append(strForm);

                    break;

                case COMM_RQ_COUNT:

                    valNames.append(DEF_VAL_ZAXISCOUNT);
                    valNames.append(DEF_VAL_TAXISCOUNT);
                    valNames.append(DEF_VAL_RAXISCOUNT);

                    nrobo->getVariables(valNames,values);

                    zCount = (int)values[0].val.f32;
                    tCount = (int)values[1].val.f32;
                    rCount = (int)values[2].val.f32;

                    strForm.sprintf("Z %d",zCount);
                    params.append(strForm);
                    strForm.sprintf("T %d",tCount);
                    params.append(strForm);
                    strForm.sprintf("R %d",rCount);
                    params.append(strForm);
                    break;

                case COMM_RQ_LOAD:

                    strForm.sprintf("Z %.1f",(float)(sdoMonitor->g_saLoad[0])*0.1);
                    params.append(strForm);
                    strForm.sprintf("T %.1f",(float)(sdoMonitor->g_saLoad[1])*0.1);
                    params.append(strForm);
                    strForm.sprintf("L %.1f",(float)(sdoMonitor->g_saLoad[2])*0.1);
                    params.append(strForm);
                    strForm.sprintf("U %.1f",(float)(sdoMonitor->g_saLoad[3])*0.1);
                    params.append(strForm);
                    break;

                case COMM_MV_WCHECK:

                    error = programRun(DEF_MACRO_WAFERCHECK);
                    break;

                case COMM_SET_SPEED:

                    speed = params[0].toFloat(&isNum);

                    if(!isNum){
                        error = ERR_FEWARG;
                    }

                    if(coreSetSpeed(speed) != CN_ERR_NONE){
                        error = ERR_EXECUTE;
                    }
                    break;

                case COMM_SET_WAFER:

                    if(params[0] == "L"){

                        if(params[1] == "ON"){
                            valName = DEF_VAR_IS_LOWWAFER;
                            value.val.f32 = 1.0f;
                            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
                        }
                        else if(params[1] == "OFF"){
                            valName = DEF_VAR_IS_LOWWAFER;
                            value.val.f32 = 0.0f;
                            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
                        }
                        else{
                            error = ERR_FEWARG;
                        }
                    }
                    else if(params[0] == "U"){

                        if(params[1] == "ON"){

                            valName = DEF_VAR_IS_UPWAFER;
                            value.val.f32 = 1.0f;
                            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
                        }
                        else if(params[1] == "OFF"){
                            valName = DEF_VAR_IS_UPWAFER;
                            value.val.f32 = 0.0f;
                            nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
                        }
                        else{
                            error = ERR_FEWARG;
                        }

                    }
                    else{
                        error = ERR_FEWARG;
                    }
                    break;

                case COMM_SET_EVENT:

                    if(params[0] == "ON"){
                        connect(system, SIGNAL(errorStChanged(bool)),
                        this, SLOT(onError(bool)));

                        isAutoResponse = true;
                    }
                    else if(params[0] == "OFF"){
                        isAutoResponse = false;

                        disconnect(system, SIGNAL(errorStChanged(bool)),
                        this, SLOT(onError(bool)));
                    }
                    else{
                        error = ERR_FEWARG;
                    }
                    break;

                case COMM_SET_STATION:
                    error = changeStationParam(params);
                    break;

                case COMM_SET_RESET:
                    system->errorReset();
                    break;

                case COMM_MV_AWCCAL:

                    isAWC = true;

                    if((error = ckParams(params)) == ERR_NOERROR){
                        error = programRun(DEF_MACRO_AWCTEACH);
                    }
                    break;

                default :
                    break;
            }

            if(error != ERR_NOERROR){
                params.clear();
                params.append(QString::number(error,16));
                response(COMM_RET_NAK,params);
                return;
            }

            if(commSt.retId != COMM_RET_DONE){
                response(commSt.retId,params);
            }

        }
        else{
            params.clear();
            params.append(QString::number(error, 16));
            response(COMM_RET_NAK,params);
            return;
        }
    }

    switch(g_iInitFlag){
        case 1:
            if(system->isError()){
                system->errorReset();
            }
            else{
                delayInitTimer.remainTime= 1000;
                nrobo->setServoOn(true);
                g_iInitFlag = 2;
            }
            break;
        case 2:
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

int comm_version2::encodeStatus(QStringList &params){

    QString status;
    QString valName;
    cn_variant value;

    // error state 4 characters
    if(system->isError()){
        status.sprintf("%04x", commError->crError());
    }
    else{
        status.sprintf("%04x",0);
    }

    // hand wafer detect status
    valName = DEF_VAR_IS_LOWWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value);

    if(value.val.f32 > 0){
        status.append("1");
    }
    else{
        status.append("0");
    }

    valName = DEF_VAR_IS_UPWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value);

    if(value.val.f32 > 0){
        status.append("1");
    }
    else{
        status.append("0");
    }

    status.append("00");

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

    //servo status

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
    if(system->getMode() == TEACH_MANUAL){
        status.append("0");
    }
    else if(system->getMode() == TEACH_AUTO){
        status.append("1");
    }
    else{
        status.append("2");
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

    return ERR_NOERROR;
}


int comm_version2::encodeStatus(QStringList &params, unsigned long &nStatus){

    //QString status;
    QString valName;
    cn_variant value;

    unsigned long us_crError = 0;
    unsigned long  usStatus = 0;

    // error state 4 characters
    if(system->isError()){
        //status.sprintf("%04x", crError());
        us_crError = commError->crError();
        us_crError = ((us_crError & 0x0000ffff)) ;
        us_crError = (((us_crError & 0xf000)>> 12 )*1000    +\
                     ((us_crError & 0x0f00) >> 8 )*100      +\
                     ((us_crError & 0x00f0) >> 4 )*10       +\
                     ((us_crError & 0x000f) >> 0 )*1       );
        usStatus = us_crError;


    }
    else{
        //status.sprintf("%04x",0);
        usStatus = 0;
    }

    usStatus <<= 4;

    // hand wafer detect status
    valName = DEF_VAR_IS_LOWWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value);

    if(value.val.f32 > 0){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

    valName = DEF_VAR_IS_UPWAFER;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value);

    if(value.val.f32 > 0){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

    usStatus = (usStatus << 2) | 0;
    //status.append("00");

    // check is home position

    if(system->isHome()){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

    // check is ready position

    if(system->isSafePose()){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

    //servo status

    if(system->isServo()){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

    // running status
    if(system->getMacroSt() == MACRO_RUNNING){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

    // interlock status
    if(system->getInterLockFlag() == 0){
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }
    else{
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }

    // event status
    if(isAutoResponse){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

    // mode status
    if((system->getMode() == TEACH_MANUAL)
            || (system->getMode() == TEACH_AUTO)){
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }
    else if(system->getMode() == TEACH_REMOTE){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }

    // ems status
    if(system->isEmergency()){
        usStatus = (usStatus << 1) | 1;
        //status.append("1");
    }
    else{
        usStatus = (usStatus << 1) | 0;
        //status.append("0");
    }

//    params.clear();
//    params.append(status);
    nStatus = usStatus;

    return ERR_NOERROR;
}

int comm_version2::ckPresent(unsigned long &nStatus){

    int curStep;
    QList<cn_variant> values;


    QStringList valNames;
    QString strForm;

    unsigned long  usStatus = 0;




    valNames.append(VAR_MOTION_CURSTEP);
    valNames.append(VAR_STNPARAM_STNNO);
    valNames.append(VAR_MOTION_SLOTNUM);
    valNames.append(VAR_MOTION_ISPICK);
    valNames.append(VAR_MOTION_ISLOWHAND);


    nrobo->getVariables(valNames,values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    // 4Byte Format
    //
    // 000s ssss(UPPER)    s : stn_no(1~20), Unknown(0)
    // 0000 aazz(UPPER)    a : Upper(1),Lower(2), Unknown(0), z : UP(1),DOWN(2), Unknown(0)
    // 000s ssss(LOWER)    s : stn_no(1~10), Unknown(0)
    // 0000 aazz(LOWER)    a : Upper(1),Lower(2), Unknown(0), z : UP(1),DOWN(2), Unknown(0)
    //
    //

    curStep = (int)values[0].val.f32;

    if((curStep != 0) && (system->isHome())){

        // RQ Present Station Num
        usStatus = ((unsigned char)(values[1].val.f32) << 8);

        // RQ Present Arm State ( EX / RE )
        if((curStep < 3) || (curStep > 4)){
            usStatus = usStatus | (0x02 << 2);//Retract(2)
        }
        else{
            usStatus = usStatus | (0x01 << 2);//Extend(1)
        }

        // RQ Present Z Axis State ( Up / Down )
        if((int)values[3].val.f32 == 1){
            if(curStep < 4){
                usStatus = usStatus | (0x02 << 0);//DOWN(2)
            }
            else{
                usStatus = usStatus | (0x01 << 0);//UP(1)
            }
        }
        else if((int)values[3].val.f32 == 0){
            if(curStep < 4){
                usStatus = usStatus | (0x01 << 0);//UP(1)
            }
            else{
                usStatus = usStatus | (0x02 << 0);//DOWN(2)
            }
        }
        else{
            usStatus = usStatus | (0x00 << 0);// UP/DOWN-Unknown(0)
        }
    }
    else{
        usStatus = (unsigned char)((0x00) << 8);//StnNo-Unknow(0)
        usStatus = usStatus | (0x00 << 0);// UP/DOWN-Unknown(0)
        usStatus = usStatus | (0x00 << 2);// Retract/Extend-Unknown(0)
    }

    if((int)values[4].val.f32 == 0){
        usStatus = (usStatus << 16) | (0x0000 << 0);//UPPER(4:3) | LOWER(2:1)
        nStatus = usStatus;
    }
    else
    {
        usStatus = (0x0000 << 16) | (usStatus << 0);//UPPER(4:3) | LOWER(2:1)
        nStatus = usStatus;
    }

//    nStatus = 0xf0f0e0e0;

    return ERR_NOERROR;
}


int comm_version2::ckPresent(QStringList &params){

    int curStep;
    int curArm;
    int curCmdArm;
    QList<cn_variant> values;
    QString armType = params[0];
    QStringList valNames;
    QString strForm;

//    unsigned long  usStatus = 0;

    if( (armType == "L") ){
        curCmdArm = 1;//LOW ARM
    }
    else if( (armType == "U") ){
        curCmdArm = 0;//Upper ARM
    }
    else{
        return ERR_COMMAND;
    }

    params.clear();

    valNames.append(VAR_MOTION_CURSTEP);
    valNames.append(VAR_STNPARAM_STNNO);
    valNames.append(VAR_MOTION_SLOTNUM);
    valNames.append(VAR_MOTION_ISPICK);
    valNames.append(VAR_MOTION_ISLOWHAND);

    nrobo->getVariables(valNames,values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    // RQ Present Packet PRESENT STATION [Stn] ARM[Arm] R [EX/RE] Z[UP/DOWN]

    curStep = (int)values[0].val.f32;
    curArm = (int)values[4].val.f32;

    if((curStep != 0) && (system->isHome()) && (curArm == curCmdArm) ){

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
        else if((int)values[3].val.f32 == 0){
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
        params.append(armType);
        params.append("0");
        params.append("0");
    }

    return ERR_NOERROR;
}

int comm_version2::ckStation(QStringList &params){

    int paramSize = params.size();
    int stnNo = 0;
    bool isNum = true;
    float zAix = 0.0f;
    float tAxis = 0.0f;
    float lAxis = 0.0f;
    float uAxis = 0.0f;
    //float upOffset = 0.0f;
    //float downOffset = 0.0f;
    float CheckValue = 0.0f;

    QString strForm = NULL;
    QString valName = NULL;
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    if(paramSize < 2){
        return ERR_FEWARG;
    }

    stnNo = params[0].toInt(&isNum);

    if(!isNum){
        return ERR_STNNO;
    }

    int size = params.size();

    if(params[1] == "POS"){

        if(size < 3){
            return ERR_FEWARG;
        }

        if(params[2] == "L"){

            valName = (tr(VAR_STNPARAM_JLOCA1).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_JOINT,valName,&value);

            zAix = value.val.joint.joint[0];
            tAxis = value.val.joint.joint[1];
            lAxis = value.val.joint.joint[2];
            strForm.sprintf("%d Z %.3f T %.3f L %.3f",stnNo,zAix,tAxis,lAxis);

        }
        else if(params[2] == "U"){

            valName = (tr(VAR_STNPARAM_JLOCA2).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_JOINT,valName,&value);

            zAix = value.val.joint.joint[0];
            tAxis = value.val.joint.joint[1];
            uAxis = value.val.joint.joint[3];
            strForm.sprintf("%d Z %.3f T %.3f U %.3f",stnNo,zAix,tAxis,uAxis);

        }
        else{
            return ERR_COMMAND;
        }
    }
    else if(params[1] == "UP"){

        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d UP %.3f",stnNo,CheckValue);

    }
    else if(params[1] == "DOWN"){

        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d DOWN %.3f",stnNo,CheckValue);

    }
    else if(params[1] == "SLOT"){
        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SLOT %.3f",stnNo,CheckValue);

    }
    else if(params[1] == "PITCH"){
        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d PITCH %.3f",stnNo,CheckValue);

    }
    else if(params[1] == "SPEED"){
        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);

        CheckValue = value.val.f32;
        strForm.sprintf("%d SPEED %.3f",stnNo,CheckValue);

    }
    else if(params[1] == "AWC"){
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
    else if((params[1] == "WAFER") || (params[1] == "EDGE")){
        return ERR_COMMAND;
    }
    else if(params[1] == "LIMIT"){

        if(size < 3){
            return ERR_FEWARG;
        }

        if(params[2] == "MAXX"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MAXX %.3f",stnNo,CheckValue);
        }
        else if(params[2] == "MAXY"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MAXY %.3f",stnNo,CheckValue);
        }
        else if(params[2] == "MINX"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MINX %.3f",stnNo,CheckValue);
        }
        else if(params[2] == "MINY"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNo));
            nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
            CheckValue = value.val.f32;
            strForm.sprintf("%d LIMIT MINY %.3f",stnNo,CheckValue);
        }
        else{
            return ERR_COMMAND;
        }
    }
    else{
        return ERR_COMMAND;
    }

    params.clear();
    params.append(strForm);

    return ERR_NOERROR;
}

int comm_version2::changeStationParam(QStringList params){

    int paramSize = params.size();
    int stnNo = 0;
    bool isNum = true;
    float comVal = 0.0f;
    QString valName = NULL;
    cn_variant value;

    if(paramSize < 2){
        return ERR_FEWARG;
    }

    stnNo = params[0].toUInt(&isNum);

    if(!isNum){
        return ERR_STNNO;
    }

    if(params[1] == "POS"){
        if(params[2] == "L"){
            valName = (tr(VAR_STNPARAM_JLOCA1).arg(stnNo));
            value.val.joint.joint[0] = params[3].toFloat();
            value.val.joint.joint[1] = params[4].toFloat();
            value.val.joint.joint[2] = params[5].toFloat();
            value.val.joint.joint[3] = 0.0f;
            nrobo->setVariableData(CN_ROBOT_VARIABLE_JOINT,valName,value,true);
        }
        else if(params[2] == "U"){
            valName = (tr(VAR_STNPARAM_JLOCA2).arg(stnNo));
            value.val.joint.joint[0] = params[3].toFloat();
            value.val.joint.joint[1] = params[4].toFloat();
            value.val.joint.joint[2] = 0.0f;
            value.val.joint.joint[3] = params[5].toFloat();
            nrobo->setVariableData(CN_ROBOT_VARIABLE_JOINT,valName,value,true);
        }
        else{
            return ERR_COMMAND;
        }
    }
    else if(params[1] == "UP"){
        comVal = params[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMAND;
        }

        valName = (tr(VAR_STNPARAM_UP_STR).arg(stnNo));
        value.val.f32 = comVal;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(params[1] == "DOWN"){
        comVal = params[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMAND;
        }

        valName = (tr(VAR_STNPARAM_DOWN_STR).arg(stnNo));
        value.val.f32 = comVal;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(params[1] == "SLOT"){
        comVal = params[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMAND;
        }

        valName = (tr(VAR_STNPARAM_NUMSLOT).arg(stnNo));
        value.val.f32 = comVal;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(params[1] == "PITCH"){
        comVal = params[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMAND;
        }

        valName = (tr(VAR_STNPARAM_PITCH).arg(stnNo));
        value.val.f32 = comVal;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(params[1] == "SPEED"){
        comVal = params[2].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMAND;
        }

        valName = (tr(VAR_STNPARAM_SPEED).arg(stnNo));
        value.val.f32 = comVal;

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(params[1] == "WAFER"){
        return ERR_NOERROR;
    }
    else if(params[1] == "EDGE"){
        return ERR_NOERROR;
    }
    else if(params[1] == "AWC"){

        valName = (tr(VAR_STNPARAM_AWCONOFF).arg(stnNo));

        if(params[2] == "ON"){
            comVal = 1.0f;
        }
        else if(params[2] == "OFF"){
            comVal = 0.0f;
        }

        value.val.f32 = comVal;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    }
    else if(params[1] == "LIMIT"){

        comVal = params[3].toFloat(&isNum);

        if(!isNum){
            return ERR_COMMAND;
        }

        if(params[2] == "MAXX"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_X).arg(stnNo));
        }
        else if(params[2] =="MAXY"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MAX_Y).arg(stnNo));
        }
        else if(params[2] =="MINX"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_X).arg(stnNo));
        }
        else if(params[2] =="MINY"){
            valName = (tr(VAR_STNPARAM_AWCLIM_MIN_Y).arg(stnNo));
        }
        else{
            return ERR_COMMAND;
        }

        value.val.f32 = comVal;
        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
    }

    stninfo->readStnParam(stnNo);
    stninfo->RefreshData();

    return ERR_NOERROR;
}

void comm_version2::response(int retId, QStringList params, int delay){

    ST_COMM retComm;
    int size = sizeof(arrRet)/ sizeof(ST_COMM);
    QString retMsg = NULL;
    char* streamOut = NULL;
    char* cpData = NULL;
    char sendData[50];
    int streamOutSize = 0;
    int nDataSize = 0;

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
        //qDebug() << "Too few Ret Parameter..";
        return;
    }

    retMsg.append(retComm.command);

    switch(retComm.id){
        case COMM_RET_ACK:
        case COMM_RET_DONE:
        case COMM_RET_NAK:
        case COMM_RET_POS:
        case COMM_RET_STATUS:
        case COMM_RET_SPEED:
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
        default:
            //qDebug() << "Undefined Ret ID..";
            return;
    }
    retMsg.append("\r");
    readIndex++;
    if(readIndex == 0){
        readIndex = 1;
    }

    nDataSize = retMsg.size();

    cpData = retMsg.toLocal8Bit().data(); //QString to char*

    if(nDataSize > 48)
    {
        nDataSize = 48;
    }

    if(nrobo->getStreamOutDataPtr(0, &streamOut, &streamOutSize) == 0){
        if(cpData != NULL)
        {
            memset(sendData,0x00,sizeof(char)*50);
            memcpy(sendData,cpData, nDataSize);
            memcpy(streamOut, sendData, COMMAND_PACKET_SIZE-2);
            usleep(4000);
            streamOut[COMMAND_PACKET_SIZE-1] = gisendIndex;//(char)readFlag;
            streamOut[COMMAND_PACKET_SIZE-2] = readIndex;
            usleep(4000);
            //qDebug()<<"SEND DATA : " <<retMsg;
        }
    }
    retMsg.append(", REC:");
    retMsg.append(QString::number(readFlag));
    retMsg.append(", SEN:");
    retMsg.append(QString::number(readIndex));
    emit writeLog(retMsg, LOG_RX);
}

int comm_version2::ckParams(QStringList params){

    int size = params.size();
    int paramIndex = 2;
    bool isNum = true;
    unsigned int stnNo = 0;
    unsigned int slotNo = 0;
    unsigned int numOfSlot = 0;
    bool isPick = true;
    QString valName = NULL;
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    if(!isAWC){
        g_iGotoStep = 0;

        if(size < 3){
            return ERR_FEWARG;
        }
    }

    if(system->getMacroSt() == MACRO_RUNNING){
        return ERR_RUNNING;
    }

    stnNo = params[0].toUInt(&isNum);

    if(!isNum){
        return ERR_STNNO;
    }

    valName = tr(VAR_STNPARAM_NUMSLOT).arg(stnNo);

    if((nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)) != 0){
        return ERR_STNNO;
    }

    numOfSlot = (int)value.val.f32;

    if(numOfSlot < 1){
        return ERR_STNNO;
    }

    if(isAWC){
        slotNo = 1.0f;
        paramIndex = 1;
    }
    else{
        slotNo = params[1].toUInt(&isNum);
        paramIndex = 2;
    }

    if(!isNum){
        return ERR_SLOTNO;
    }

    if(numOfSlot < slotNo){
        return ERR_SLOTNO;
    }

    valName = VAR_MOTION_ISLOWHAND;

    if(params[paramIndex] == "L"){
        value.val.f32 = 1.0f;
    }
    else if(params[paramIndex] == "U"){
        value.val.f32 = 0.0f;
    }
    else{
        return ERR_ARM;
    }

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);

    if(isAWC){

        valName = VAR_AWCTEACH_COUNT;

        if(size>2){
            value.val.f32 = params[2].toUInt(&isNum);

            if(!isNum){
                return ERR_COMMAND;
            }
        }
        else{
            value.val.f32 = 3.0f;
        }

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,value,true);
    }
    else{
        if(size > 3){ //ex) such as GOTO Command etc..

            if(params[3].length() < 2){
                return ERR_GOTOPOS;
            }
            else if(params[3].startsWith('G')){
                isPick = true;
            }
            else if(params[3].startsWith('P')){
                isPick = false;
            }
            else{
                return ERR_GOTOPOS;
            }

            g_iGotoStep = params[3].mid(1).toUInt(&isNum);

            if(!isNum){
                return ERR_GOTOPOS;
            }

            valNames.append(VAR_MOTION_ISPICK);
            value.type = CNVAR_FLOAT;

            if(isPick){
                value.val.f32 = 1.0f;
            }
            else{
                value.val.f32 = 0.0f;
            }

            values.append(value);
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
    nrobo->setVariables(valNames,values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            return ERR_VALUE;
        }
    }

    return ERR_NOERROR;
}

void comm_version2::onDone(const MACRO_STATUS &macroStatus){

    QStringList params;
    int error = ERR_NOERROR;

    if(nrobo->isError()){
        disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                   this, SLOT(onDone(MACRO_STATUS)));

        params.append(QString::number(commError->crError(), 16));
        response(COMM_RET_NAK, params);
        return;
    }

    if(macroStatus == MACRO_READY){

        if(isAWC){
            error = awcCalDataSave();
            isAWC = false;

            if(error == ERR_NOERROR){
                //qDebug() << "AWC Data Saving Complete!";
            }
            else{
                //qDebug() << "AWC Data Saving Fail..";
                params.append(QString::number(error, 16));
            }
        }

        disconnect(system, SIGNAL(macroStChanged(MACRO_STATUS)),
                   this, SLOT(onDone(MACRO_STATUS)));

        response(COMM_RET_DONE, params);
    }
}

void comm_version2::onError(const bool &isError){

    if(isError){
        QStringList errMsg;

        errMsg.append(QString::number(commError->crError(), 16));
        response(COMM_RET_NAK, errMsg);
    }
}

int comm_version2::awcCalDataSave(){

    int error = ERR_NOERROR;

    QString valName = NULL;
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

    bool isLowHand = true;
    float awc_avr_data[8];
    float stnNo = 0.0f;

    valName = VAR_STNPARAM_STNNO;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value);
    stnNo = value.val.f32;

    valName = VAR_MOTION_ISLOWHAND;

    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)){
        isLowHand = (value.val.f32 > 0) ? true : false;
    }
    else{
        error = ERR_VALUE;
        return error;
    }

    valNames.append(tr("awc_avr_ext_a[%1]").arg(stnNo));
    valNames.append(tr("awc_avr_ext_b[%1]").arg(stnNo));
    valNames.append(tr("awc_avr_ext_c[%1]").arg(stnNo));
    valNames.append(tr("awc_avr_ext_d[%1]").arg(stnNo));
    valNames.append(tr("awc_avr_ret_a[%1]").arg(stnNo));
    valNames.append(tr("awc_avr_ret_b[%1]").arg(stnNo));
    valNames.append(tr("awc_avr_ret_c[%1]").arg(stnNo));
    valNames.append(tr("awc_avr_ret_d[%1]").arg(stnNo));

    nrobo->getVariables(valNames, values);

    if(values.size() < valNames.size()){
        error = ERR_VALUE;
        return error;
    }

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            error = ERR_VALUE;
            return error;
        }
    }

    awc_avr_data[0] = values[0].val.f32;
    awc_avr_data[1] = values[1].val.f32;
    awc_avr_data[2] = values[2].val.f32;
    awc_avr_data[3] = values[3].val.f32;
    awc_avr_data[4] = values[4].val.f32;
    awc_avr_data[5] = values[5].val.f32;
    awc_avr_data[6] = values[6].val.f32;
    awc_avr_data[7] = values[7].val.f32;

    valNames.clear();
    values.clear();

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_EXT_SEN1_ON).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_EXT_SEN1_ON).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[0];
    values.append(value);

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_EXT_SEN1_OFF).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_EXT_SEN1_OFF).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[1];
    values.append(value);

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_EXT_SEN2_ON).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_EXT_SEN2_ON).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[2];
    values.append(value);

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_EXT_SEN2_OFF).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_EXT_SEN2_OFF).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[3];
    values.append(value);

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_RET_SEN1_ON).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_RET_SEN1_ON).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[4];
    values.append(value);

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_RET_SEN1_OFF).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_RET_SEN1_OFF).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[5];
    values.append(value);

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_RET_SEN2_ON).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_RET_SEN2_ON).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[6];
    values.append(value);

    (isLowHand) ? valNames.append(tr(VAR_AWC_LOWER_RET_SEN2_OFF).arg(stnNo)) :
                  valNames.append(tr(VAR_AWC_UPPER_RET_SEN2_OFF).arg(stnNo));
    value.type = CNVAR_FLOAT;
    value.val.f32 = awc_avr_data[7];
    values.append(value);

    nrobo->setVariables(valNames, values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            error = ERR_VALUE;
            return error;
        }
    }

    nrobo->saveVariable();

    return error;
}

void comm_version2::delayExecuter(){

    if(delayedResp.remainTime > 0){
        if(--delayedResp.remainTime == 0){
            response(delayedResp.id, delayedResp.params);
        }
    }

    if(delayInitTimer.remainTime > 0){
        if(--delayInitTimer.remainTime == 0){
            g_iInitFlag = 0;
            delayInitTimer.params.insert(1, QString::number(ERR_SERVOFAIL));
            response(COMM_RET_NAK,delayInitTimer.params);
        }
    }
}
