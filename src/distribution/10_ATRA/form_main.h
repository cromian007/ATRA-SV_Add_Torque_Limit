#ifndef FORM_MAIN_H
#define FORM_MAIN_H

#include <QWidget>

#include <QIcon>
#include <QTimer>
#include <QPushButton>
#include <QLCDNumber>
#include <QLabel>
#include <QVector>
#include <QTableWidget>
#include <QMap>
#include <QFile>
#include <QTextDocument>

#include "systemstatus.h"
#include "define_default.h"
#include "dlg_login.h"
#include "dlg_arm_select.h"

#include "../../Raon/Manager/CManagerINI.h" //2025_01_23_shha SpeedTable

namespace Ui {
class Form_main;
}

class Form_main : public QWidget{
    Q_OBJECT
private:
    Ui::Form_main *ui;
    static Form_main* instance;
    SystemStatus* system;
    QTimer* m_timer;
    QStringList units;
    QList<QTableWidgetItem*> joints;
    QList<QTableWidgetItem*> torques;
    QMap<int, DIO> dIn;
    QMap<int, DIO> dOut;
    QMap<DIO, QTableWidgetItem*> dioItems;
    QList<QPushButton*> pbts;
    CNR_TEACH_COORDINATE selectedCoordinate;
    QString robotName;    
    QMap<SPEED_MAP, float> MainSpeed;  //2025_01_23_shha SpeedTable

#if 0
    QPushButton btn_UpWaferStatus, btn_LowWaferStatus;
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    QPushButton btn_UpWaferStatus_2, btn_UpWaferStatus_3, btn_UpWaferStatus_4;
#endif
#endif

public:
    ~Form_main();
    static Form_main* getInstance();
    void UpDateStatus();
    void UpdateWaferStatus();

protected:
    void showEvent(QShowEvent *);
    void hideEvent(QHideEvent *);

private:
    explicit Form_main(QWidget *parent = 0);

signals:
    void levelChange(const LOGIN_LEVEL &level);

private slots:
    void onTimer();
    void printOutputMessage(QStringList message, QVector<CNR_TP_MSG_STATUS> msgStatus);
    void initViewAxis(const bool &isConf);
    void updateViewAxis(const CNR_TEACH_COORDINATE coordinate);
    void initViewDIO(const bool &isRobotConf);
    void updateDIState(const cn_ui32* dInFlag);
    void updateDOState(const cn_ui32* dOutFlag);
    void on_btn_mainspeed_clicked();
    void armChange();
    void setWaferStatus();  //
};

#endif // FORM_MAIN_H
