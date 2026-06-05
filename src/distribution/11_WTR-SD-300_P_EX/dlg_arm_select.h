#ifndef DLG_ARM_SELECT_H
#define DLG_ARM_SELECT_H

#include <QDialog>
#include "define_default.h"
#include "dlg_motionset.h"

struct ARM_HINT_SELECT{
    ARM_SETTING armsel;
    HINT_SETTING hintsel;
};

namespace Ui {
class dlg_arm_select;
}

class dlg_arm_select : public QDialog
{
    Q_OBJECT

public :
    explicit dlg_arm_select(QWidget *parent = 0);
    ~dlg_arm_select();

    void autoPosition(QWidget* hint = NULL);
    void valueSetting(ARM_HINT_SELECT set);
    ARM_HINT_SELECT getVlue();

private :
    Ui::dlg_arm_select *ui;
    ARM_HINT_SELECT settingValue;

private slots:
    void handdleButton();

protected :
    virtual void showEvent(QShowEvent *);
};
#endif // DLG_ARM_SELECT_H

