#ifndef JOB_TEST_RUN_H
#define JOB_TEST_RUN_H

#include <QWidget>
#include <QAbstractTableModel>
#include <QModelIndex>

#include "systemstatus.h"

namespace Ui {
class job_test_run;
}

class RunStepModel : public QAbstractTableModel{
    Q_OBJECT
private:
    QColor s_crStepFg;
    QColor s_crStepBg;
    QColor s_crStepPlanBg;
    QColor s_crStepLineNumberFg;
    QColor s_crStepLineNumberBg;
    QPixmap m_iconRobot;
    int planStep;
    int moveStep;
    QStringList steps[DEF_NUM_MACRO_THREAD];

public:
    RunStepModel(QObject *parent = 0);
    QModelIndex planIndex();
    void regen();
    void updateMarkedIndex();
    int rowCount(const QModelIndex &) const;
    int columnCount(const QModelIndex &) const;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;
    QString getPrgName();
};


class job_test_run : public QWidget{
    Q_OBJECT
private:
    Ui::job_test_run *ui;
    QTimer* m_timer;
    static job_test_run* m_pInstance;
    RunStepModel* model;
    SystemStatus* system;

private:
    explicit job_test_run(QWidget *parent = 0);
    void initTable();
    void initPbts();

public:
    ~job_test_run();
    static job_test_run* getInstance();

protected:
    void regenProgramSteps();
    void showEvent(QShowEvent*);
    void hideEvent(QHideEvent*);

private slots:
    void onTimer();
    void on_pushButton_job_test_run_open_clicked();
    void on_pushButton_job_test_run_speed_clicked();
    void on_pushButton_job_test_run_cycle_clicked();
    void on_pushButton_job_test_run_runNpause_clicked();
    void on_pushButton_job_test_run_stop_clicked();
    void stepRun();
    void onAbort();
    void on_btn_tasktoggle_clicked();

public slots:
    void onStateChange(const MACRO_STATUS &macroStatus);
};

#endif // JOB_TEST_RUN_H
