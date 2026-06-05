#ifndef DLG_MOTIONSET_H
#define DLG_MOTIONSET_H

#include <QDialog>
#include "define_default.h"

enum MOTION_SETTING{
    PICK_MOTION,
    PLACE_MOTION
};

enum ARM_SETTING{
    LOWER_ARM,
    UPPER_ARM
};

enum HINT_MODE{
    HINT_MODE_0,
    HINT_MODE_1
};
enum DUAL_ARM_SETTING{
    SINGLE_ARM,
    DUAL_ARM
};

enum HINT_SETTING{
    HINT_MODE0,
    HINT_MODE1,
    HINT_MODE2,
    HINT_MODE3,
    HINT_MODE4,
    HINT_MODE5,
    HINT_MODE6,
    HINT_MODE7,
    HINT_MODE8
};

struct MOTION_SET{
    MOTION_SETTING  motion;
    ARM_SETTING     masterarm;
    DUAL_ARM_SETTING isDualarm;

    //2024_08_09_shha
    int WaferCount=1;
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
    //QTimer *m_timer;

private slots:
    void handdleButton();

    //2024_08_09_shha
    void LineEditClicked();

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QShowEvent *);
};

#endif // DLG_MOTIONSET_H
