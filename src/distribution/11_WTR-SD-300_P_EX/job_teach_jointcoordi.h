#ifndef JOB_TEACH_JOINTCOORDI_H
#define JOB_TEACH_JOINTCOORDI_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTimer>

#include "define_default.h"
#include "systemstatus.h"
#include "setupjogaxis.h"
//#include "dlg_motionset.h"
#include "dlg_arm_select.h"

#define LOW_HAND          0
#define UPPER_HAND        1
#define INCHING_DEG_LIMIT 2
#define INCHING_MM_LIMIT  5

struct JOGWIDGET_SET{
    QLabel* name;
    QLineEdit* edit;
    QLabel* unit;
    //QPushButton* btn[2];

    bool operator ==(const JOGWIDGET_SET &o) const{
        return (name == o.name) && (edit == o.edit) && (unit == o.unit);
                //&& (btn[0] == o.btn[0]) && (btn[1] == o.btn[1]);
    }
};

namespace Ui {
    class job_teach_jointcoordi;
}

class job_teach_jointcoordi : public QWidget{
    Q_OBJECT
private:
    Ui::job_teach_jointcoordi *ui;
    QTimer* m_timer;
    static job_teach_jointcoordi* m_pInstance;
    SystemStatus* system;
    SetupJogAxis* axis;

    QMap<int, JOGWIDGET_SET> jogSetMapJoint;
    QMap<int, JOGWIDGET_SET> jogSetMapTrans;

    void updateMotionSetting(ARM_HINT_SELECT set);
    ARM_HINT_SELECT curSetting;

private:
    explicit job_teach_jointcoordi(QWidget *parent = 0);

public:
    static job_teach_jointcoordi* getInstance();
    ~job_teach_jointcoordi();

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

signals:
    void speedChanged(const bool &ischange);
    void coordiChanged(const bool &ischange);

private slots:
    //void onJogPressed();
    //void onJogReleased();
    void speed();
    void initAxis();
    void updateAxis();
    //void updateAxis(const CNR_TEACH_COORDINATE &coordinate);
    void on_pushButton_job_jointcoordi_inch_jog_mode_clicked();
    void on_pushButton_job_jointcoordi_coordinate_clicked();
    void inchingEdit();
    void UpdateStatus();
    void armselSettingChange();
    void shiftHint();
};

#endif // JOB_TEACH_JOINTCOORDI_H
