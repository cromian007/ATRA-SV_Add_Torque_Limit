#ifndef GOTO_POINT_H
#define GOTO_POINT_H

#include <QWidget>
#include <QTimer>
#include <QLineEdit>
#include <QLabel>

#include "define_default.h"
#include "systemstatus.h"
#include "dlg_number.h"
#include "job_test_ptop.h"
#include "setupjogaxis.h"


namespace Ui {
class goto_point;
}

class goto_point : public QWidget{
    Q_OBJECT
private:
    Ui::goto_point *ui;
    static goto_point* m_pInstance;
    SystemStatus* system;
    SetupJogAxis* axis;
    QTimer* m_timer;
    QList<QLabel*> LstLabs;
    QList<QLineEdit*> LstLin_dest;
    QList<QLineEdit*> LstLin_cur;
    int axisNum;
    int curLocaIndex;

private:
    explicit goto_point(QWidget *parent = 0);
    static QString curLocation();

public:
    static goto_point* getInstance();
    ~goto_point();
    void align(int gap);
    void add(QString Name);

signals:

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void handlebutton();
    void onTimer();
    void updateStatus(const MACRO_STATUS &macro);
    void EditAxis();
    void initAxis(const bool &isRobotConf);
};

#endif // GOTO_POINT_H
