#ifndef MONITOR_AXIS_COUNT_H
#define MONITOR_AXIS_COUNT_H

#include <QWidget>
#include "define_default.h"
#include "dlg_messagebox.h"

namespace Ui {
class monitor_axis_count;
}

class monitor_axis_count : public QWidget
{
    Q_OBJECT

public:
    explicit monitor_axis_count(QWidget *parent = 0);
    ~monitor_axis_count();

private:
    Ui::monitor_axis_count *ui;

    QTimer* m_timer;
    dlg_messagebox* msg;

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void ontimer();
    void on_reset_btn_clicked();
    void on_smooth_on_btn_clicked();
    void on_smooth_off_btn_clicked();
};

#endif // MONITOR_AXIS_COUNT_H
