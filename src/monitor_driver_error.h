#ifndef MONITOR_DRIVER_ERROR_H
#define MONITOR_DRIVER_ERROR_H

#include <QWidget>
#include "systemstatus.h"
namespace Ui {
class monitor_driver_error;
}

class monitor_driver_error : public QWidget
{
    Q_OBJECT

public:
    explicit monitor_driver_error(QWidget *parent = 0);
    ~monitor_driver_error();
    static monitor_driver_error* getInstance();

private:
    Ui::monitor_driver_error *ui;
    static monitor_driver_error* m_pInstance;

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void fnGetDriverErrorCheck();
};

#endif // MONITOR_DRIVER_ERROR_H
