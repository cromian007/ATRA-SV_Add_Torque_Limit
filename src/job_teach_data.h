#ifndef JOB_TEACH_DATA_H
#define JOB_TEACH_DATA_H

#include <QWidget>
#include <QTableWidget>

#include "define_default.h"
#include "setupjogaxis.h"


namespace Ui {
class job_teach_data;
}

class job_teach_data : public QWidget{
    Q_OBJECT
private:
    Ui::job_teach_data *ui;
    SetupJogAxis* axis;

private:
    void setBaseTabel(QTableWidget* table, QStringList labels);
    void regenData();

protected:
    void showEvent(QShowEvent*);

public:
    explicit job_teach_data(QWidget *parent = 0);
    ~job_teach_data();

private slots:
    void initTable();
};

#endif // JOB_TEACH_DATA_H
