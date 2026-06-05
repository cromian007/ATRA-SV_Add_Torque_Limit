#ifndef DLG_MOTION_SELECT_H
#define DLG_MOTION_SELECT_H

#include <QDialog>
#include <QButtonGroup>

enum GM_MOTION
{
    GM_NONE = 0,
    GM_HOME,
    GM_READY,
    GM_PICK,
    GM_PLACE,
    GM_WAIT,
    GM_EXT,
    GM_RET,
    GM_UP,
    GM_TEACH,
    GM_DOWN,    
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
    GM_UPPER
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

private:
    Ui::Dlg_Motion_Select *ui;
    GM_SETTING m_stGmSetting;
    GM_SETTING m_stListDisplay;
    QButtonGroup* m_pButtGroup;

    QButtonGroup* m_pButtCommand;
    QButtonGroup* m_pButtGoto;

    int m_nStnNo;
    int m_nSlotNo;

    void Initialize();
    void initButton();
    void initConnect();
    void initStruct();
    void initWidget();
    void updateList();

    void setStationNo(int stnNo);
    void setSlotNo(int slotNo);
    void setDelayNum(double dDelay);
    void setOffsetNum(bool bZAxis, double dOffset);
    void resultSetting();

    QString MotiontoString(GM_MOTION nMotion);
    QString ArmToString(GM_ARM nArm);
    QString DualToString(GM_DUALARM nDual);

private slots:
    void onClickedLineEdit();
    void onHandleButtons();
    void onHandleButtonGroup(QAbstractButton* button);
    void onHandleRadioButton();
};

#endif // DLG_MOTION_SELECT_H
