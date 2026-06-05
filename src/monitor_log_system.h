#ifndef MONITOR_LOG_SYSTEM_H
#define MONITOR_LOG_SYSTEM_H

#include <QWidget>

#include "dlg_messagebox.h"


namespace Ui{
class monitor_log_system;
}

class monitor_log_system : public QWidget{
    Q_OBJECT
private:
    dlg_messagebox* msg;

protected:
    bool isError;
    /**
     * @brief showEvent :   Update log data on show event
     */
    void showEvent(QShowEvent *);

private:
    Ui::monitor_log_system *ui;

public:
    explicit monitor_log_system(QWidget *parent = 0);
    ~monitor_log_system();

private slots:
    void updateLog();
    void sendToSD();
    void sendFinished();
};

#endif // MONITOR_LOG_SYSTEM_H
