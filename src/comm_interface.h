#ifndef COMM_INTERFACE
#define COMM_INTERFACE

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QStringList>

#include "define_default.h"
#include "comm_log.h"

/*
// Response commands

#define COMM_RET_NONE           0x0000  // no return
#define COMM_RET_ACK            0x0001  // successfully received command or excuted
#define COMM_RET_DONE           0x0002  // command excuted succeessfully
#define COMM_RET_NAK            0x0003  // Host not ready or incorrect command
#define COMM_RET_POS            0x0004  // robot motor position
#define COMM_RET_STATUS         0x0005  // robot status
#define COMM_RET_PRESENT        0x0006  // robot position status
#define COMM_RET_SPEED          0x0007  // robot speed by percent(%)

#define COMM_RET_HELLO          0x0008  // check connection by message
#define COMM_RET_PICK           0x0009  // finished or error on pick
#define COMM_RET_PLACE          0x000A  // finished or error on place
#define COMM_RET_WAITPOS        0x000B  // finished or error on waitpos
#define COMM_RET_EXTEND         0x000C  // finished or error on extend
#define COMM_RET_DOWN           0x000D  // finished or error on down
#define COMM_RET_UP             0x000E  // finished or error on up
#define COMM_RET_RETRACT        0x000F  // finished or error on retract
#define COMM_RET_VAC_ON         0x0010  // finished or error on vacuum on
#define COMM_RET_VAC_OFF        0x0011  // finished or error on vacuum off
#define COMM_RET_AL_PICK        0x0012  // finished or error on aline & pick
#define COMM_RET_HOME           0x0013  // finished or error on home
#define COMM_RET_RHOLD          0x0014  // finished or error on hold
#define COMM_RET_RSERVO         0x0015  // finished or error on servo
#define COMM_RET_RSTART         0x0016  // finished or error on start
#define COMM_RET_RMJS           0x0017  // finished or error on select job
#define COMM_RET_RQALARM        0x0018  // request result
#define COMM_RET_CLALARM        0x0019  // finished or error on clear alarm
#define COMM_RET_CLERROR        0x001A  // finished or error on clear error
#define COMM_RET_RQVER          0x001B  // request version
#define COMM_RET_RQPANELEXIST   0x001C  // request panel exist on hand
#define COMM_RET_RQSTATE        0x001D  // request robot state
#define COMM_RET_STATION        0x001E  // request station info
#define COMM_RET_AWC            0x001F  // request awc info
#define COMM_RET_AWCTEACH       0x0020  // request awc teach
#define COMM_RET_LOAD           0x0021  // request motor load
#define COMM_RET_COUNT          0x0022  // request motor count
#define COMM_RET_SENDDONE       0x0023  // command excute sucessfully

#define COMM_RET_MAP            0x0024  // mapping operation parameter
                                        // (threshold, distance to check safe, etc)
#define COMM_RET_DMAP           0x0025  // mapping operation data(thickness, status, etc)


#define COMM_RET_TEST           0x0701  // finished test
#define COMM_RET_UNDEFINED      0x0800  // undefined return

// move commands
#define COMM_NULL               0x1000  // null command

#define COMM_MV_SON             0x1001  // servo motor power on
#define COMM_MV_SOFF            0x1002  // servo motor power off
#define COMM_MV_HOME            0x1003  // return to robot Home position
#define COMM_MV_READY           0x1004  // return to Arm Ready position
#define COMM_MV_PICK            0x1005  // pickup the Wafer from target Station
#define COMM_MV_PLACE           0x1006  // place the Wafer to target Station
#define COMM_MV_EXPICK          0x1007  // move robot to pick extend position
#define COMM_MV_EXPLACE         0x1008  // move robot to place extend position
#define COMM_MV_REPICK          0x1009  // move robot to pick retract position
#define COMM_MV_REPLACE         0x100A  // move robot to place retract position
#define COMM_MV_SWAP            0x100B  // move robot to swap
#define COMM_MV_GOTO            0x100E  // move to target position
                                        //  by programed motion
#define COMM_MV_PAUSE           0x1010  // pause the robot movement
#define COMM_MV_RESUME          0x1011  // resume the paused robot movement
#define COMM_MV_STOP            0x1012  // stop the robot motion

#define COMM_MV_WAITPOS         0x1013  // move robot to wait position
#define COMM_MV_EXTEND          0x1014  // move robot to extended position
#define COMM_MV_DOWN            0x1015  // move robot to down position
#define COMM_MV_UP              0x1016  // move robot to up position
#define COMM_MV_RETRACT         0x1017  // move robot to retract position
#define COMM_MV_VAC_ON          0x1018  // turn vacuum on
#define COMM_MV_VAC_OFF         0x1019  // turn vacuum off
#define COMM_MV_AL_PICK         0x101A  // pickup after align
#define COMM_MV_RHOLD           0x101B  // hold moving robot
#define COMM_MV_WCHECK          0x101C  // move robot to wafer check station
#define COMM_MV_AWCTEACH        0x101D  // awc teaching motion
#define COMM_MV_AWCCAL          0x101E  // awc cal motion
#define COMM_MV_INIT            0x101F  // robot communication init routine
#define COMM_MV_ACT             0x1020  // SOL ON/OFF
#define COMM_MV_DPICK           0x1021  // pickup the Wafer from target Station
#define COMM_MV_MAP             0x1022  // mapping operation.(check wafers status on slot in station)

// monitor commands
#define COMM_RQ_POS             0x2001  // request present robot position
#define COMM_RQ_STATUS          0x2002  // request present robot status
#define COMM_RQ_PRESENT         0x2003  // request present robot position status
#define COMM_RQ_SPEED           0x2004  // request present robot driving speed
#define COMM_RQ_STATION         0x2005  // request infomation of target Station

#define COMM_RQ_VER             0x2006  // request version
#define COMM_RQ_PANEL           0x2007  // request is panel exist
#define COMM_RQ_ALARM           0x2008  // request robot error status
#define COMM_RQ_AWC             0x2009  // request robot awc info
#define COMM_RQ_LOAD            0x200A  // request motor load
#define COMM_RQ_COUNT           0x200B  // request motor count
#define COMM_RQ_MAP             0x200C  // request map parameter
#define COMM_RQ_DMAP            0x200D  // request map datas

// setup commands
#define COMM_SET_HELLO          0x3001  // check communication with robot
#define COMM_SET_SPEED          0x3003  // setup robot driving speed
#define COMM_SET_EVENT          0x3005  // select Error Event mode
#define COMM_SET_RESET          0x3006  // reset error state

#define COMM_SET_CL_ALARM       0x3007  // clear alarm state
#define COMM_SET_RSERVO         0x3008  // servo on/off
#define COMM_SET_START          0x3009  // external start
#define COMM_SET_RMJS           0x300A  // master job select
#define COMM_SET_STATION        0x300B  // setting station data
#define COMM_SET_WAFER          0x300C  // Wafer state on/off
#define COMM_SET_CONNECT        0x300D  // EtherCAT Connect
#define COMM_SET_DOOROPEN       0x300E  // Door Open Siganl
#define COMM_SET_DOORCLOSE      0x300F  // Door Close Signal
#define COMM_SET_MAP            0x3010  // set map operation parameter

#define COMM_EX_TEST            0x4001  // test command
*/

#define DEF_SIZE_COMMBUFF       30
#define DEF_MAXLENGTH_COMM      200

//enum SERVER_ERR{
//    SE_WATCHDOG,    SE_ILLEGAL_COMM
//};

//struct ST_COMM{
//    int id;
//    QString command;
//    int paramSize;
//    int retId;
//};

struct ST_WATCHDOG{
    int commIndex;
    int waitTime;
    int remainTime;
};

struct ST_RESPONSE{
    int id;
    QStringList params;
    int remainTime;
};

//struct ST_SERVO{
//    bool isCheckOn;
//    int waitTime;
//    int remainTime;
//    QStringList params;
//};

//struct ST_ERR_RESET{
//    int waitTime;
//    int remainTime;
//    QStringList params;
//};

struct ST_INIT_TIMER{
    int remainTime;
    QStringList params;
};

class comm_interface : public QObject{

public:
    virtual ~comm_interface(){}
    virtual bool startListen(int port) = 0;
    virtual void stopListen() = 0;
    virtual void setWatchdogTime(int mSec) = 0;

signals:
    virtual void writeLog(const QString &log, const LOG_TYPE &type) = 0;
};

Q_DECLARE_INTERFACE(comm_interface, "Communication Interface")

#endif // COMM_INTERFACE

