#ifndef COMM_VERSION1_H
#define COMM_VERSION1_H

#include "comm_interface.h"
#include "comm_errorcode_msg.h"
#include "systemstatus.h"
#include "job_test_station.h"
#include "monitor_sdo_data.h"
#include "dlg_awcteach_static.h"
#include "dlg_motionset.h"


#define COM_REV_NULL_MSG        ""
#define COM_REV_RQ_MSG          "RQ"
#define COM_REV_SET_MSG         "SET"
#define COM_REV_SLOT_MSG        "SLOT"
#define COM_REV_ARM_MSG         "ARM"
#define COM_REV_SPACE_MSG       " "
#define COM_REV_ON_MSG          "ON"
#define COM_REV_OFF_MSG         "OFF"



#define COM_REV_SAFE_MSG            "SAFE"
#define COM_REV_MAP_TEACH_MSG       "TEACH"
#define COM_REV_SAFE_DIST_MSG       "DIST"
#define COM_REV_MAX_THREHOLD_MSG    "MAXT"
#define COM_REV_MIN_THREHOLD_MSG    "MINT"
#define COM_REV_MAP_Z_UP_MARGIN     "UPMGN"
#define COM_REV_MAP_Z_DOWN_MARGIN    "DNMGN"
#define COM_REV_WAFER_STATUS_MSG    "STATUS"
#define COM_REV_WAFER_THICKNESS_MSG "THICK"


#define COM_WAFER_STATUS_OK_MSG         "OK"
#define COM_WAFER_STATUS_ONE_MSG        COM_WAFER_STATUS_OK_MSG
#define COM_WAFER_STATUS_CROSSED_MSG    "CW"
#define COM_WAFER_STATUS_DOUBLE_MSG     "DW"
#define COM_WAFER_STATUS_UNKNOWN_MSG    "--"
#define COM_WAFER_STATUS_NO_MSG         "NO"
#define COM_WAFER_STATUS_THIN_MSG       "TN"
#define COM_WAFER_STATUS_NOISE_MSG       COM_WAFER_STATUS_THIN_MSG


#define QUE_MAX_CNT             1000


enum REV_STN_MSG{
    REV_MSG_POS,
    REV_MSG_UP,
    REV_MSG_DOWN,
    REV_MSG_SLOT,
    REV_MSG_PITCH,
    REV_MSG_SPEED,
    REV_MSG_AWC,
    REV_MSG_LIMIT
};

class comm_version1 : public comm_interface{
    Q_OBJECT
    Q_INTERFACES(comm_interface)
private:
    /**
     * @brief nullComm :        Command structure of null
     */
    static ST_COMM nullComm;

    /**
     * @brief arrComm :         Command structure of main commands
     */
    static ST_COMM arrComm[];

    /**
     * @brief arrRet :          Command structure of return commands
     */
    static ST_COMM arrRet[];

    /**
     * @brief server :          Communication server pointer
     */
    QTcpServer* server;
    comm_errorcode_msg* commError;

    /**
     * @brief client :          Communication client pointer
     */
    QTcpSocket* client;

    /**
     * @brief commBuffer :      Communication buffer of message
     */
    QString commBuffer;

    /**
     * @brief commLingBuffer :  Ling buffer of commands
     */
    char commLingBuffer[DEF_SIZE_COMMBUFF][DEF_MAXLENGTH_COMM];

    /**
     * @brief commIndex :       Index of command ling buffer
     */
    int commIndex[2];

    /**
     * @brief system :          System class pointer
     */
    SystemStatus* system;

    /**
     * @brief stninfo :          job test tation class pointer
     */
    job_test_station* stninfo;

    SDOreadThread* sdoMonitor;

    //dlg_awcteach_static* awcStatic;


    /**
     * @brief isAutoResponse :  Means auto response the error to client
     */
    bool isAutoResponse;

    /**
     * @brief watchdog :        Watchdog data
     */
    ST_WATCHDOG watchdog;

    /**
     * @brief curExecute :      Current running macro
     */
    ST_COMM curExecute;

    /**
     * @brief delayedResp :     Delayed response data
     */
    ST_RESPONSE delayedResp;

    /**
     * @brief delayedResp :     Delayed response data
     */
    ST_INIT_TIMER delayInitTimer;

    /**
     * @brief servoWait :       Wait for servo state change
     */
    ST_SERVO servoWait;

    /**
     * @brief errResetWait :    Wait for error reset
     */
    ST_ERR_RESET errResetWait;

    /**
     * @brief portNo :          Port number
     */
    int portNo;
    bool isAWC;
    bool isMapTeach;

private:
    /**
     * @brief decodeComm :      Decode command string to data
     * @param comm :            String command
     * @param commSt :          Command data structure
     * @param params :          Command parameter data
     * @return                  Decode error status
     */
    int decodeComm(QString comm, ST_COMM &commSt, QStringList &params);

    /**
     * @brief programRun :      Run macro program
     * @param progName :        Macro program name
     * @param ckHome :          Check home status befor run or not
     * @return                  Program run error status
     */
    int programRun(const QString &progName, bool ckHome = true);

    /**
     * @brief ckParams :        Check parameters befor runnig program
     * @param params :          Check target parameters
     * @return                  Parameter error status
     */
    int ckParams(QStringList params);

    /**
     * @brief response :        Response command to client
     * @param retId :           Return command id
     * @param params :          Return command parameters
     */
    void response(int retId, QStringList params, int delay = -1);

    /**
     * @brief ckPresent :       Check present robot status
     * @param params :          Result status
     * @return                  Checking error status
     */
    int ckPresent(QStringList &params);

    /**
     * @brief encodeStatus :    Check robot status and encode to return parameter
     * @param params :          Result parameter
     * @return                  Encoding error status
     */
    int encodeStatus(QStringList &params);

    /**
     * @brief isPanel :         Check panel exist on hand
     * @return                  Result of checking
     */
    bool isPanel();

    /**
     * @brief isVacOn :         Check vacuum state
     * @return                  Result of checking
     */
    bool isVacOn();

    /**
     * @brief ckArmMode :       Check arm mode on parameter
     * @param param :           String form of parameter
     * @return                  Result of checking
     */
    int ckArmMode(QString param);

    /**
     * @brief reStartListen :   Start commnuication server
     * @return                  Is server starting succes or not
     */
    bool reStartListen();

    /**
     * @brief setstation :      Change station parameter
     * @param param :           set station parameter
     * @return                  result of sation param set
     */
    int changestation(QStringList params);

    /**
     * @brief ckstation :       station parameter cehck
     * @param param :           Check station parameter
     * @return                  Result of sation param return
     */
    int ckStation(QStringList &params);

    int ckAWCParams(QStringList &params);
    int ckMAPParams(QStringList &params);



    int fnRequestStationCtrl(QStringList &params);
    int fnRequsetPresent(QStringList &params);
    int fnSetAwcCal(QStringList &params);
    int fnRequestPosCtrl(QStringList &params);
    int fnRequestSpdCtrl(QStringList &params);
    int fnRequestAwcCtrl(QStringList &params);
    int fnRequestLoadCtrl(QStringList &params);
    int fnRequestCountCtrl(QStringList &params);
    int fnSetSpeedCtrl(QStringList &params);
    int fnSetEventCtrl(QStringList &params);
    int fnChangeStation(QStringList &params);
    int fnSetWaferCtrl(QStringList &params);
    int fnSetGotoMotion(QStringList &params);
    int fnActCtrl(QStringList &params);


    void awcCalDataSave();

    int g_iGotoStep;
    int g_iInitFlag;

    QMap<QString,int> map;

public:
    /**
     * @brief comm_version1 :         Constructor of class
     * @param parent :          Parent class
     */
    explicit comm_version1(QObject* parent = 0);

    /**
     * @brief startListen :     Start commnuication server
     * @param port :            Server port
     * @return                  Is server starting succes or not
     */
    bool startListen(int port);

    /**
     * @brief stopListen :      Stop communication server
     */
    void stopListen();

    /**
     * @brief setWatchdogTime : Set watchdog time
     * @param mSec :            Watchdog time of milli second
     */
    void setWatchdogTime(int mSec);

signals:
    void writeLog(const QString &log, const LOG_TYPE &type);

private slots:
    /**
     * @brief onNewConnect :    Link connection of server and client
     */
    void onNewConnect();

    /**
     * @brief onRequest :       Read message from client
     */
    void onRequest();

    /**
     * @brief onDisconnect :    Cut link of server and client and prepare
     *                          for new client
     */
    void onDisconnect();

    /**
     * @brief excuteComm :      Decode message to command and execute
     */
    void excuteComm();

    /**
     * @brief onDone :          Send command execute is done
     * @param macroStatus :     Macro executing status
     */
    void onDone(const MACRO_STATUS &macroStatus);

    /**
     * @brief onError :         Send error on robot error
     * @param isError :         Is robot error state
     */
    void onError(const bool &isError);

    /**
     * @brief delayExecuter :   Check delay and execute
     */
    void delayExecuter();

    /**
     * @brief serverError :   Handle server error
     * @param errCode :         Server error code
     */
    void serverError(const SERVER_ERR &errCode);
};

#endif // COMM_VERSION1_H
