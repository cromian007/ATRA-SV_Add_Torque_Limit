#ifndef COMM_VERSION_01_H
#define COMM_VERSION_01_H

#include "comm_interface.h"
#include "comm_errorcode_msg.h"
#include "systemstatus.h"
#include "job_test_station.h"
#include "dlg_awcteach_static.h"
#include "dlg_motionset.h"
#include "monitor_sdo_data.h"
#include "setup_interlock.h"
#include <cmath>
#include <QMap>
#include <QQueue>

#define SPLIT_CR    "\r"
#define SPILT_LF    "\n"
#define SPLIT_CRLF  "\n|\r\n|\r"

#define NUM_OF_PARAM0    0
#define NUM_OF_PARAM1    1
#define NUM_OF_PARAM2    2
#define NUM_OF_PARAM3    3
#define NUM_OF_PARAM4    4
#define NUM_OF_PARAM5    5
#define NUM_OF_PARAM6    6
#define NUM_OF_PARAM7    7
#define NUM_OF_PARAM8    8
#define NUM_OF_PARAM9    9

#define PARAM_RET_ACK          "ACK"
#define PARAM_RET_NAK          "NAK"
#define PARAM_RET_ERR          "_ERR"
#define PARAM_RET_DONE         "DONE"
#define PARAM_RET_POS          "POS"
#define PARAM_RET_STATUS       "STATUS"
#define PARAM_RET_PRESENT      "PRESENT"
#define PARAM_RET_SPEED        "SPEED"
#define PARAM_RET_STATION      "STATION"
#define PARAM_RET_AWC          "AWC"
#define PARAM_RET_LOAD         "LOAD"
#define PARAM_RET_EDGE         "EDGE"
#define PARAM_RET_UP           "UP"
#define PARAM_RET_DOWN         "DOWN"
#define PARAM_RET_SLOT         "SLOT"
#define PARAM_RET_PITCH        "PITCH"
#define PARAM_RET_LIMIT        "LIMIT"
#define PARAM_RET_WAFER        "WAFER"
#define PARAM_RET_INTERLOCK    "INTERLOCK"

#define PARAM_MSG_NULL     ""
#define PARAM_MSG_RQ       "RQ"
#define PARAM_MSG_SET      "SET"
#define PARAM_MSG_SLOT     "SLOT"
#define PARAM_MSG_ARM      "ARM"
#define PARAM_MSG_ON         "ON"
#define PARAM_MSG_OFF        "OFF"
#define PARAM_MSG_LOWERARM      "L"
#define PARAM_MSG_UPPERARM      "U"
#define PARAM_MSG_DUALARM       "D"
#define PARAM_MSG_LEFT_LOWERARM   "LL"
#define PARAM_MSG_LEFT_UPPERARM   "UL"
#define PARAM_MSG_RIGHT_LOWERARM   "LR"
#define PARAM_MSG_RIGHT_UPPERARM   "UR"
#define PARAM_MSG_LOWER_DUALARM    "LD"
#define PARAM_MSG_UPPER_DUALARM    "UD"
#define PARAM_MSG_GOTOSTEP   "R"
#define PARAM_MSG_GOTOSTEP_GET   "G"
#define PARAM_MSG_GOTOSTEP_PUT   "P"
#define PARAM_MSG_GOTOSTEP_EXTEND   "EX"
#define PARAM_MSG_GOTOSTEP_RETRACT   "RE"
#define PARAM_MSG_GOTOSTEP_UP       "UP"
#define PARAM_MSG_GOTOSTEP_DOWN     "DOWN"
#define PARAM_MSG_DELTA_X    "X"
#define PARAM_MSG_DELTA_Y    "Y"
#define PARAM_MSG_AWCLIMIT_MAXX    "MAXX"
#define PARAM_MSG_AWCLIMIT_MINX    "MINX"
#define PARAM_MSG_AWCLIMIT_MAXY    "MAXY"
#define PARAM_MSG_AWCLIMIT_MINY    "MINY"
#define PARAM_MSG_SPEED_LOW   "L"
#define PARAM_MSG_SPEED_MID   "M"
#define PARAM_MSG_SPEED_HIGH  "H"
#define PARAM_MSG_SAFE     "SAFE"
#define PARAM_MSG_TEACH    "TEACH"
#define PARAM_MSG_DIST     "DIST"
#define PARAM_MSG_MAXT     "MAXT"
#define PARAM_MSG_MINT     "MINT"
#define PARAM_MSG_UPMGN    "UPMGN"
#define PARAM_MSG_DNMGN    "DNMGN"
#define PARAM_MSG_STATUS   "STATUS"
#define PARAM_MSG_THICK    "THICK"

//2025_03_18_shha protocol add
#define PARAM_MSG_MAP_USED  "USED"
#define PARAM_MSG_MAP_ALARM "ALARM"
#define PARAM_MSG_MAP_AREA_DN "AREADN"
#define PARAM_MSG_MAP_AREA_UP "AREAUP"
#define PARAM_MSG_MAP_SAFE_COUNT "SAFECNT"
#define PARAM_MSG_MAP_SAFE1 "SAFE1"
#define PARAM_MSG_MAP_SAFE2 "SAFE2"
#define PARAM_MSG_MAP_WTOW_MIN "WMIN"
#define PARAM_MSG_MAP_WTOW_MAX "WMAX"
#define PARAM_MSG_MAP_SPEED     "SPEED"
#define PARAM_MSG_MAP_SENSOR_DIST   "SENDIST"
#define PARAM_MSG_MAP_Z_OFFSET_UP   "ZOFFSUP"
#define PARAM_MSG_MAP_Z_OFFSET_DN   "ZOFFSDN"
//end 2025_03_18_shha protocol add

#define PARAM_MSG_WAFER_HANDLING_COUNT  "WCNT"
#define PARAM_RET_POSL          "POSL"
#define PARAM_RET_POSU          "POSU"

#define COM_WAFER_STATUS_OK_MSG         "OK"
#define COM_WAFER_STATUS_ONE_MSG        COM_WAFER_STATUS_OK_MSG
#define COM_WAFER_STATUS_CROSSED_MSG    "CW"
#define COM_WAFER_STATUS_DOUBLE_MSG     "DW"
#define COM_WAFER_STATUS_UNKNOWN_MSG    "--"
#define COM_WAFER_STATUS_NO_MSG         "NO"
#define COM_WAFER_STATUS_THIN_MSG       "TN"
#define COM_WAFER_STATUS_NOISE_MSG       COM_WAFER_STATUS_THIN_MSG

#define QUE_MAX_CNT             1000

enum CMD_LIST{
    CMD_HELLO,
    CMD_SON,
    CMD_SOFF,
    CMD_HOME,
    CMD_READY,
    CMD_PICK,
    CMD_PLACE,
    CMD_GOTO,
    CMD_PAUSE,
    CMD_RESUME,
    CMD_STOP,
    CMD_AWC,
    CMD_DPICK,
    CMD_ACT,
    CMD_INIT,
    CMD_EVENT,
    CMD_RESET,
    CMD_MAP,
    CMD_WCHECK,

    CMD_RQ_POS,
    CMD_RQ_STATUS,
    CMD_RQ_PRESENT,
    CMD_RQ_SPEED,
    CMD_RQ_STATION,
    CMD_RQ_AWC,
    CMD_RQ_LOAD,
    CMD_RQ_MAP,
    CMD_RQ_DMAP,
    CMD_RQ_INTERLOCK,
#if 1
    CMD_RQ_RMP,
    CMD_RQ_RMD,
#endif
    CMD_SET_STATION,
    CMD_SET_SPEED,
    CMD_SET_MAP,
    CMD_SET_INTERLOCK,
    CMD_RESPON_ACK,
    CMD_RESPON_NAK,
    CMD_RESPON_DONE,
    CMD_RESPON_ERR,
    CMD_RESPON_WCHECK,
    CMD_RESPON_RQ_POS,
    CMD_RESPON_RQ_STATUS,
    CMD_RESPON_RQ_PRESENT,
    CMD_RESPON_RQ_SPEED,
    CMD_RESPON_RQ_STATION,
    CMD_RESPON_RQ_AWC,
    CMD_RESPON_RQ_LOAD,
    CMD_RESPON_RQ_MAP,
    CMD_RESPON_RQ_DMAP,
    CMD_RESPON_RQ_INTERLOCK

#if 1
    //2024_06_13_shha ATRA-SV
    ,CMD_RESPON_RQ_RMP
    ,CMD_RESPON_RQ_RMD
#endif

    //2024_09_05_shha expick
    ,CMD_EXPICK,
    CMD_EXPLACE,
    CMD_REPICK,
    CMD_REPLACE,
    CMD_AWCCAL,
    CMD_SET_WAFER,
    //end 2024_09_05_shha expick

    //2025_03_18 shha protocol add
    CMD_RQ_STNPRM,
    CMD_SET_STNPRM,
    //end 2025_03_18 shha protocol add
};

class SaveThread: public QObject{
    Q_OBJECT
private :
    static SaveThread* instance;
    //explicit SDOreadThread(QObject *parent = 0);

public :
    explicit SaveThread(QObject *parent = 0):QObject(parent){}
    static SaveThread* getInstance();

signals :
    void SaveThreadRun();

public slots:
    void fnSaveThread();
};

class comm_version_01 : public comm_interface{
    Q_OBJECT
    Q_INTERFACES(comm_interface)

public:
    explicit comm_version_01(QObject* parent = 0);
    static comm_version_01* getInstance();
    bool startListen(int port);
    void stopListen();
    void setWatchdogTime(int mSec);
    bool reStartListen();

private:    
    SaveThread* pSaveThread;
    QThread thSaveThread;
    static comm_version_01* instance;
    QTcpServer* server;
    QTcpSocket* client;
    SystemStatus* system;
    job_test_station * station;
    comm_errorcode_msg* commError;
    monitor_sdo_data* sdoMonitor;
    setup_interlock* interlock;
    ST_WATCHDOG watchdog;
    ST_RESPONSE delayedResp;
    ST_INIT_TIMER delayInitTimer;

    int portNo;
    QMap<QString,int> commMap;
    QString commBuffer;
    int commIndex[2];
    char commRingBuffer[DEF_SIZE_COMMBUFF][DEF_MAXLENGTH_COMM];
    int g_iInitFlag;
    int g_iGotoStep;
    bool isAWC;
    bool isMAPCAL;
    bool isAutoResponse;
    int interlockSize;
    int gque_pop_cnt;
    int gque_push_cnt;

    int decodeComm(QString recvedCmd, QString &cmdId, QStringList &params);
    void initSetting();
    void response(int responId, QStringList params);
    void fnSaveVariable();

    int ckParams(QStringList inputParams);
    int ckDeltaPickParams(QStringList inputParams); // Without slot param, Slot number = 1.
    int ckAWCParams(QStringList inputParams);
    int ckMAPParams(QStringList inputParams, QStringList &outputParams);
    int programRun(const QString &progName, bool ckHome = true);
    void awcCalDataSave();
    void mapCalDataSave();
    int encodeStatus(QStringList &outputParams);
    int getInterlock(QStringList &outputParams);
    int setInterlock(QStringList inputParams);
    int ckPresent(QStringList inputParams, QStringList &outputParams);
    int ckStation(QStringList inputParams, QStringList &outputParams);
    int changeStation(QStringList inputParams);

    int cmdExecHELLO();
    int cmdExecSON();
    int cmdExecSOFF();
    int cmdExecHOME();
    int cmdExecREADY();
    int cmdExecINIT();
    int cmdExecPICK(QStringList inputParams);
    int cmdExecPLACE(QStringList inputParams);
    int cmdExecGOTO(QStringList inputParams);
    int cmdExecPAUSE();
    int cmdExecRESUME();
    int cmdExecSTOP();
    int cmdExecAWC(QStringList inputParams);
    int cmdExecDPICK(QStringList inputParams);
    int cmdExecACT(QStringList inputParams);
    int cmdExecMAP(QStringList inputParams);
    int cmdExecEVENT(QStringList inputParams);
    int cmdExecRESET();
    int cmdExecWCHECK(QStringList inputParams);

    int cmdExecRQMAP(QStringList inputParams);
    int cmdExecRQDMAP(QStringList inputParams);
    int cmdExecRQPOS();
    int cmdExecRQSTATUS();
    int cmdExecRQPRESENT(QStringList inputParams);
    int cmdExecRQSPEED();
    int cmdExecRQSTATION(QStringList inputParams);
    int cmdExecRQAWC();
    int cmdExecRQLOAD();
    int cmdExecRQINTERLOCK();

    int cmdExecSETSTATION(QStringList inputParams);
    int cmdExecSETSPEED(QStringList inputParams);
    int cmdExecSETMAP(QStringList inputParams);
    int cmdExecSETINTERLOCK(QStringList inputParams);

    ////ATRA ///////////
    //2024_06_13_shha ATRA-SV
    int ckMapParams_ATRA(QStringList inputParams);

    int cmdExecRQRMD(QStringList inputParams);
    int ckRQRMDParams(QStringList inputParams, QStringList &outputParams);

    int cmdExecRQRMP(QStringList inputParams);
    int ckRQRMPParams(QStringList inputParams, QStringList &outputParams);
    //end 2024_06_13_shha ATRA-SV

    //2024_08_09_shha
    int DecodeCommPickPlace_ATRA_SV(QStringList commSplit, QString &cmdId, QStringList &params);
    int ckParams_ATRA_SV(QStringList inputParams);   //check pick/place parameter

    //rq status
    int encodeStatus_ATRA(QStringList &outputParams);    //cmdExecRQSTATUS param
    //end 2024_08_09_shha

    //2024_08_20_shha
    //map
    int DecodeCommMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params);

    //rq map
    int DecodeCommRQMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params);

    int ckRqMapParams_ATRA(QStringList inputParams, QStringList &outputParams);

    //rq dmap
    int DecodeCommRQDMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params);
    int ckRqDMapParams_ATRA(QStringList inputParams, QStringList &outputParams);
    ///////////////////////////////////////////////////////////

    //2024_09_05_shha expick
    int cmdExecEXPICK(QStringList inputParams);
    int cmdExecEXPLACE(QStringList inputParams);
    int cmdExecREPICK(QStringList inputParams);
    int cmdExecREPLACE(QStringList inputParams);
    //end 2024_09_05_shha expick

    //shha
    int DecodeCommGoto_ATRA_SV(QStringList commSplit, QString &cmdId, QStringList &params);
    int cmdExecGOTO_ATRA_SV(QStringList inputParams);
    int ckParams_GOTO_ATRA_SV(QStringList inputParams);   //check pick/place parameter

    //shha modify vactra_orbit
    int awcCalParamSetting(QStringList inputParams);
    int cmdExecAWCCAL(QStringList inputParams);
    int cmdExecSetWafer(QStringList inputParams);

    //2025_03_18_shha protocol add
    int DecodeCommSETMap_ATRA(QStringList commSplit, QString &cmdId, QStringList &params);
    int cmdExecRQSTNPRM_ATRA(QStringList inputParams);
    int cmdExecSETSTNPRM_ATRA(QStringList inputParams);
    int ckMAPParams_ATRA(QStringList inputParams, QStringList &outputParams);
    int ckSETMAPParams_ATRA(QStringList inputParams, QStringList &outputParams);

    //2025_03_31_shha Vactra orbit protocol add
    int encodeStatus_VACTRA_ORBIT(QStringList &outputParams);
    int ckStation_VACTRA_ORBIT(QStringList inputParams, QStringList &outputParams);
    int changeStation_VACTRA_ORBIT(QStringList inputParams);
    int cmdExecSETSPEED_VACTRA_ORBIT(QStringList inputParams);
    int cmdExecRQSPEED_VACTRA_ORBIT();
    //end //2025_03_31_shha Vactra orbit protocol add

signals:
    void writeLog(const QString &log, const LOG_TYPE &type);


private slots:
    void onNewConnect();
    void onDisconnect();
    void onRequest();
    void excuteComm();
    void initCheck();
    void delayExecuter();
    void onDone(const MACRO_STATUS &macroStatus);
    void onError(const bool &isError);
};

#endif // COMM_VERSION_01_H
