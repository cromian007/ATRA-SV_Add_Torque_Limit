#ifndef DLG_MOTION_SELECT_H
#define DLG_MOTION_SELECT_H

#include <QDialog>
#include <QButtonGroup>

enum GM_MOTION
{
    GM_NONE,
    GM_HOME,
    GM_READY,
    GM_PICK,
    GM_PLACE,
    GM_WAIT,
    GM_EXT,
    GM_RET,
    GM_UP,
    GM_DOWN,
    GM_TEACH,
    GM_MAP,
    GM_VISION,
    GM_DELAY,
    GM_OFFSET,
};

enum GM_DUALARM
{
    GM_SINGLE,
    GM_DUAL,    
};

enum GM_ARM
{
    GM_LOWER,
    GM_UPPER,    
};

struct GM_SETTING
{
    int nStation;
    int nSlot;
    GM_DUALARM nDual;
    GM_ARM nArm;
    int nCmd;
    GM_MOTION nMotion;
    int nDelay;
    double dOffZ;
    double dOffT;
};

namespace Ui {
class Dlg_Motion_Select;
}

class Dlg_Motion_Select : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Motion_Select(QWidget *parent = 0);
    ~Dlg_Motion_Select();

    GM_SETTING getSetting() { return m_stGmSetting; }

    QString MotionToString(GM_MOTION nMotion);
    QString ArmToString(GM_ARM nArm);
    QString DualToString(GM_DUALARM nDual);

private:
    Ui::Dlg_Motion_Select *ui;
    GM_SETTING m_stGmSetting;
    QButtonGroup* m_pButtGroup;
    int m_nStnNo;
    int m_nSlotNo;

    GM_SETTING m_stListDisplay;

    void Initialize();
    void initButton();
    void initConnect();
    void initStruct();
    void initWidget();

    void setStationNo(int stnNo);
    void setSlotNo(int slotNo);
    void setDelayNum(double dDelay);
    void setOffsetNum(bool bZAxis, double dOffset);
    void resultSetting();

    void updateList();

private slots:
    void onClickedLineEdit();
    void onHandleButtons();

    void onHandleButtonGroup(QAbstractButton *);
    void onHandleRadioButton();
};

#endif // DLG_MOTION_SELECT_H
