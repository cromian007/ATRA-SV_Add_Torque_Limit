#ifndef COMM_VERSION2_H
#define COMM_VERSION2_H

#include "comm_interface.h"
#include "comm_errorcode_msg.h"
#include "systemstatus.h"
#include "job_test_station.h"
#include "monitor_sdo_data.h"
#include <QThread>
#include <QElapsedTimer>
#include <QtEndian>

/*Error code*/
#define ERR_NOERROR             0x0000      // state ok

#define ERR_COMMAND             0x1000      // command error
#define ERR_FEWARG              0x1001      // too few argument
#define ERR_STNNO               0x1002      // illegal station no
#define ERR_ARM                 0x1010      // illegal arm
#define ERR_SLOTNO              0x1011      // illegal slot no
#define ERR_GOTOPOS             0x1012      // illegal goto position
//#define ERR_DELTAPICK           0x1014      // delta pick limit
//#define ERR_OPERATION           0x1021      // illegal operation
//#define ERR_MAPPING             0x1022      // no mapping result
//#define ERR_NOARG               0x1031      // missing argument
#define ERR_OFFLINE             0x1040      // command on offline
#define ERR_RUNNING             0x1041      // command on running
#define ERR_SERVOOFF            0x1042      // command on servo off
#define ERR_ROBOTERR            0x1043      // command on robot error
#define ERR_NOTHOME             0x1044      // command before home

#define ERR_DRIVER              0x2000      // servo driver error
#define ERR_SOFTLIMIT           0x2001      // software limit error
//#define ERR_SERVOOFF2           0x2002      // move command on servo off
//#define ERR_POSITION            0x2003      // robot position error
#define ERR_EMERGENCY           0x2004      // emergency error
#define ERR_UNDETECT            0x2005      // wafer not detected
#define ERR_NOVACUUM            0x2006      // vacuum not sensed
#define ERR_DETECT              0x2007      // wafer detected
#define ERR_VACUUM              0x2008      // vacuum sensed
//#define ERR_SLOTNO2             0x2009      // illegal slot no
//#define ERR_ARM2                0x200A      // illegal arm
//#define ERR_NOTHOME2            0x200B      // command before home
//#define ERR_STOP                0x200C      // move command on stop sig
//#define ERR_BATTERY             0x200D      // controller battery low
//#define ERR_CPU                 0x200E      // controller cpu error
//#define ERR_GOTOPOS2            0x200F      // illegal goto position
#define ERR_AWCRANGE            0x2010      // out of awc range
#define ERR_GATECLOSE           0x2011      // gate closed
#define ERR_SYNC                0x2012      // connection error
#define ERR_COMMUNICATE         0x2013      // communication error
#define ERR_SLIDING             0x2014      // sliding error
//#define ERR_TORQUE              0x2015      // torque limit
//#define ERR_LLLIFT              0x2016      // loadlock lift up
//#define ERR_NOVACUUM2           0x2017      // vacuum not sensed
//#define ERR_VACOPLACE           0x2018      // vacuum sensed on place
//#define ERR_NOVACAPICK          0x2019      // vacuum not sensed after pick
//#define ERR_VACAPLACE           0x201A      // vacuum sensed after place
//#define ERR_NOVACEPLACE         0x201B      // vacuum not sensed when extended
//#define ERR_TMOVE               0x201C      // T axis move on extending
//#define ERR_TRMOVE              0x201D      // TR axis move on extending
//#define ERR_EXTDOOR             0x201E      // external door open on moving
#define ERR_EXECUTE             0x2020      // excute fail
#define ERR_VALUE               0x2021      // value opration fail
#define ERR_AWCFAILED           0x2022      // awc failed
#define ERR_FANALRAM            0x2023      // FAN Alarm
#define ERR_NOTDEFINED          0x2024      // not defined errors
#define COMMAND_PACKET_SIZE     50

/**
 * @brief The RQ_DATA_STR struct
 *
 *      RQ_DATA_STR structure
 *
 */

#pragma pack(1)
struct RQ_DATA{
    /**
     * @brief FDC Params :
     * unsigned long (4Byte)    X 2
     * int (4Byte)              X 3
     * float (4Byte)            X 6
     * unsigned char (1Byte)    X 1
     * char (1Byte)             X 1
     *
     */
    unsigned long ulRqStatusParam;
    unsigned char ucRqSpeedParam;
    unsigned long ulRqRresentParam;
    float faRqPosParam[4];
    float faRqAwcParam[2];
    char scaRqLoadParam[4];
    int slaRqCountParam[3];
};
#pragma pack()

class ECATreadThread: public QObject
{
    Q_OBJECT
private :
    static ECATreadThread* instance;
    //explicit SDOreadThread(QObject *parent = 0);

public :
    explicit ECATreadThread(QObject *parent = 0):QObject(parent){}
    static ECATreadThread* getInstance();

signals :
    void ECatThreadRun();

public slots:
    void ECATReadPacket();
};


class comm_version2 : public comm_interface{
    Q_OBJECT
    Q_INTERFACES(comm_interface)

public:
    explicit comm_version2(QObject *parent = 0);
    static comm_version2* getInstance();
    void startThread();

private:
    QThread thReadThread;
    QThread thExcuteThread;
    SystemStatus* system;
    job_test_station* stninfo;
    SDOreadThread* sdoMonitor;
    ECATreadThread* pECATThread;
    comm_errorcode_msg* commError;
    //QTimer* mainTimer;
    QTimer* delayTimer;
    static comm_version2* instance;
//    QTcpServer* server;
//    QTcpSocket* client;

    static ST_COMM nullComm;
    static ST_COMM arrComm[];
    static ST_COMM arrRet[];

    ST_RESPONSE delayedResp;
    ST_INIT_TIMER delayInitTimer;
    QElapsedTimer timer;
    int commIndex[2];
    int sendIndex[DEF_SIZE_COMMBUFF];
    int gisendIndex;
    QString commBuffer;
    char commLingBuffer[DEF_SIZE_COMMBUFF][DEF_MAXLENGTH_COMM];
    int readFlag;
    bool isConnect;
    char readIndex;
    int g_iInitFlag;
    int g_iGotoStep;
    bool isAWC;
    bool isAutoResponse;
    bool commEnable;
    char prevDataBuffer[50];
    int portNo;
    struct RQ_DATA RQ_Data;

    bool startListen(int port);
    void stopListen();
    void setWatchdogTime(int mSec);
    //void run();

    int decodeComm(QString comm, ST_COMM &commSt, QStringList &params);
    void response(int retId, QStringList params, int delay = -1);
    int programRun(const QString &progName, bool ckHome = true);
    int awcCalDataSave();
    int ckParams(QStringList params);
    int ckPresent(QStringList &params);
    int ckPresent(unsigned long &usStatus);
    int encodeStatus(QStringList &params, unsigned long &usStatus);
    int encodeStatus(QStringList &params);
    int changeStationParam(QStringList params);
    int ckStation(QStringList &params);
    int ckAWCParams(QStringList &params);
    int updateRqData();

signals:
    void writeLog(const QString &log, const LOG_TYPE &type);

private slots:
    void dataRead();
    void excuteComm();
    void onDone(const MACRO_STATUS &macroStatus);
    void onError(const bool &isError);
    void delayExecuter();
};

#endif // COMM_VERSION2_H
