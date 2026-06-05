#ifndef SETUP_ROBOT_TORQUE_LIMIT_H
#define SETUP_ROBOT_TORQUE_LIMIT_H

#include <QWidget>
#include <QTableWidget>
#include <QTabWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QComboBox>
#include <QHeaderView>

#include "dlg_auto_setting_torque_limit.h"
#include "./Raon/Manager/CManagerINI.h"
#include "./Raon/Manager/CManagerPath.h"

enum eStationNo
{
    STN_1 = 1,
    STN_2,
    STN_3,
    STN_4,
    STN_5,
    STN_6,
    STN_7,
    STN_8,
    STN_9,
    STN_10,
    STN_11,
    STN_12,
    STN_13,
    STN_14,
    STN_15,
    STN_16,
    STN_17,
    STN_18,
    STN_19,
    STN_20
};


namespace Ui {
class Setup_Robot_Torque_Limit;
}

class Setup_Robot_Torque_Limit : public QWidget
{
    Q_OBJECT

public:
    explicit Setup_Robot_Torque_Limit(QWidget *parent = 0);
    ~Setup_Robot_Torque_Limit();

    void Initialize();
    void InitDisplay();
    void InitConnect();
    void RefrashData();

    void LoadINITorqueLimit();
    void SaveINITorqueLimit();

    int m_nStation =1;
    int m_nPage=0;

    QTableWidget* m_TableTrq;
    QComboBox* m_ComboStation;
    QVBoxLayout* m_Layout;

private:
    Ui::Setup_Robot_Torque_Limit *ui;

public slots:
    void OnBtnClicked();
    void OnLoadTorque(bool flag);

};

#endif // SETUP_ROBOT_TORQUE_LIMIT_H
