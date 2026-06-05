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
    float atob[AWC_TEACH_MAX_COUNT];
    float ctod[AWC_TEACH_MAX_COUNT];
    float anb[AWC_TEACH_MAX_COUNT];
    float cnd[AWC_TEACH_MAX_COUNT];
    float atob_avr;
    float ctod_avr;
    float anb_avr;
    float cnd_avr;
    float atob_dev;
    float ctod_dev;
    float anb_dev;
    float cnd_dev;
    float atob_min;
    float ctod_min;
    float anb_min;
    float cnd_min;
    float atob_max;
    float ctod_max;
    float anb_max;
    float cnd_max;    
    float ret_atob_avr;
    float ret_ctod_avr;
    float ret_anb_avr;
    float ret_cnd_avr;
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
