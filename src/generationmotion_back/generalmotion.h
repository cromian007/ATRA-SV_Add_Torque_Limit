#ifndef GENERALMOTION_H
#define GENERALMOTION_H

#include <QWidget>
#include <QListWidgetItem>
#include "dlg_motion_select.h"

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

    void Initialize();
    void initButton();
    void initWidget();
    void initConnect();
    void initStruct();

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

protected:
    void showEvent(QShowEvent* event);
    void hideEvent(QHideEvent* event);

private slots:
    void onClickedEdit();
    void onHandleButton();
    void itemChanged(QListWidgetItem* itm);
    void onTimer();
};

#endif // GENERALMOTION_H
