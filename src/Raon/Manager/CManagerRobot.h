#ifndef CMANAGERROBOT_H
#define CMANAGERROBOT_H

#include <QObject>
#include <QTimer>
#include <QDebug>
#include <QString>
#include <QStringList>
#include <QMap>
#include "../../define_default.h"

#if CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G || \
    CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P || \
    CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P || \
    CURRENT_ROBOT == ROBOT_NO_ATRA_SV         || \
    CURRENT_ROBOT == ROBOT_NO_ATRA_SC         ||\
    CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT
    #include "../../systemstatus.h"
#else
    #include "../../system_status.h"
#endif

#if CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G          || \
    CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P          || \
    CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300         || \
    CURRENT_ROBOT == ROBOT_NO_VACTRA_PINNACLE       || \
    CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT          || \
    CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT_PLUS     || \
    CURRENT_ROBOT == ROBOT_NO_VACTRA_PINNACLE_PLUS  || \
    CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P       || \
    CURRENT_ROBOT == ROBOT_NO_ATRA_SV               || \
    CURRENT_ROBOT == ROBOT_NO_ATRA_SC
    #define DEF_CONF_ARM_LENGTH     "CPARAM_L"
    #define DEF_CONF_TOOL_LENGTH    "CPARAM_TOOL"
#else
    #define DEF_CONF_ARM_LENGTH     "CPARAM_L1"
    #define DEF_CONF_TOOL_LENGTH    "CPARAM_TOOL"
#endif



#define SINGULARITY 50

//2024_07_15_shha
#ifdef PROTECT_SINGULAR2
    #define T_OFFSET    (90)
    #define SAMPLINGTIME    0.001
#endif




//2023_11_23_shha
const int JogKeyMap[10][2] = { {65, 66},   //axis 1
                               {67, 68},   //axis 2
                               {69, 70},   //axis 3
                               {71, 72},   //axis 4
                               {73, 74},   //axis 5
                               {75, 76},   //axis 6
                               {77, 78},   //axis 7
                               {79, 80},   //axis 8
                               {81, 82},   //axis 9
                               {83, 84} };//axis 10

typedef struct LEFT_KEY
{
    bool Keypad_DEADMAN;
    bool Keypad_UP;
    bool Keypad_DOWN;
    bool Keypad_LEFT;
    bool Keypad_RIGHT;
    bool Keypad_COORD;
    bool Keypad_SERVO;
    bool Keypad_ERROR;
}LEFTKEY;

typedef struct RIGHT_KEY
{
    bool JogOn;
    int  AxisJogKey[DEF_MAX_NUM_AXIS];  //-1: minus, 0:jog stop, 1:plus
}RIGHTKEY;

typedef struct SERVO
{
    float fDrvTemp;
    float fMoTemp;
    float fLoad;

    int iErrCode;
    int iWrnCode;

    int iStatus;
};

typedef struct ROBOT_INFO
{

    /*****************SHHA****************
     * 2023_11_23_shha
     *************************************/
    /////////status////////
    //tp key
    LEFTKEY LeftKey;
    RIGHTKEY RightKey;

    //cur pos
    float fCurJnt[DEF_MAX_NUM_AXIS];
    float fCurXyz[DEF_MAX_NUM_AXIS];

    //robot status bit
    bool Moving;
    bool Singularity;    

    //servo, motor status
    SERVO stServo;

    //////////param//////////
    QString RobotName;

    float ArmLength; //
    float ToolLength;
    float RLimit[2];   //[0] : min, [1]:max
    float TLimit[2];   //[0] : min, [1]:max

    bool bProtectRLimitEnable;
    bool bProtectTLimitEnable;

    QMap<QString, QStringList> robotConfig;
    CNR_TEACH_COORDINATE eCoordinate;

    QMap<SPEED_MAP, int> MainSpeedTable; //2025_01_23_shha SpeedTable

    ROBOT_INFO()
    {
        Init();
    }

    void Init()
    {
        float RLimit[2] = {0.0, 0.0};   //[0] : min, [1]:max
        float TLimit[2] = {0.0, 0.0};   //[0] : min, [1]:max

        bool bProtectRLimitEnable = false;
        bool bProtectTLimitEnable = false;
    }

    //2024_07_15_shha
    int ArmForm;    //[0] : Left, [1] : Right
    float fCurBase[DEF_MAX_NUM_AXIS];   //[0]:X(mm), [1]:Y(mm), [2]:Z(mm), [3]:W1(deg), [4]:W2(deg)

    float base_x;
    float base_y;

    float tool_x;
    float tool_y;
    float tool_t;


    float BaseJogVel;   //mm/s
    float BaseJogAt;    //time
    float BaseJogAcc;   //mm/s^2

    float physicalJoint[DEF_MAX_NUM_AXIS];
    float RobotAngle[DEF_MAX_NUM_AXIS];     //[0]:Z(mm), [1]:Link1(deg), [2]:Link2(deg), [3]:W1(deg), [4]:W2(deg)
    //end 2024_07_15_shha

    /*************************************/
}ROBOTINFO;

class CManagerRobot
{
    //Q_OBJECT
private:    
    /****************************shha private****************************/
    //2023_11_23_shha Jog_Info   
    bool UpdateJogState();  //2023_11_23_shha
    bool UpdateMovingState(); //2023_11_23_shha
    bool UpdateToolLimit();
    bool UpdateRLimit();
    bool UpdateSingularState();
    void UpdateLeftKey(char key, char type);
    float UpdateRadius();

    //2024_01_09_Shha
    void UpdatePos();
    void UpdateRightKey(char key, char type);

    void setSingularFlag(bool flag);
    void decodeRobotConfig();


    //Used in systemstatus class
    friend class SystemStatus;
    void UpdateRobotStatus();
    void UpdateCoord(CNR_TEACH_COORDINATE eCoord);

public:     
    CManagerRobot();
    ~CManagerRobot();
    void ParaInit();

    /*****************shha Public************/
    //2023_11_23_shha Jog_Info
    bool getMovingState();
    void getAxisJogState(int *AxisJogKey);
    bool getJogOn();
    void InsertKeyValue(char key, char type);

    //2024_01_09_shha Jog_Info
    float* getCurJnt();
    float* getCurXyz();

    //2024_01_09_shha singularity
    bool getCurSingularCond();
    float* getParamRLimit();
    float* getParamToolLimit();
    void SetParamRLimit(float* val);
    void SetParamToolLimit(float *val);
    /****************************************/    


    /******************************************************************
    //2024_07_15_shha protect_singular2 start
    *******************************************************************/
#ifdef PROTECT_SINGULAR2
    bool r_recheck();
    bool t_recheck();
    int TooltoBase(float *tool, float *base);
    int getJogMovingDistance(float* cur, float *target);//X,Y Coord
#endif
    /******************************************************************
    //end 2024_07_15_shha protect_singular2
    *******************************************************************/

};

extern ROBOT_INFO robot_info;
extern CManagerRobot RobotManager;

#endif // CMANAGERROBOT_H
