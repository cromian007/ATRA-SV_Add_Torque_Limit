#ifndef MULTITURN_RESET_H
#define MULTITURN_RESET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include "systemstatus.h"

namespace Ui {
class multiturn_reset;
}

class multiturn_reset : public QWidget{
    Q_OBJECT
private:
    Ui::multiturn_reset *ui;
    SystemStatus* system;
    QList<QPushButton*> Lstbtn;
    int axisCount;

private:
    void add(QString name);
    void align(int gap);

public:
    explicit multiturn_reset(QWidget *parent = 0);
    ~multiturn_reset();

private slots:
    void initAxis(const bool &isloaded);
    void encoderReset();
    void on_btn_all_reset_clicked();
};

#endif // MULTITURN_RESET_H
