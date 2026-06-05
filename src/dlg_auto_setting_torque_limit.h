#ifndef DLG_AUTO_SETTING_TORQUE_LIMIT_H
#define DLG_AUTO_SETTING_TORQUE_LIMIT_H

#include <QDialog>

#include <QTableWidget>
#include <QTabWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QComboBox>
#include <QHeaderView>
#include <QTimer>

#include "dlg_program.h"
#include "dlg_messagebox.h"
#include "systemstatus.h"

namespace Ui {
class Auto_Setting_Torque_Limit;
}

class Auto_Setting_Torque_Limit : public QDialog
{
    Q_OBJECT

public:
    explicit Auto_Setting_Torque_Limit(int station, QWidget *parent = 0);
    ~Auto_Setting_Torque_Limit();

    void Initialize();
    void InitDisp();
    void InitConnect();
    void Confirm();
    void UpdateStatus();

    void UpdateTrqTable();

    int m_nStation;
    int m_nPage=0;
    bool m_bSelFile=false;

    QTableWidget* m_TableTrq;
    QVBoxLayout* m_LayoutTable;
    QString m_strProgramName = "";

    QTimer* m_tmTimer;
    QString m_strTolerance;

private:
    Ui::Auto_Setting_Torque_Limit *ui;

public slots:
    void OnBtnClicked();
    void OnTimeer();
};

#endif // DLG_AUTO_SETTING_TORQUE_LIMIT_H
