#ifndef JOB_TEST_GENERALMOTION_H
#define JOB_TEST_GENERALMOTION_H

#include <QWidget>
#include "systemstatus.h"
#include "dlg_motionset.h"

#define MAX_ROW_COUNT 100

struct MACRO_INFO{
    int stn_no;
    int slot_no;    
    MOTION_SETTING motion;

    //2024_08_09_shha
    int WaferCount=1;

    //2024_09_03_shha;
    ARM_SETTING     masterarm;
    DUAL_ARM_SETTING isDual;
};

namespace Ui {
class job_test_generalmotion;
}

class job_test_generalmotion : public QWidget
{
    Q_OBJECT

public:
    explicit job_test_generalmotion(QWidget *parent = 0);
    ~job_test_generalmotion();    
    static job_test_generalmotion* getInstance();

private:
    Ui::job_test_generalmotion *ui;
    static job_test_generalmotion* m_pInstance;

    SystemStatus* system;
    QTimer* m_timer;
    MOTION_SET curSetting;
    QList<MACRO_INFO> infoLst;
    QStringList columnNames;

    int stnNO;
    int slotNO;
    void initButtons();
    void initWidgets();
    void setStationNo(int stnNo);
    void setSlotNo(int slotNo);
    void setCycleNum(int cycleNum);
    bool ckIsMoveable();
    void updateMotionSetting(MOTION_SET set);

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

signals:
    void resetList();

private slots:
    void motionSettingChange();
    void ontimer();
    void onEdit();
    void updateStatus(const MACRO_STATUS &macroStatus);
    void SetupParameter();
    void setNrun();
    void updateList();
};

#endif // JOB_TEST_GENERALMOTION_H
