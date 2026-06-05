#ifndef SETUP_ZEROING_H
#define SETUP_ZEROING_H

#include <QWidget>

#include <QPushButton>
#include <QLCDNumber>
#include <QFrame>
#include <QLabel>
#include <QTimer>
#include <QLineEdit>

#include "mainwindow.h"
#include "systemstatus.h"
#include "job_test_ptop.h"

namespace Ui {
class setup_zeroing;
}

class setup_zeroing : public QWidget
{
    Q_OBJECT

public:
    explicit setup_zeroing(QWidget *parent = 0);
    ~setup_zeroing();

private slots:
    void inputNumber();

    void onTimer();
    void zeroing();

    void on_btn_cur_loca_clicked();
    void initAxis(const bool &isloaded);

private:
    Ui::setup_zeroing *ui;

    QTimer* m_timer;

    void add(QString name, QString unit);
    void align(int gap);

    QList<QLabel*> LstaxiLab;
    QList<QPushButton*> LstEditbtn;
    QList<QPushButton*> LstZerobtn;

    QList<QLineEdit*> LstLcd1;
    QList<QLineEdit*> LstLcd2;
    QList<QLabel*> LstUnitLab1;
    QList<QLabel*> LstUnitLab2;

    SystemStatus* system;

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);
};

#endif // SETUP_ZEROING_H
