#ifndef JOB_TEST_PTOP_H
#define JOB_TEST_PTOP_H

#include <QWidget>
#include <QPushButton>
#include <QTimer>
#include <QLCDNumber>
#include <QLabel>

#include "define_default.h"
#include "systemstatus.h"
#include "dlg_number.h"
#include "clickablewidgets.h"

#define PTOP_CHAN_AXIS_FROM         0x00000001
#define PTOP_CHAN_AXIS_TO           0x00000002
#define PTOP_CHAN_DELAY             0x00000004

namespace Ui {
class job_test_ptop;
}

class job_test_ptop : public QWidget{
    Q_OBJECT
private:
    Ui::job_test_ptop *ui;
    static job_test_ptop* m_pInstance;
    SystemStatus* system;
    QTimer* m_timer;
    QList<QLabel*> LstLabs;
    QList<QLineEdit*> LstLin_from;
    QList<QLineEdit*> LstLin_to;
    QList<QLineEdit*> LstLin_cur;

    int Edit;
    int Axis;   
    int cycle;
    float speed;
    float delay;
    int chg;
    int axisNum;
    int curLocaIndex;

public:
    static job_test_ptop* getInstance();
    ~job_test_ptop();
    void align(int gap);
    void add(QString Name);

private:
    explicit job_test_ptop(QWidget *parent = 0);
    static QString curLocation();

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void onTimer();
    void on_pushButton_save_clicked();
    void initAxis(const bool &isRobotConf);
    void EditAxisNParam();
    void on_btn_stop_clicked();
    void on_btn_start_n_pause_clicked();
    void updateStatus(const MACRO_STATUS &macro);
    void coordiChange();
    void getCurLoca();
};

#endif // JOB_TEST_PTOP_H
