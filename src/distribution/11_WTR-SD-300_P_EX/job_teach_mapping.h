#ifndef JOB_TEACH_MAPPING_H
#define JOB_TEACH_MAPPING_H

#include <QWidget>
#include <QLCDNumber>
#include <QLineEdit>

#include "define_default.h"
#include "systemstatus.h"
#include "dlg_motionset.h"

#include "comm_version_01.h"
#include "job_test_motion.h"

namespace Ui {
class job_teach_mapping;
}

typedef struct MAPCAL
{
    int stnNo;
    cn_variant bot[4]; //[0]:bottom, [1]:mid, [2]:top
    cn_variant mid[4];
    cn_variant top[4];

};

class job_teach_mapping : public QWidget
{
    Q_OBJECT

public:
    explicit job_teach_mapping(QWidget *parent = 0);
    ~job_teach_mapping();

    static job_teach_mapping* getInstance();
    static job_teach_mapping* instance;
    bool isMapRun;
    bool isMapTeachRun;

protected:
    virtual void showEvent(QShowEvent *);
    //virtual void timerEvent(QTimerEvent *event);
    virtual void hideEvent(QHideEvent *);

private:
    Ui::job_teach_mapping *ui;
    QTimer* m_timer;

    int curStn;
    int curSlot;
    int slotNO;
    int maxSlotNo;
    int timerId;
    SystemStatus* system;
    bool isInitwidget;

    MAPCAL MapCalData;

    void initBtns();
    void addEdit(QLCDNumber **body);
    void addEdit(QLineEdit **body);
    void setStnNo(int stnNo);
    QString floatFormString(float num);
    QString valueToString(int mode, cn_variant value);    
    bool setTeachParams();
    void initWidgets();
    void updateMapStatus();       
    bool ckIsMoveable();
    void updateMapCalStatus();
    void mapcalsave();

signals:
    void stnChanged();
    void mapcalparamchanged();
    void macro_stop();

private slots:
    void onNumEdit();
    void onBtnClicked();
    void updateMapData();
    void onTeachBtnClicked();
    void updateStatus(const MACRO_STATUS &macroStatus);
    void on_mapBtn();
    void ontimer();
};

#endif // JOB_TEACH_MAPPING_H
