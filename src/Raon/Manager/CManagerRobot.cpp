#include "CManagerRobot.h"


ROBOT_INFO robot_info;
CManagerRobot RobotManager;

CManagerRobot::CManagerRobot()
{   
    //ParaInit();
}

CManagerRobot::~CManagerRobot()
{

}

/**
* @brief  test doxygen hahaha
* @details Unidentified
* @author shha
* @param no param
* @return no return
*/
void CManagerRobot :: ParaInit()
{
    decodeRobotConfig();
    robot_info.RobotName = robot_info.robotConfig[DEF_CONF_ROBOTNAME].front();

#ifdef PROTECT_SINGULAR2
    //2024_07_15_Shha
    robot_info.ArmLength = robot_info.robotConfig[DEF_CONF_ARM_LENGTH].back().toFloat();
    robot_info.ToolLength = robot_info.robotConfig[DEF_CONF_TOOL_LENGTH].back().toFloat();
    robot_info.BaseJogVel = robot_info.robotConfig["W_MSPEED"].front().toFloat();
    robot_info.BaseJogAt = robot_info.robotConfig["W_MACCTIME"].front().toFloat();
    robot_info.BaseJogAcc = robot_info.BaseJogVel / robot_info.BaseJogAt;

    //qDebug(">>>>>>>>>>>>>> %s [BaseJog] Max Vel %f, At %f, Acc %f\n", Q_FUNC_INFO, robot_info.BaseJogVel, robot_info.BaseJogAt, robot_info.BaseJogAcc);
    //robot_info.
#endif

    //2025_01_23_shha SpeedTable
    robot_info.MainSpeedTable[LOW_SPEED] = 10;
    robot_info.MainSpeedTable[MID_SPEED] = 50;
    robot_info.MainSpeedTable[HIGH_SPEED] = 100;
}

void CManagerRobot :: UpdateRobotStatus()
{
    UpdateMovingState();        //2024_01_09_shha
    UpdatePos();                //2024_01_09_shha
    UpdateSingularState();      //2024_01_09_shha
}

/**********************************************************************************
 * Update Jog Info
 * shha
 * type : 6 -> press, 7 -> release
 *  * enum ENUM_DTPH_KEYPAD
    DTPH_KEYPAD_LEFT = 18,
    DTPH_KEYPAD_UP,    //19
    DTPH_KEYPAD_RIGHT, //20
    DTPH_KEYPAD_DOWN,  //21
    DTPH_KEYPAD_F6 = 53, //Coord
    DTPH_KEYPAD_F7,  //54 //error
    DTPH_KEYPAD_F8,  //55 //servo
***********************************************************************************/
void CManagerRobot::UpdateRightKey(char key, char type)//privated
{
    char i=0, axis=-1, JogOnFlag=0;

    //qDebug("CManagerRobot::UpdateRightKey >>> %d, %d", key, type);

    if(key < 65 || key > 84) return;
    for(i=0; i < DEF_MAX_NUM_AXIS; i++)
    {
        if(key == JogKeyMap[i][0] || key == JogKeyMap[i][1])
        {
            axis=i;
            break;
        }
    }

    if(axis<0) return;
/*****************************************
 * Jog Val : 0 -> Stop, -1 -> (-) dir, +1 -> (+) dir
 *****************************************/
    if(type==6)
    {
        if(key%2) robot_info.RightKey.AxisJogKey[axis]=-1; //- dir
        else robot_info.RightKey.AxisJogKey[axis]=1;//+ dir

        //qDebug("CManagerRobot::UpdateRightKey axis %d>>> %d, %d, %d", axis, key, robot_info.RightKey.AxisJogKey[axis], type);
    }
    else robot_info.RightKey.AxisJogKey[axis]=0;//stop, released
}

// key pressed : 6, key released : 7
void CManagerRobot::UpdateLeftKey(char key, char type)//privated
{
    if(type==6 && key>17)
    {
        //qDebug("CManagerRobot::UpdateLeftKey >>> %d, %d", key, type);

        switch(key)
        {
            //dir
            case 18: robot_info.LeftKey.Keypad_LEFT = key; break;
            case 19: robot_info.LeftKey.Keypad_UP = key;   break;
            case 20: robot_info.LeftKey.Keypad_RIGHT = key; break;
            case 21: robot_info.LeftKey.Keypad_DOWN = key; break;

            //coord
            case 53: robot_info.LeftKey.Keypad_COORD = key; break;

            //error
            case 54: robot_info.LeftKey.Keypad_ERROR = key; break;

            //servo
            case 55: robot_info.LeftKey.Keypad_SERVO = key; break;

            default: break;
        }
    }

}

bool CManagerRobot::UpdateJogState()//privated
{
    int i=0;

    for(i=0; i < DEF_MAX_NUM_AXIS; i++)
    {
        if( abs(robot_info.RightKey.AxisJogKey[i]) == 1 ) return true;
    }
    return false;
}

//2023_11_23_shha
bool CManagerRobot::UpdateMovingState() //privated
{
    robot_info.Moving =  nrobo->isMoving();
    return robot_info.Moving;
}

//2023_11_23_shha
bool CManagerRobot::getMovingState() //Public
{
    return UpdateMovingState();
}

//2023_11_23_shha
bool CManagerRobot::getJogOn()//public
{
    return UpdateJogState();
}

//2023_11_23_shha
void CManagerRobot::getAxisJogState(int *AxisJogKey)//public
{
    for(int i=0; i < DEF_MAX_NUM_AXIS; i++)
        AxisJogKey[i] = robot_info.RightKey.AxisJogKey[i];
}

//2023_11_23_shha
void CManagerRobot::InsertKeyValue(char key, char type) //public
{
    if(key < 65 || key > 84) UpdateLeftKey(key, type);      //LEFT KEY
    else UpdateRightKey(key, type);                         //Right Key (JOG)
}


void CManagerRobot::UpdatePos() //private
{
    float *Jnt;
    float *Xyz;

    Jnt = nrobo->getCurJoint();                 //[0]:z, [1]:t, [2]:r, [3]:L, [4]:U
    Xyz = nrobo->getCurTrans();                 //[0]:x, [1]:y, [2]:z

    for(int i=0; i < DEF_MAX_NUM_AXIS; i++)
    {
        robot_info.fCurJnt[i] = Jnt[i];
        robot_info.fCurXyz[i] = Xyz[i];        
    }

    //////////////////////////////////////////////////////////////////////////
    //2024_07_15_shha
    //Physical => Base => Tool
    //2024_07_15_shha
#ifdef PROTECT_SINGULAR2
    float *physicalJoint;
    float link1, link2, w1, w2;
    float rad_t;
    float base_x,base_y;
    float tool_x, tool_y;
    float ArmLength, ToolLeng;
    float x0, y0, x1, y1, x2, y2, x, y;
    int master;

    float tool[DEF_MAX_NUM_AXIS], base[DEF_MAX_NUM_AXIS];
    //end 2024_07_15_shha

    //2024_07_15_shha
    physicalJoint = nrobo->getPhysicalJoint(); //[0]:z, [1]:link1, [2]:link2, [3]:w1, [4]:w2
    ArmLength = robot_info.ArmLength;
    ToolLeng = robot_info.ToolLength;

    //
    rad_t = Jnt[1] * DTOR;
    base_x = Jnt[2] * cos(rad_t);
    base_y = Jnt[2] * sin(rad_t);
    //end 2024_07_15_shha

    for(int i=0; i < DEF_MAX_NUM_AXIS; i++)
        robot_info.physicalJoint[i] = physicalJoint[i];

    robot_info.RobotAngle[0] = physicalJoint[0];    //Z axis

    //j2 1 Link
    robot_info.RobotAngle[1] = link1 = physicalJoint[1];
    rad_t = link1 * DTOR;
    x0 = ArmLength * cos(rad_t);
    y0 = ArmLength * sin(rad_t);
    //

    //j3 2 Link
    if(physicalJoint[2]>0) link2 = physicalJoint[2] - 180;
    else link2 = physicalJoint[2] + 180;

    robot_info.RobotAngle[2] = link2;
    rad_t = ( link2 + link1 ) * DTOR;
    x1 = ArmLength * cos(rad_t);
    y1 = ArmLength * sin(rad_t);

    x = x0 + x1;
    y = y0 + y1;

    robot_info.base_x = x;
    robot_info.base_y = y;


    //w1 tool : low
    if(physicalJoint[3]>0) w1 = physicalJoint[3] - 180;
    else w1 = physicalJoint[3] + 180;
    robot_info.RobotAngle[3] = w1;

    //w2 tool : low
    if(physicalJoint[4]>0) w2 = physicalJoint[4] - 180;
    else w2 = physicalJoint[4] + 180;
    robot_info.RobotAngle[4] = w2;

    //tool coord
    nrobo->MA_getMasterArm(master);

    if(master==0)
        rad_t = ( link2 + link1 + w1 ) * DTOR;
    else
        rad_t = ( link2 + link1 + w2 ) * DTOR;

    x2 = ToolLeng * cos(rad_t);
    y2 = ToolLeng * sin(rad_t);
    tool_x = x + x2;
    tool_y = y + y2;

    robot_info.tool_x = tool_x;
    robot_info.tool_y = tool_y;
    robot_info.tool_t = rad_t * RTOD;

    //if( physicalJoint[2] > 0) robot_info.ArmForm = 0;      //LEFT
    //else if( physicalJoint[2] < 0) robot_info.ArmForm = 1; //RIGHT
    //else if(physicalJoint[2] == 0 || physicalJoint[2] == 180) robot_info.ArmForm = -1;

    if( link2 < 0 && link2 > -180) robot_info.ArmForm = 0;     //LEFT
    else if( link2 > 0 && link2 < 180) robot_info.ArmForm = 1; //RIGHT
    else robot_info.ArmForm = -1;                    //singularity


    tool[0] = tool_x;
    tool[1] = tool_y;
    tool[2] = 0;
    tool[3] = robot_info.fCurXyz[3] + T_OFFSET;
    tool[4] = robot_info.fCurXyz[4] + T_OFFSET;
    TooltoBase(tool, base);
    //qDebug("CManagerRobot::UpdatePos() link %f , tool %f >>>> [X]%f, %f, %f [Y]%f, %f, %f, ArmFORM %d(%f), Trans %f, %f\n", ArmLength, ToolLeng,base_x, x, base[0], base_y, y, base[1], robot_info.ArmForm, link2, tool_x, tool_y);
    //end 2024_07_15_shha
#endif
}

float CManagerRobot::UpdateRadius()
{
    int ret, master_arm;
    float *joint, r;

    joint = getCurJnt();
#if CURRENT_ROBOT == ROBOT_NO_VACTRA_PINNACLE ||    \
    CURRENT_ROBOT == ROBOT_NO_VACTRA_PINNACLE_PLUS  \    

    ret = nrobo->MA_getMasterArm(master_arm);
    switch(master_arm)
    {
        case 0: case 1:
            r = fabs(joint[2]); break;
        case 2: case 3:
            r = fabs(joint[5]); break;
    }
#else
    r = fabs(joint[2]);
    //qDebug("%s r => %f", Q_FUNC_INFO, r);
#endif

    return r;
}

bool CManagerRobot::UpdateToolLimit()//tool spacing
{
    bool ret=false;
    float *joint;
    float range[2];
    float cur_hint;

    if(robot_info.bProtectTLimitEnable!=true)
        return false;

    nrobo->MA_getHint(0, cur_hint);
#if CURRENT_ROBOT == ROBOT_NO_VACTRA_PINNACLE       || \
    CURRENT_ROBOT == ROBOT_NO_VACTRA_PINNACLE_PLUS
        ret = false;
#elif   CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G      || \
        CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P      || \
        CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300     || \
        CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT      || \
        CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT_PLUS || \
        CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P   || \
        CURRENT_ROBOT == ROBOT_NO_ATRA_SV || CURRENT_ROBOT == ROBOT_NO_ATRA_SC

    //dual scara
    if(robot_info.eCoordinate!=CNR_TC_TOOL)ret = false;
    else
    {
        joint = getCurJnt();

        if( ( ( fabs(joint[3] - joint[4]) < robot_info.TLimit[0] ) ||
             ( fabs(joint[3] - joint[4]) > robot_info.TLimit[1]) ) &&
                (int)cur_hint==4 )
        {
            //qDebug("SystemStatus::UpdateToolLimit() >>> %f, %f, %f", joint[3], joint[4], fabs(joint[3] - joint[4]));
            ret = true;
        }

    }
#else
    ret = false;
#endif

    return ret;
}

bool CManagerRobot::UpdateRLimit()//radius
{
    bool ret=false;
    float *joint;
    float range[2];
    float cur_hint;

    float  r;
    float *RLimit, *TLimit ;
    int coord;
    float *jnt;

    if(robot_info.bProtectRLimitEnable!=true)
        return false;

    r = UpdateRadius();
    RLimit = getParamRLimit();

    if( r < RLimit[0] || r > RLimit[1] ) //Z
        ret = true;

    //if(ret ==true)
   //     qDebug("CManagerRobot::UpdateSingularState >>> ret %d, r %f, %f~%f", ret, r, RLimit[0], RLimit[1]);

    return ret;
}

bool CManagerRobot::UpdateSingularState()
{
    bool ret = false, JogKey[DEF_MAX_NUM_AXIS] = {false, };

    if( (UpdateRLimit()==true) || (UpdateToolLimit()==true)) //
    {
        ret = true;        
    }
    else
    {
        ret=false;
    }

    setSingularFlag(ret);    
    //if(ret ==true)
    //    qDebug("CManagerRobot::UpdateSingularState >>> ret %d, r %f, %f~%f", ret, r, RLimit[0], RLimit[1]);
    return ret;
}

float* CManagerRobot :: getParamRLimit()
{
    return robot_info.RLimit;
}

float* CManagerRobot :: getParamToolLimit()
{
    return robot_info.TLimit;
}

void CManagerRobot :: SetParamRLimit(float *val)
{
    robot_info.RLimit[0] = val[0];
    robot_info.RLimit[1] = val[1];
}

void CManagerRobot :: SetParamToolLimit(float *val)
{
    robot_info.TLimit[0] = val[0];
    robot_info.TLimit[1] = val[1];
}

void CManagerRobot :: setSingularFlag(bool flag)
{
    robot_info.Singularity=flag;
}

bool CManagerRobot :: getCurSingularCond()
{
    bool ret = true;
    if(robot_info.eCoordinate == CNR_TC_JOINT)
    {
        //qDebug("CManagerRobot :: getCurSingularCond() 000 >>> false");
        return false;
    }
    else
    {
        //qDebug("CManagerRobot :: getCurSingularCond() 111 >>> ???");

#ifdef PROTECT_SINGULAR2
        //2024_07_15_shha
        ret = UpdateSingularState();
        if(ret==true)
        {
            if(r_recheck()==false && t_recheck()==false)
                return false;
            else
                return true;
        }
        else
            return false;
        //end 2024_07_15_shha
#else
        return UpdateSingularState();
#endif
    }
    return ret;
}

float* CManagerRobot :: getCurJnt()
{
    return robot_info.fCurJnt;
}
float* CManagerRobot :: getCurXyz()
{
    return robot_info.fCurXyz;
}


void CManagerRobot :: UpdateCoord(CNR_TEACH_COORDINATE eCoord)
{
    robot_info.eCoordinate = eCoord;
}

void CManagerRobot::decodeRobotConfig()
{

    bool retVal = true;
    QStringList robotConf;
    QString key;
    QString value;
    QStringList valueList;
    bool isNewLine = false;

    int ret = nrobo->getRobotConf(robotConf);

    foreach(QString strLine, robotConf)
    {
        if(int coment = strLine.indexOf('#') > -1)
        {
            strLine.remove(coment, strLine.length() - coment);
        }

        if(!isNewLine)
        {
            QStringList elements = strLine.split('=');

            if(elements.size() > 1){
                key = elements[0].trimmed();
                //qDebug("CManagerRobot::decodeRobotConfig 000 >>> %s", key.toLocal8Bit().data());
                value = elements[1].trimmed();
            }
        }
        else
        {
            value = strLine.trimmed();
        }

        QStringList lineValues = value.split(',');

        isNewLine = false;

        foreach(QString val, lineValues){
            val = val.trimmed();

            if(val == "\\"){
                isNewLine = true;
            }
            else{
                valueList.append(val);
            }
        }

        if(!isNewLine)
        {
            robot_info.robotConfig.insert(key, valueList);
            //qDebug("CManagerRobot::decodeRobotConfig 111 >>> %s, %s", key.toLocal8Bit().data(), valueList.back().toLocal8Bit().data());

            valueList.clear();
            key = "";
            value = "";
        }

    }

}

/**********************************************************************************
//2024_07_15_shha protect_singular2 start
***********************************************************************************/
#ifdef PROTECT_SINGULAR2
bool CManagerRobot::r_recheck()
{
    float tool_target_pos[DEF_MAX_NUM_AXIS];
    float base[DEF_MAX_NUM_AXIS];
    float radius, cur_r;
    int type;
    bool ret=true;

    //get cur radius
    cur_r = sqrt( (robot_info.base_x*robot_info.base_x) + (robot_info.base_y*robot_info.base_y) );

    //check cur limit
    if(cur_r < robot_info.RLimit[0])        type=0;
    else if(cur_r > robot_info.RLimit[1])   type=1;
    else return false;

    int master;
    float rad_t;
    float toolLeng;
    float x, y;

    toolLeng = robot_info.ToolLength;
    ret= nrobo->MA_getMasterArm(master);

    getJogMovingDistance(robot_info.fCurXyz, tool_target_pos);
    //qDebug("%s[master %d] [tool] Cur %f, %f, %f, %f => %f, %f, %f\n", Q_FUNC_INFO, master, robot_info.fCurXyz[0], robot_info.fCurXyz[1], robot_info.fCurXyz[3], tool_target_pos[0], tool_target_pos[1], tool_target_pos[3]);
    //qDebug("%s[robot_info] [tool] Cur %f, %f, %f\n", Q_FUNC_INFO, robot_info.tool_x, robot_info.tool_y, robot_info.tool_t );

    //모니터 출력용
    //rad_t = ( tool_target_pos[3] + T_OFFSET ) * DTOR;
    //x = toolLeng * cos(rad_t);
    //y = toolLeng * sin(rad_t);
    //

    TooltoBase(tool_target_pos, base);
    //qDebug("%s dx %f, dy %f\n", Q_FUNC_INFO, x, y);
    //qDebug("%s [base] Cur %f, %f => %f, %f\n", Q_FUNC_INFO, robot_info.base_x, robot_info.base_y, base[0], base[1]);

    radius = sqrt( (base[0]*base[0]) + (base[1]*base[1]));  //target
    //qDebug("%s [radius] Cur %f => %f\n", Q_FUNC_INFO, cur_r, radius );

    if(type == 0)
    {
        if(radius > cur_r) return false;
        else
            return true;
    }
    else
    {
        if(radius < cur_r) return false;
        else
            return true;
    }

}

bool CManagerRobot::t_recheck()
{
    int type; //[0]:min limit check, [1]:max limit check
    float cur_t;

    cur_t = fabs(robot_info.fCurJnt[3] - robot_info.fCurJnt[4]);

    //qDebug("%s [Tool] Cur_t %f, key %d, limit [min]%f, [max]%f \n", Q_FUNC_INFO, cur_t, robot_info.RightKey.AxisJogKey[2], robot_info.TLimit[0], robot_info.TLimit[1]);

    //check cur limit
    if(cur_t < robot_info.TLimit[0])        type=0;
    else if(cur_t > robot_info.TLimit[1])   type=1;
    else
        return false;

    if(type == 0)
    {
        if(robot_info.RightKey.AxisJogKey[2] < 0 )
            return true;
        else
            return false;
    }
    else
    {
        if(robot_info.RightKey.AxisJogKey[2] > 0 )
            return true;
        else
            return false;
    }

}

int CManagerRobot :: TooltoBase(float *tool, float *base)
{
    int ret, master;
    float rad_t;
    float toolLeng;
    float x, y;

    toolLeng = robot_info.ToolLength;
    //ret= nrobo->MA_getMasterArm(master);

    rad_t = ( tool[3] + T_OFFSET ) * DTOR;
    x = toolLeng * cos(rad_t);
    y = toolLeng * sin(rad_t);

    base[0] = tool[0] - x;  //x
    base[1] = tool[1] - y;  //y
    base[2] = tool[2];      //z
    base[3] = robot_info.fCurXyz[3] + T_OFFSET; //tool[3];      //w1
    base[4] = robot_info.fCurXyz[4] + T_OFFSET; //tool[4];      //w2

    //qDebug(">>>>>>>>> %s dX %f, dY %f =>>>>>>> %f, %f\n", Q_FUNC_INFO, x, y, base[0], base[1]);

    return 0;
}

//Tool coordinate reference, max jog vel
//Based on jog maximum speed
//sampling time 0.001sec
int CManagerRobot :: getJogMovingDistance(float* cur, float *target)//
{
    int dir_x = robot_info.RightKey.AxisJogKey[1];
    int dir_y = robot_info.RightKey.AxisJogKey[2];
    int dir_t = robot_info.RightKey.AxisJogKey[3];
    int ret=0, master=0;
    float dist_x=0, dist_y=0, dist_t=0;

    //x
    if(dir_x > 0)
        dist_x = SAMPLINGTIME * robot_info.BaseJogVel;
    else if(dir_x < 0)
        dist_x = (-1)* SAMPLINGTIME * robot_info.BaseJogVel;

    target[0] = cur[0] + dist_x;
    //target[0] = robot_info.tool_x + dist_x;

    //y
    if(dir_y > 0)
        dist_y = SAMPLINGTIME * robot_info.BaseJogVel;
    else if(dir_y < 0)
        dist_y = (-1)* SAMPLINGTIME * robot_info.BaseJogVel;

    target[1] = cur[1] + dist_y;
    //target[1] = robot_info.tool_y + dist_y;

    //t (trans)
    if(dir_t > 0)
    {
        dist_t = 1;//SAMPLINGTIME * robot_info.BaseJogVel;
        //qDebug(">>>>[+] %s trans t value %d, cur %f, target %f\n", Q_FUNC_INFO, dir_t, cur[3], cur[3] + dist_t);

    }
    else if(dir_t < 0)
    {
        dist_t = -1;//(-1)* SAMPLINGTIME * robot_info.BaseJogVel;
        //qDebug(">>>>[-] %s trans t value %d, cur %f, target %f\n", Q_FUNC_INFO, dir_t, cur[3], cur[3] + dist_t);
    }

    //ret= nrobo->MA_getMasterArm(master);
    target[3] = cur[master+3] + dist_t;
    //target[3] = robot_info.tool_t + dist_t;
    //qDebug("[%s][%f] x%d, y%d, t%d", Q_FUNC_INFO, SAMPLINGTIME * robot_info.BaseJogVel, dir_x, dir_y, dir_t);

}
#endif
/**********************************************************************************
//end 2024_07_15_shha protect_singular2
***********************************************************************************/

