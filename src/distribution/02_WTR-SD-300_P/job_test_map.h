#ifndef JOB_TEST_MAP
#define JOB_TEST_MAP

#if 0

#include <QWidget>
#include <QPushButton>
#include <QTimer>

#include "systemstatus.h"
#include "dlg_login.h"
#include "dlg_motionset.h"


enum ACTIONS{
    AL_PICK,        AL_PLACE,        PICK,       PLACE,      VISION
};

namespace Ui {
class job_test_map;
}

class job_test_map : public QWidget{
    Q_OBJECT
private:
    Ui::job_test_map *ui;
    static job_test_map* m_pInstance;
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

private:
    explicit job_test_map(QWidget *parent = 0);
    void initButtons();
    void initWidgets();
    void variableApply();
    void setStationNo(int stnNo);
    void setSlotNo(int slotNo);
//    void setCycleNum(int cycleNum);
    bool ckIsMoveable();
    MOTION_SET curSetting;

public:
    static job_test_map* getInstance();
    ~job_test_map();

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void on_pushButton_run_clicked();
    void on_pushButton_stop_clicked();
    void onEdit();
//    void fuctionBtnclicked();
    void SetupParameter();
    void goToModeAction();
    void ontimer();
    void updateStatus(const MACRO_STATUS &macroStatus);
    void motionSettingChange();
    void rmrReadypos();
};


#endif // JOB_TEST_MAP

#endif // JOB_TEST_MAP

