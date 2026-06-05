#ifndef MONITOR_AWC_H
#define MONITOR_AWC_H

#include <QWidget>
#include <QTableWidgetItem>
#include "systemstatus.h"

struct CORRECTION_DATA_EXT{
    float CurData[2];
};

struct CORRECTION_DATA_RET{
    float CurData[2];
};

namespace Ui {
class monitor_awc;
}

class monitor_awc : public QWidget
{
    Q_OBJECT

public:
    explicit monitor_awc(QWidget *parent = 0);
    ~monitor_awc();
    static monitor_awc* getInstance();

private:
    Ui::monitor_awc *ui;
    static monitor_awc* m_pInstance;
    SystemStatus* system;
    QTimer* m_timer;

    CORRECTION_DATA_EXT dataExt;
    CORRECTION_DATA_EXT oldDataExt;
    QList<CORRECTION_DATA_EXT> lstDataExt;

    CORRECTION_DATA_RET dataRet;
    CORRECTION_DATA_RET oldDataRet;
    QList<CORRECTION_DATA_RET> lstDataRet;

    void drawingTable();
    QTableWidgetItem* makeItem(QString str);
    QTableWidgetItem* makeItem(float value);

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);

private slots:
    void ontimer();
};

#endif // MONITOR_AWC_H
