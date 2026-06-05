#ifndef SETUP_DRIVER_SERIAL_H
#define SETUP_DRIVER_SERIAL_H
/*
 * SB 2018.10.24
 * add Driver serial compare and read
 * main function
 * compareSerialNum() , readMotorSerial(), LoadSerialData()
*/

#include <QWidget>
#include <QPushButton>
#include <QLCDNumber>
#include <QFrame>
#include <QLineEdit>
#include <QLabel>

#include "systemstatus.h"

enum{
    DRIVER_1_SERIAL=1,
    DRIVER_2_SERIAL,
    DRIVER_3_SERIAL,
    DRIVER_4_SERIAL,
    DRIVER_5_SERIAL,
    DRIVER_6_SERIAL,
    DRIVER_7_SERIAL,
    DRIVER_8_SERIAL
};

namespace Ui{
class setup_driver_serial;
}

class setup_driver_serial :public QWidget{
    Q_OBJECT

public:
    ~setup_driver_serial();
    static setup_driver_serial* getInstance();
    virtual void showEvent(QShowEvent *);
    explicit setup_driver_serial(QWidget *parent = 0);

private :
    Ui::setup_driver_serial *ui;
    SystemStatus* system;
    static setup_driver_serial* m_pInstance;

    /* add line edit and push button */
    void add(QString name, QString btnEditLabel);
    void align(int gap);
    /* get each serial number */
    int readMotorSerial(int axisnum);
    /* load serial data t/p driver serial */
    void LoadSerialData();
    /* compare serial num load data and read data */

    QList<QLabel*> LstaxiLab;
    QList<QPushButton*> LstEditbtn;
    QList<QPushButton*> LstZerobtn;
    QList<QLineEdit*> LstLcd1;
    QList<QLineEdit*> LstLcd2;

    int axisCount;

private slots:
    /* get each serial number slots */
    void readserial();
    /* read btn -> read all driver serial number */
    void readAllSerial();
    /* make ui setup_driver_serial */
    void initAxis(const bool &isloaded);
    /* save all serial to t/p variable*/
    void saveAllSerial();
};

#endif // SETUP_DRIVER_SERIAL_H
