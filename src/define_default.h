#ifndef DEFINE_DEFAULT
#define DEFINE_DEFAULT

#include "corerobotdefine.h"
#include "define_robotconfig.h"
#include "define_macro.h"
#include "define_variable.h"

#include <QVector>

//240502 jylee tp dryrun mode
#define DEF_TP_DRYRUN_MODE

#define PROTECT_SINGULAR            //2024_02_14_shha PROTECT_SINGULAR
//2024_07_15_shha protect_singular2
#ifdef PROTECT_SINGULAR
#define PROTECT_SINGULAR2
#endif

//2024_10_02_shha mapping_data_transfer_mode
//#define MAPPING_DATA_TRANSFER_MODE
/****************************************************
       ========== Version method ==========
            = first code : customer =
 * J1 : JUSUNG
 * T1 : TES
 * I1 : 원익 IPS
 * E1 : 유진테크
 * W1 : 우원기술
 * G1 : 기가레인
 * B1 : 바코솔루션
 * E2 : ESOL
 * P1 : PSK	SV
 * M1 : MATTSON
 * A1 : AP SYSTEM
 * A2 : AVACO
 * D1 : DIT
 * UD : 미확정, 개발, 임시
 * B2 : BEST
****************************************************/
#define JUSUNG      "J1"
#define TES         "T1"
#define WONIK       "I1"
#define EUGENE      "E1"
#define WOOWON      "W1"
#define GIGALANE    "G1"
#define BACO        "B1"
#define BEST        "B2"
#define TEL         "T2"
#define VM          "V1"

/****************************************************
            = second code : robot type =
 * VQ : VACTRA-Q
 * VD : VACTRA-D(동축구조)
 * V2 : VACTRA 2.0
 * VS : VACTRA 2.0 SP(동축구조)
 * WT : WTR
 * LT : LTR
 * PI : PINACLE ROBOT
 * AS : ATM SCARA ROBOT
 * VS : VACCUM SCARA ROBOT
****************************************************/
#define VACTRA_Q        "VQ"
#define VACTRA_D        "VD"
#define VACTRA_2_0      "V2"
#define VACTRA_2_0_SP   "VS"
#define WTR             "WT"
#define LTR             "LT"
#define PINACLE         "PI"
#define ATM_SCARA       "AS"
#define VACCUM_SCARA    "VS"

/****************************************************
    = 3rd, 4th code : Endeffector, Variable hand
****************************************************/
//Tool Type
#define GRIP    1
#define PASSIVE 0

#define CURRENT_ROBOT   ROBOT_NO_ATRA_SV          //ROBOT_NO_ATRA_SC, ROBOT_NO_ATRA_SV, ROBOT_NO_VACTRA_ORBIT
#define ROBOT_TYPE      ATM_SCARA                 //로봇 타입 : ATM_SCARA, VACCUM_SCARA. . .
#define TOOL_TYPE       PASSIVE                   //PASSIVE, GRIP
#define CUSTOMER        EUGENE                    //EUGENE, JUSUNG, WONIK

////variable hand/grip/passive
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    #define TOOL_VER "V"
#else
    #if TOOL_TYPE == GRIP
        #define TOOL_VER "G"
    #else
        #define TOOL_VER "P"
    #endif
#endif

//robot ver
#define ROBOT_VER ROBOT_TYPE TOOL_VER

//////////////////////////////////////////////////////////////////////////
//UI Ver, DATE
#define UI_VER  "_1.00.61"
#define DATE_VER    "_260515-1"
#define SW_VERSION UI_VER DATE_VER
//#define EUGENE_FALCON_EFEM_DUMMY_CASSETTE

//#define RAON_UI_VER CUSTOMER ROBOT_VER SW_VERSION //VersionHistory.h
//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
/*
 (000000).(00).(00).(00)
     1      2    3    4

 (ROBOT NAME) (000000)
       5          6

 UI Version
 1. Date
 2. Major Changed
 3. Middle Changed
 4. Debuging or Small add
 5. Robot Name
 6. Robot Version
 */

#define IS_DRY_RUN                  0

#if (IS_DRY_RUN != 1)
#define DEF_IS_IO                   // means if is IO port
#define DEF_IS_GRIP                 // means grip switch readed
#endif

#define DEF_AUTO_DO                 // means set DO automaticaly
#define DEF_SERVER_IN_TP            // means coreServer is also in T/P

#define DEF_LOG_SDCARD              // means log save at sdcard

// Motor Driver Model
#define MOTOR_DRIVER_PANASONIC      0
#define MOTOR_DRIVER_SERVOTRONIX    1

#define CURRENT_MOTOR_DRIVER        MOTOR_DRIVER_PANASONIC

// security category ================================================

//*** monitor
#define SECU_MONITOR_IO             0x00000001
#define SECU_MONITOR_SYSTEMLOG      0x00000002
#define SECU_MONITOR_ERRORLOG       0x00000004
#define SECU_MONITOR_COMMLOG        0x00000008
#define SECU_MONITOR_TORQUE         0x00000010
#define SECU_MONITOR_SPEED          0x00000020
#define SECU_MONITOR_DRIVER         0x00000040
#define SECU_MONITOR_OVERLOAD       0x00000080
#define SECU_MONITOR_COUNT          0x00000100
#define SECU_MONITOR_AWC            0x00000200
#define SECU_MONITOR_DRIVER_ERROR   0x10000000

//*** job
#define SECU_JOB_JOG                0x00000400
#define SECU_JOB_STATION            0x00000800
#define SECU_JOB_AWCTEACH           0x00001000
#define SECU_JOB_MACROEDIT          0x00002000
#define SECU_JOB_DATA               0x00004000
#define SECU_JOB_PICKPLACE          0x00008000
#define SECU_JOB_GENERALMOTION      0x00010000
#define SECU_JOB_PTOP               0x00020000
#define SECU_JOB_CYCLERUN           0x00040000

//*** parameter
#define SECU_PARAM_ROBOTPARAM       0x00080000

//*** setup
#define SECU_SETUP_SECULEVEL        0x00100000
#define SECU_SETUP_TIMESETUP        0x00200000
#define SECU_SETUP_IOMANAGER        0x00400000
#define SECU_SETUP_ZEROING          0x00800000
#define SECU_SETUP_MULTITURN        0x01000000
#define SECU_SETUP_TORQUELIMIT      0x02000000
#define SECU_SETUP_INTERLOCK        0x04000000
#define SECU_SETUP_ACTUALTIME       0x08000000

//*** all
#define SECU_DEVELOPER              0x80000000

//===================================================================

// User param =========================================================================
#define DEF_UP_USERPARAM            "userparam"
#define DEF_UP_CLIENT               "client"
#define DEF_UP_IO_INFO              "io_info"
#define DEF_UP_IO_SYSIO             "system_io"
#define DEF_UP_COMM_HOST            "comm_host"
#define DEF_UP_AXISPARAM            "axis_param"

#define DEF_UP_PATH_CLIENT          DEF_UP_USERPARAM "/" DEF_UP_CLIENT "s"
#define DEF_UP_PATH_ROBOTNAME       DEF_UP_USERPARAM "/RBT_%1"
#define DEF_UP_PATH_IO_INFO         DEF_UP_PATH_ROBOTNAME "/" DEF_UP_IO_INFO "s"
#define DEF_UP_PATH_SYS_IO          DEF_UP_PATH_ROBOTNAME "/" DEF_UP_IO_SYSIO "s"
#define DEF_UP_PATH_AXISPARAM       DEF_UP_PATH_ROBOTNAME "/" DEF_UP_AXISPARAM "s"
#define DEF_UP_PATH_COMMHOST        DEF_UP_USERPARAM "/" DEF_UP_COMM_HOST "s"
#define DEF_UP_PATH_TCP             DEF_UP_PATH_COMMHOST "/tcp"

#define DEF_VIEWDIO_STR_INOUT       "InOut"
#define DEF_VIEWDIO_STR_PORT        "Port"
#define DEF_VIEWDIO_STR_NAME        "Name"
#define DEF_VIEWDIO_STR_CONTACT     "Contact"
#define DEF_VIEWDIO_STR_CATEGORY    "Category"
#define DEF_VIEWDIO_STR_MAINNAME    "MainName"
#define DEF_VIEWDIO_STR_MAINVEIW    "Mainview"
#define DEF_VIEWDIO_STR_ID          "ID"

#define DEF_PASS_LENGTH_UNDEF       0
#define DEF_PASS_LENGTH_LEV1        3
#define DEF_PASS_LENGTH_LEV2        4
#define DEF_PASS_LENGTH_LEV3        5
//=====================================================================================

// config file decode =======================================================

#define DEF_CONF_ROBOTNAME          "ROBOT_NAME"
#define DEF_CONF_AXISNAMES          "JOG_JOINT_LABEL"
#define DEF_CONF_TAXISNAMES         "JOG_TRANS_LABEL"

#define DEF_CONF_AXISCOUNT          "AXIS_COUNT"
#define DEF_CONF_AXISTYPE           "AXIS_TYPE"
#define DEF_CONF_UAXISCOUNT         "UC_SIZE"

#define DEF_CONF_AXIS_TYPE          "AXIS_TYPE"
#define DEF_CONF_AXISPPR            "AXIS_PPR"
#define DEF_CONF_AXIS_RPM           "AXIS_RPM"
#define DEF_CONF_AXIS_GEAR          "AXIS_GEAR"
#define DEF_CONF_AXIS_LIMIT_PLUS    "AXIS_LIMITP"
#define DEF_CONF_AXIS_LIMIT_MINUS   "AXIS_LIMITM"
#define DEF_CONF_AXIS_ACCTIME       "AXIS_ACCTIME"
#define DEF_CONF_AXIS_MSPEED        "AXIS_MSPEED"
#define DEF_CONF_AXIS_MACCTIME      "AXIS_MACCTIME"

#define DEF_CONF_UAXISNAMES         "UC_JOINT_LABEL"
#define DEF_CONF_UAXISTYPE          "UC_ANGULAR"

#define DEF_CONF_VAXIS_ENABLE       "VA_ENABLE"
#define DEF_CONF_VAXIS_COUNT        "VA_COUNT"
#define DEF_CONF_VAXIS_TYPE         "VA_TYPE"
#define DEF_CONF_VAXIS_SPEED        "VA_SPEED"
#define DEF_CONF_VAXIS_ACCTIME      "VA_ACCTIME"
#define DEF_CONF_VAXIS_MSPEED       "VA_MSPEED"
#define DEF_CONF_VAXIS_MACCTIME     "VA_MACCTIME"
#define DEF_CONF_VAXIS_LIMIT_PLUS   "VA_LIMITP"
#define DEF_CONF_VAXIS_LIMIT_MINUS  "VA_LIMITM"

// ========================================================================

// SYSTEM I/O ==============================================================

#define SYSTEM_IO_INPUT_EMS_STATUS      "EMS_STATUS"
#define SYSTEM_IO_INPUT_EXT_EMS_STATUS  "EXT_EMS_STATUS"
#define SYSTEM_IO_INPUT_DOOR_CLOSE      "DOOR_CLOSE"
#define SYSTEM_IO_INPUT_MANUAL      "MANUAL"
#define SYSTEM_IO_INPUT_REMOTE      "REMOTE"
#define SYSTEM_IO_INPUT_GRIP        "GRIP"
#define SYSTEM_IO_INPUT_MC_STATUS   "MC_STATUS"
#define SYSTEM_IO_INPUT_EMSMAIN     "EMS_MAIN"
#define SYSTEM_IO_INPUT_EMSHOST     "EMS_HOST"

#define SYSTEM_IO_OUTPUT_SERVOON    "SERVO_ON"
#define SYSTEM_IO_OUTPUT_HOME       "HOME"
#define SYSTEM_IO_OUTPUT_RUN        "RUN"
#define SYSTEM_IO_OUTPUT_ERROR      "ERROR"
#define SYSTEM_IO_OUTPUT_AUTO       "AUTO"
#define SYSTEM_IO_OUTPUT_EMERGENCY  "EMERGENCY"
#define SYSTEM_IO_OUTPUT_RESET      "RESET"

#define SYSTEM_IO_OUTPUT_SERVOON_LED    "LED_SERVO_ON"
#define SYSTEM_IO_OUTPUT_HOME_LED       "LED_HOME"
#define SYSTEM_IO_OUTPUT_RUN_LED        "LED_RUN"
#define SYSTEM_IO_OUTPUT_ERROR_LED      "LED_ERROR"
#define SYSTEM_IO_OUTPUT_AUTO_LED       "LED_AUTO"
#define SYSTEM_IO_OUTPUT_EMERGENCY_LED  "LED_EMERGENCY"

//old controller

//#define DEF_DMC_LED_SERVO           9
//#define DEF_DMC_LED_HOME            10
//#define DEF_DMC_LED_RUN             11
//#define DEF_DMC_LED_ERROR           12
//#define DEF_DMC_LED_AUTO            13
//#define DEF_DMC_LED_EMERGENCY       14

////#define DEF_DI_EMSMAIN              9
////#define DEF_DI_EMSHOST              10
//#define DEF_DI_EMSSAFE              11
//#define DEF_DI_MANUAL               14
//#define DEF_DI_REMOTE               15
//#define DEF_DI_GRIP                 16

//new controller

//#define DEF_DMC_LED_SERVO           9
//#define DEF_DMC_LED_HOME            10
//#define DEF_DMC_LED_RUN             11
//#define DEF_DMC_LED_ERROR           12
//#define DEF_DMC_LED_AUTO            0
//#define DEF_DMC_LED_EMERGENCY       13

//#define DEF_DMC_SYSIO_SERVO         1
//#define DEF_DMC_SYSIO_HOME          2
//#define DEF_DMC_SYSIO_RUN           3
//#define DEF_DMC_SYSIO_ERROR         4
//#define DEF_DMC_SYSIO_AUTO          0
//#define DEF_DMC_SYSIO_EMERGENCY     5
//#define DEF_DMC_SYSIO_RESET         14

////#define DEF_DI_EMSMAIN              9
////#define DEF_DI_EMSHOST              10
//#define DEF_DI_EMSSAFE              7
//#define DEF_DI_MANUAL               4
//#define DEF_DI_REMOTE               5
//#define DEF_DI_GRIP                 6

// =============================================================================

#define DEF_MAX_NUM_STATION         20
#define DEF_MAX_NUM_AXIS            10
#define DEF_DTP7_NUM_AXISKEY        5
#define DEF_ROBOT_SPEED_LOW         10
#define DEF_ROBOT_SPEED_MID         50
#define DEF_ROBOT_SPEED_HIGH        100

enum MACRO_STATUS{
    MACRO_READY,
    MACRO_RUNNING,
    MACRO_PAUSE,
    MACRO_UNKNOWN
};

enum LOGIN_LEVEL{
    LOG_OUT,
    LEVEL_1,
    LEVEL_2,
    LEVEL_3,
    DEVELOPER
};

enum IO_CATEGORY{
    ROBOT,
    SYSTEM,
    EXTERNAL,
    CATE_NONE,
    CATE_ALL
};

struct DIO{
    bool isInput;
    unsigned int port;
    QString name;
    bool isAcon;
    IO_CATEGORY ctgry;
    QString mainName;
    bool isView;

    bool operator <(const DIO &o) const{
        if(isInput == o.isInput){
            return port < o.port;
        }
        else{
            return isInput;
        }
    }

    bool operator ==(const DIO &o) const
    {
        return (isInput == o.isInput) && (port == o.port);
    }
};

struct AXIS_INFO{
    CNR_TEACH_COORDINATE coord;
    int id;
    int pos;
    QString name;
    QString unit;
};

enum SYSTEM_IO{
    IN_EMS_STATUS,  IN_EXT_EMS_STATUS,  IN_DOOR_CLOSE,
    IN_MAUNAL,  IN_REMOTE,  IN_GRIP,    IN_MC_STATUS,     IN_EMSMAIN,
    IN_EMSHOST, OUT_SERVOON,    OUT_HOME,   OUT_RUN,    OUT_ERROR,
    OUT_AUTO,   OUT_EMERGENCY,  OUT_RESET,  OUT_LED_SERVOON,
    OUT_LED_HOME,   OUT_LED_RUN,    OUT_LED_ERROR,  OUT_LED_AUTO,
    OUT_LED_EMERGENCY
};

struct IO_info{
    SYSTEM_IO id;
    bool isInput;
    int port;
    QString name;
};

enum SPEED_MAP //2025_01_23_shha SpeedTable
{
    LOW_SPEED,
    MID_SPEED,
    HIGH_SPEED
};

struct AxisLimits
{
    double dNegLimit[10];
    double dPosLimit[10];
};

struct TorqueParameter
{
    bool bOn;
    double dTolerance;
};

struct TorqueLimit
{
    QVector<AxisLimits> stAxes;
    TorqueParameter stParam;
};

#endif // DEFINE_DEFAULT
