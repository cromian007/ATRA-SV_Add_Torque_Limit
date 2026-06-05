#ifndef DLG_AWCTEACH_STATIC_H
#define DLG_AWCTEACH_STATIC_H

#include <QDialog>
#include <QTimer>
#include <QTableWidgetItem>

#include "systemstatus.h"

#define AWC_TEACH_MAX_COUNT         100

struct AWC_TEACHING_DATA{

    int curCycle;
    int teachCycle;

    float atob_l[AWC_TEACH_MAX_COUNT];
    float ctod_l[AWC_TEACH_MAX_COUNT];
    float anb_l[AWC_TEACH_MAX_COUNT];
    float cnd_l[AWC_TEACH_MAX_COUNT];
    float atob_r[AWC_TEACH_MAX_COUNT];
    float ctod_r[AWC_TEACH_MAX_COUNT];
    float anb_r[AWC_TEACH_MAX_COUNT];
    float cnd_r[AWC_TEACH_MAX_COUNT];

    float atob_avr_l;
    float ctod_avr_l;
    float anb_avr_l;
    float cnd_avr_l;

    float atob_avr_r;
    float ctod_avr_r;
    float anb_avr_r;
    float cnd_avr_r;

    float atob_dev_l;
    float ctod_dev_l;
    float anb_dev_l;
    float cnd_dev_l;

    float atob_dev_r;
    float ctod_dev_r;
    float anb_dev_r;
    float cnd_dev_r;

    float atob_min_l;
    float ctod_min_l;
    float anb_min_l;
    float cnd_min_l;

    float atob_min_r;
    float ctod_min_r;
    float anb_min_r;
    float cnd_min_r;

    float atob_max_l;
    float ctod_max_l;
    float anb_max_l;
    float cnd_max_l;

    float atob_max_r;
    float ctod_max_r;
    float anb_max_r;
    float cnd_max_r;

    float ret_atob_avr_l;
    float ret_ctod_avr_l;
    float ret_anb_avr_l;
    float ret_cnd_avr_l;

    float ret_atob_avr_r;
    float ret_ctod_avr_r;
    float ret_anb_avr_r;
    float ret_cnd_avr_r;
};

namespace Ui{
class dlg_awcteach_static;
}

class dlg_awcteach_static : public QDialog{
    Q_OBJECT
private:
    Ui::dlg_awcteach_static *ui;
    SystemStatus* system;
    QTimer* m_timer;
    AWC_TEACHING_DATA awc;
    int prevCycle;
    int stnNo;
    int cycleNo;

private:
    QTableWidgetItem* makeItem(QString str);
    QTableWidgetItem* makeItem(float value);
    void itemView();
    void drwaingTable();

public:
    explicit dlg_awcteach_static(QWidget *parent = 0, int teachStn = 1,
                                    int totalCycle = 1);
    ~dlg_awcteach_static();
    void dataSave(int stationNO);

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void updateStatus();
    void on_btn_close_clicked();
    void on_btn_save_clicked();
    void ontimer();
};

#endif // DLG_AWCTEACH_STATIC_H
