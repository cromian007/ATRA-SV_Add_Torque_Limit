#ifndef DLGINFOMATION_H
#define DLGINFOMATION_H

#include <QDialog>

#include "dlg_login.h"
#include "setup_device_actualtime.h"

namespace Ui{
class DlgInfomation;
}

class DlgInfomation : public QDialog{
    Q_OBJECT
private:
    Ui::DlgInfomation *ui;
    dlg_login *login;
    setup_device_actualtime *operation_time;

public:
    explicit DlgInfomation(QWidget *parent = 0);

    void shutdown();
    void reboot();

    ~DlgInfomation();

private slots:
    void on_pushButton_2_clicked();
    void updateLevel(const LOGIN_LEVEL &level);

    void onToggle();
};

#endif // DLGINFOMATION_H
