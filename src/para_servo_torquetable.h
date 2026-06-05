#ifndef PARA_SERVO_TORQUETABLE_H
#define PARA_SERVO_TORQUETABLE_H

#include <QWidget>
#include <QPushButton>
#include <QLCDNumber>
#include <QFrame>
#include <QLabel>
#include <QTimer>

#include "systemstatus.h"


namespace Ui{
class para_servo_torquetable;
}

class para_servo_torquetable : public QWidget{
    Q_OBJECT
private:
    Ui::para_servo_torquetable *ui;
    static para_servo_torquetable* m_pInstance;
    SystemStatus* system;
    int m_idx;
    QList<QLabel*> axisLabelList;
    QList<QList<QLCDNumber*> > lcdNumberList;
    QList<QList<QLabel*> > unitLabelList;
    QList<QList<QPushButton*> > pushButtonList;

public:
    explicit para_servo_torquetable(QWidget *parent = 0);
    ~para_servo_torquetable();

private:
    void add(QString name, QString unit, QString btnLabel);
    void align(int gap);
    void setLabelAlign(QObject *parent);

private slots:
    void on_pushButton_previous_clicked();
    void on_pushButton_next_clicked();
    void inputNumber();
    void DataLoad();
};

#endif // PARA_SERVO_TORQUETABLE_H
