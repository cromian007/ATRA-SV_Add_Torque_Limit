#ifndef JOB_TEST_MOTION_H
#define JOB_TEST_MOTION_H

#include <QWidget>
#include <QPushButton>
#include <QTimer>

#include "systemstatus.h"
#include "dlg_login.h"
#include "dlg_motionset.h"
//#include "comm_version1.h"
#include "comm_version_01.h"

enum ACTIONS{
    AL_PICK,        AL_PLACE,        PICK,       PLACE,      VISION
};

namespace Ui {
class job_test_motion;
}

class job_test_motion : public QWidget{
    Q_OBJECT
private:
    Ui::job_test_motion *ui;
    static job_test_motion* m_pInstance;
    SystemStatus* system;
    dlg_login *login;
    int stnNO;
    int slotNO;
    bool isFirst;
    QList<QPushButton*> gotoBtns;
    QTimer* m_timer;
    bool isGotoMode;
    bool isLowHand;
    void updateMotionSetting(MOTION_SET set);
    bool isMapRun;
    bool isMapTeachRun;

private:
    explicit job_test_motion(QWidget *parent = 0);
    void initButtons();
    void initWidgets();
    void initMapWidgets();
    void variableApply();
    void setStationNo(int stnNo);
    void setSlotNo(int slotNo);
//    void setCycleNum(int cycleNum);
    bool ckIsMoveable();
    MOTION_SET curSetting;

public:
    static job_test_motion* getInstance();
    ~job_test_motion();

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void on_pushButton_run_clicked();
    void on_pushButton_stop_clicked();
    void onEdit();
    void onEditMapParam();
//    void fuctionBtnclicked();
    void SetupParameter();
    void goToModeAction();
    void ontimer();
    void updateStatus(const MACRO_STATUS &macroStatus);
    void motionSettingChange();
    void rmrReadypos();
    void on_btn_clicked_in_grip_tab();
    void update_grip_time();
    void on_mapBtn();
    void updateMapStatus();
    void onSaveRefresh();
};

#endif // JOB_TEST_MOTION_H
