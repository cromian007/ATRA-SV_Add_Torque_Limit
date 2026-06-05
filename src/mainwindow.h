#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QPushButton>
#include <QTimer>
#include <QFrame>
#include <QLabel>
#include <QMap>

#include "define_default.h"
#include "systemstatus.h"
#include "dlg_login.h"
#include "formsubmenu.h"
#include "dtpkeyfunction.h"
#include "dtphkeyfunction.h"
#include "clickablewidgets.h"
#include "dlg_messagebox.h"
#include "setupjogaxis.h"
#include "setup_device_client.h"
#include "job_test_station.h"
#include "monitor_sdo_data.h"
#include "comm_errorcode_msg.h"

#include "./Raon/Manager/CManagerINI.h"
#include "./Raon/Manager/CManagerPath.h"


#define DEF_STR_CONNECT             "CONNECTION"
#define DEF_STR_LOCK                "LOCK"
#define DEF_STR_SERVO               "SERVO"
#define DEF_STR_MACRO_NO            "PROG_NO"
#define DEF_STR_MACRO_ST            "RUNNING"
#define DEF_STR_HOME                "HOME"
#define DEF_STR_SAFEPOSE            "SAFE POSE"
#define DEF_STR_INTERLOCK           "INTERLOCK"
#define DEF_STR_SDCARD              "SD_CARD"
#define DEF_STR_ERROR               "ERROR"
#define DEF_STR_EMERGENCY           "EMERGENCY"

#define CK_NONE             0x0000
#define CK_ISERROR          0x0001
#define CK_ISSERVO          0x0002

#define CK_ISMANUAL         0x0010
#define CK_ISAUTO           0x0020
#define CK_ISREMOTE         0x0040
#define CK_MASK_ISMMODE     0x00F0

#define CK_NOTMANUAL        0x0100
#define CK_NOTAUTO          0x0200
#define CK_NOTREMOTE        0x0400

extern bool main_start;
class ViewFrame : public ClickableFrame{
    Q_OBJECT

private:
    unsigned int ckFlag;

public:
    QLabel* txtLabel;
    QLabel* imgLabel[2];

protected:
    void mousePressEvent(QMouseEvent*);

public:
    ViewFrame(QWidget *parent = 0, unsigned int flag = CK_NONE);
    void setOnOff(bool isOn);
};

namespace Ui {
    class MainWindow;
}

class MainWindow : public QMainWindow{
    Q_OBJECT
private:
    static MainWindow* m_pInstance;
    Ui::MainWindow *ui;
    SystemStatus* system;
    DTPKeyFunction* dtpKey;
    DTPHkeyFunction* dtphKey;
    comm_errorcode_msg* commError;
    dlg_login* login;
    QStringList stViewNames;
    QMap<QString, ViewFrame*> stViews;
    FormSubMenu* subMenu;
    ClickableLabel* modeLabel;
    QList<QLabel*> axisLabels[2];
    QLabel* pageLabel;
    QTimer* clock;
    QTimer* runTime;
    dlg_messagebox* messageBox;
    SetupJogAxis* axis;
    setup_device_client* client;
    job_test_station*  station;
    monitor_sdo_data* sdoMonitor;
    float curRuntime;
    float setRuntime_m;
    float setRuntime_h;
    float setRuntime_d;
    int curLevel;
    bool oldConnectedStatus=false;//2025_04_15_shha connected status

private:
    explicit MainWindow(QWidget *parent = 0);
    void initStatus();
    void initMenus();
    void initStateViews();
    void runTimeSetting();
    void addStateView(QString name, QString onIcon = "",
                        QString offIcon = "", unsigned int ckFlag = CK_NONE);
    void alignStateView(int gap = 0);


#ifdef PROTECT_SINGULAR            //2024_02_14_shha PROTECT_SINGULAR
    void Initialize(void);
#endif
    void initMenuButton();    

protected:
    void showEvent(QShowEvent *);
    void hideEvent(QShowEvent *);

public:
    ~MainWindow();
    static MainWindow* getInstance();
    FormSubMenu* getSubMenu();

private slots:
    void initViewUpdate();
    void updateClock();
    void updataRuntime();
    void onClickInfomationButton();
    void loginOnConnection(const bool &isConnect);
    void updateConnectionState(const bool &isConnect);
    void updateLockState(const bool &isLock);
    void updateServoState(const bool &isServoOn);
    void updateRuningState(const MACRO_STATUS &macroStatus);
    void updateHomeState(const bool &homeStatus);
    void updateSafePoseState(const bool &isSafePose);
    void updateErrorState(const bool &isError);
    void updateTeachModeState(const TEACH_MODE &teachMode);
    void updateCoordiState(const CNR_TEACH_COORDINATE &coordi);
    void updateProgNo(const int &progNo);
    void updateEmergencyState(const bool &ems);
    void updateInterLock(const int &lockMode);
    void updateRobotConfig(const bool &isConf);
    void updateAxisLabel(const CNR_TEACH_COORDINATE &coordi);
    void updateJogModeLed(const JOG_MODE &jogMode);
    void updateLoginLevel(const LOGIN_LEVEL &level);
    void onModeChange();
    void onPageChange(const int &page);
    void onGripChange(const bool &isGripOn);
    void updateSDcard(const bool &isSD, bool onBoot = false);
    void overrideSpeedChange(const int &overrideSpeed);
    void initAxisLabel();

    void savePrograms();
    void UpdateInfoBtn(const LOGIN_LEVEL &level);

public slots:
    void lockOn();
    void servoOn();
    void errorReset();
    void moveToSafePose();
    void homeSequence();
    void mcReset();
    void loginSeq();
};

#endif // MAINWINDOW_H
