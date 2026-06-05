#ifndef DLG_SPEED_SELECT_H
#define DLG_SPEED_SELECT_H

#include <QDialog>
#include "systemstatus.h"
#include "define_default.h"
#include "dlg_numpad.h"
#include "../../Raon/Manager/CManagerINI.h"  //2025_01_23_shha SpeedTable

namespace Ui {
class dlg_speed_select;
}

class dlg_speed_select : public QDialog
{
    Q_OBJECT

private:
    Ui::dlg_speed_select *ui;
    SystemStatus* system;
    int g_iSpeed;
    SPEED_MAP SpeedKey;             //2025_01_23_shha SpeedTable
    QMap<SPEED_MAP, int> MainSpeed; //2025_01_23_shha SpeedTable


public:
    explicit dlg_speed_select(QWidget *parent = 0);
    void valueSetting(int speed);
    int getValue();
    ~dlg_speed_select();

private slots:
    void handdleButton();
    void handleLcdEdit();

protected :
    virtual void showEvent(QShowEvent *);

};

#endif // DLG_SPPED_SELECT_H
