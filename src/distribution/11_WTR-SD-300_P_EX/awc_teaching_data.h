#ifndef AWC_TEACHING_DATA_H
#define AWC_TEACHING_DATA_H

#include <QWidget>
#include <QLCDNumber>
#include <QLineEdit>

#include "define_default.h"
#include "systemstatus.h"
#include "dlg_motionset.h"

namespace Ui {
class awc_teaching_data;
}

class awc_teaching_data : public QWidget{
    Q_OBJECT
private:
    Ui::awc_teaching_data *ui;
    static awc_teaching_data* instance;
    int curStn;
    int curSlot;
    int maxSlotNo;
    int timerId;
    SystemStatus* system;
    bool isInitwidget;

private:
    explicit awc_teaching_data(QWidget *parent = 0);
    void initBtns();
    void addEdit(QLCDNumber **body);
    void addEdit(QLineEdit **body);
    void setStnNo(int stnNo);
    void setSlotNo(int slotNo);
    QString floatFormString(float num);
    QString valueToString(int mode, cn_variant value);
    void setCurCycle(int curCycle);
    bool setTeachParams();
    void initWidgets();
    void updateMasterArm();

protected:
    virtual void showEvent(QShowEvent *);
    virtual void timerEvent(QTimerEvent *event);

public:
    ~awc_teaching_data();
    static awc_teaching_data* getInstance();

signals:
    void stnChanged();

private slots:
    void onNumEdit();
    void onBtnClicked();
    void updateData(bool initSlot = true);
    void updateCurCycle();
    void onTeachBtnClicked();
    void onRunStChange(const MACRO_STATUS &macro);
};

#endif // AWC_TEACHING_DATA_H
