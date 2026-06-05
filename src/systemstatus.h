#ifndef SYSTEMSTATUS_H
#define SYSTEMSTATUS_H

#include <QObject>
#include <QMap>

#include "define_default.h"
#include "dtp7hardware.h"
#include <QElapsedTimer>
#include <QTime>
#include "dlg_messagebox.h"
#include "dlg_motionset.h"
//#include "dlg_arm_select.h"

#ifdef PROTECT_SINGULAR
//2024_02_14_shha protect_singular
#include "./Raon/Manager/CManagerRobot.h" //shha
#endif

#define SELF_ENCODER_TEMPER         0x4DA01920
#define SELF_MOTOR_OVERLOAD         0x4D290010
#define SELF_TORQUE_ACTUAL          0x60770010

#define NUMBER_OF_SYSTEMIO      22

enum ERR_RESET_MODE{
    ERR_RESET_FINISHED,     ERR_RESET_START,    ERR_RESET_ECAT,
    ERR_RESET_GLOBAL
};

struct JOG_MODE{
    CNR_TEACH_SPEED jogSpeed;
    bool isInchJog;

    bool operator !=(const JOG_MODE &mode) const{
        if((jogSpeed == mode.jogSpeed) && (isInchJog == mode.isInchJog)){
            return false;
        }

        return true;
    }
};

enum TEACH_MODE{
    TEACH_AUTO,
    TEACH_MANUAL,
    TEACH_REMOTE,
    TEACH_DENIED,
    TEACH_UNKNOWN
};

struct SYS_STATUS{
    bool connection;
    bool login;
    bool lock;
    bool servo;
    MACRO_STATUS running[DEF_NUM_MACRO_THREAD];
    bool home;
    bool safePose;
    bool error[2];
    TEACH_MODE mode;
    bool emergency;
    int interlock;
    CNR_TEACH_COORDINATE coordinate;
    JOG_MODE jogMode;
    bool dryRun;
    int overrideSpeed;
    LOGIN_LEVEL loginLevel;

    bool ConnectionStatus=false;//2025_04_15_shha connected status
};

struct SCARA_STATUS{
    float armLength[3];
    float efemGeo[4];
    float handGeo[4];
    float safeDist;
    float safeJoint[4][2];
    float homeJoint[4];
};

struct WTR_STATUS{
    float armLength[2];
    float safeDist;
    float safeJoint[4];
};

struct VTR_STATUS{
    float armLength[4];
    float safeDist;
    float safeJoint[4];
};

struct DUAL_SCARA_STATUS{
    float armLength[4];
    float efemGeo[4];
    float handGeo[4];
    float safeDist;
    float safeJoint[4];
};

struct ROBOT_SELFDINOSIS{
    float overLoad[4];
    float enTemper[4];
    float motorTq[4];
};

class SystemStatus : public QObject{
    Q_OBJECT
private:
    static SystemStatus* instance;
    SYS_STATUS sysStatus;
    Dtp7Hardware* dtp;
    ROBOT_SELFDINOSIS selfdinosis;
    QMap<QString, QStringList> robotConfig;
    cn_ui32 digitalInput[DEF_CR_DI_NUM_ARRAY];
    cn_ui32 digitalOutput[DEF_CR_DO_NUM_ARRAY];
    float torquePercent[DEF_MAX_NUM_AXIS];
    float speed[DEF_MAX_NUM_AXIS];
    QString robotName;
    ERR_RESET_MODE errResetMode;
    int numAxis;
    bool isGripOn;
    bool isInterlockPass;
    QElapsedTimer Elatimer;
    QTime       timeCheck;

private:
    explicit SystemStatus(QObject *parent = 0);
    bool ckConnection();
    bool ckLogin();
    bool ckLocked();
    bool ckServo();
    int ckOverrideSpeed();
    MACRO_STATUS ckMacroRun();
    bool ckHome();
    bool ckSafePose();
    bool* ckError();
    TEACH_MODE ckTeachMode();
    bool ckTPWrite();
    bool ckEmergency();
    int ckInterLock();
    cn_ui32* ckDigitalInput();
    cn_ui32* ckDigitalOutput();
    float* ckTorque();
    float* ckSpeed();
    CNR_TEACH_COORDINATE ckCoordinate();
    bool ckIsGripOn();
    JOG_MODE ckJogMode();
    void errResetExecuter();
    bool ckIsDryRun();

public:
    static SystemStatus* getInstance();
    SYS_STATUS getSystemStatus();
    QMap<QString, QStringList> getRobotConf();
    bool isReqRun;
    bool isServooff;
    dlg_messagebox msg;
    bool isConnection();
    bool isLogin();
    bool isLock();
    bool isServo();
    MACRO_STATUS getMacroSt();
    bool isHome();
    bool isSafePose();
    bool isError();
    bool isEcatError();
    bool isRunning();
    TEACH_MODE getMode();
    bool isEmergency();
    int getInterLockFlag();
    cn_ui32* getDigitalInput();
    cn_ui32 getDigitalInput(int index);
    cn_ui32* getDigitalOutput();
    cn_ui32 getDigitalOutput(int index);
    float* getTorque();
    float* getSpeed();
    CNR_TEACH_COORDINATE getCoordinate();
    JOG_MODE getJogMode();
    QString getRobotName();
    int getNumAxis();
    void setInterlockPass(bool isPass);
    bool getInterlockPass();
    bool compareSerialNum();
    int systemIO[NUMBER_OF_SYSTEMIO];
    TEACH_MODE eDryRunKeyMode;
    TEACH_MODE ePreMode;

    int setLoginLevel(LOGIN_LEVEL level);
    LOGIN_LEVEL getLoginLevel();

    //2025_04_15_shha connected status
    void setConnectionStatus(bool status);
    bool getConnectionStatus(void);
    //end 2025_04_15_shha connected status

signals:
    void connectionChanged(const bool &isConnect);
    void loginChanged(const bool &isLogin);
    void lockChanged(const bool &isLock);
    void servoChanged(const bool &isServoOn);
    void macroStChanged(const MACRO_STATUS &macroStatus);
    void homeStChanged(const bool &homeStatus);
    void safePoseChanged(const bool &isSafePose);
    void errorStChanged(const bool &isError);
    void teachModeChanged(const TEACH_MODE &teachMode);
    void tpWriteRecieved(const QStringList &msg,
                        const QVector<CNR_TP_MSG_STATUS> stauts);
    void progNoChanged(const int &progNo);
    void emergencyStChanged(const bool &ems);
    void interLockChanged(const int &lockMode);
    void robotConfigLoaded(const bool &isConf);
    void digitalInputChanged(const cn_ui32 *diFlag);
    void digitalOutputChanged(const cn_ui32 *doFlag);
    void torqueChanged(const float *torque);
    void speedChanged(const float *speed);
    void coordinateChanged(const CNR_TEACH_COORDINATE &coordinate);
    void jogModeChanged(const JOG_MODE &jogSpeed);
    void ethercatErrorChanged(const bool &ecatErr);
    void gripStateChanged(const bool &isGripOn);
    void overrideSpeedChanged(const int &overrideSpeed);

private slots:
    SYS_STATUS ckStatus();
    void setControllLeds();
    void initSystem(const bool &isConf);
    void setToCore(const bool &lockMode);
    void decodeRobotConfig(const bool isLogin);
    void resetSystemIo(const QMap<SYSTEM_IO, IO_info> sysIoData);

public slots:
    void errorReset();
};

#endif // SYSTEMSTATUS_H
