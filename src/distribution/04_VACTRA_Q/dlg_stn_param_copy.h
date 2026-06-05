#ifndef DLG_STN_PARAM_COPY_H
#define DLG_STN_PARAM_COPY_H

#include <QDialog>
#include <QDebug>
#include "dlg_number.h"
#include "job_test_station.h"

namespace Ui {
class dlg_stn_param_copy;
}

class dlg_stn_param_copy : public QDialog
{
    Q_OBJECT

public:
    explicit dlg_stn_param_copy(QWidget *parent = 0);
    ~dlg_stn_param_copy();
    void autoPosition(QWidget* hint = NULL);

private:
    QList<QPushButton*> lstBtn;
    Ui::dlg_stn_param_copy *ui;
    job_test_station*  station;

private:
    void parameterCopy();
    void add(QString name);
    void align(int gap, int cut);

private slots:
    void handdleButton();

};

#endif // DLG_STN_PARAM_COPY_H
