#ifndef DLG_MOTIONSET_H
#define DLG_MOTIONSET_H

#include <QDialog>
#include "define_default.h"

enum MOTION_SETTING{
    PICK_MOTION,
    PLACE_MOTION
};

enum EXT_MOTION_SETTING{
    NORMAL_MOTION,
    EXTEND_MOTION,
    RETRACT_MOTION
};

enum ARM_SETTING{
    LOWER_ARM,
    UPPER_ARM
};

enum DUAL_ARM_SETTING{
    SINGLE_LEFT_ARM,
    SINGLE_RIGHT_ARM,
    DUAL_ARM
};

struct MOTION_SET{
    MOTION_SETTING  motion;
    EXT_MOTION_SETTING  ext_motion;
    ARM_SETTING arm;
    DUAL_ARM_SETTING dualArm;
};

enum MOTION_STEP{
    STEP_NONE,
    STEP_SAFEPOSE,
    STEP_WAITPOSE,
    STEP_EXTEND,
    STEP_UP,
    STEP_DOWN,
    STEP_RETRACT,
    STEP_TEACHPOSE,
};

namespace Ui {
class dlg_motionSet;
}

class dlg_motionSet : public QDialog
{
    Q_OBJECT

public:
    explicit dlg_motionSet(QWidget *parent = 0);
    ~dlg_motionSet();

    void autoPosition(QWidget* hint = NULL);
    void valueSetting(MOTION_SET set);
    MOTION_SET getValue();

private:
    Ui::dlg_motionSet *ui;
    MOTION_SET settingValue;

private slots:
    void handdleButton();

protected:
    virtual void showEvent(QShowEvent *);
};

#endif // DLG_MOTIONSET_H
