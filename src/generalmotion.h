#ifndef GENERALMOTION_H
#define GENERALMOTION_H

#include <QWidget>
#include <QListWidgetItem>
#include "dlg_motion_select.h"
#include "dlg_messagebox.h"
#include "dlg_login.h"
#include "systemstatus.h"

namespace Ui {
class GeneralMotion;
}

struct CUR_GM_SETTING
{
    bool bAdd;
    GM_SETTING stGMSetting;
};

class GeneralMotion : public QWidget
{
    Q_OBJECT

public:
    explicit GeneralMotion(QWidget *parent = 0);
    ~GeneralMotion();

private:
    Ui::GeneralMotion *ui;
    CUR_GM_SETTING m_stCurGmSetting;
    QList<GM_SETTING> m_listGmSetting;
    QTimer* m_pTimer;    

    dlg_login* login;
    SystemStatus* system;

    Dlg_Motion_Select* dlgMotionSelect;

    void Initialize();
    void initButton();
    void initWidget();
    void initConnect();
    void initStruct();
    void initLabel();

    bool ckIsMoveable();
    void setAdd();
    void setMacro();
    void setCurSetting();
    void setFixZ();
    void setFileName(QString strName);
    void setSave(QString strPath, QString strName);
    void setOpen(QString strPath, QString strName);
    void setCombineSetting(QStringList list);
    QStringList getCombineSaveSetting();
    QString getCommand(GM_MOTION idx);

    void setRun();
    void updateList();

    void offFixZ();

protected:
    void showEvent(QShowEvent* event);
    void hideEvent(QHideEvent* event)override;

private slots:
    void onClickedEdit();
    void onHandleButton();
    void itemChanged(QListWidgetItem* itm);
    void onTimer();
    void updatestatus(const MACRO_STATUS &macroStatus);

};

#endif // GENERALMOTION_H
