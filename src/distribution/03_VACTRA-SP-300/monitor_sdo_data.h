#ifndef MONITOR_SDO_DATA
#define MONITOR_SDO_DATA

#include <QWidget>
#include <QCoreApplication>
#include <QThread>

class SDOreadThread: public QObject
{
    Q_OBJECT
private :
    static SDOreadThread* instance;
    //explicit SDOreadThread(QObject *parent = 0);

public :
    explicit SDOreadThread(QObject *parent = 0):QObject(parent){}
    static SDOreadThread* getInstance();
    short g_saLoad[4];
    //~SDOreadThread();
signals :
    void finished();

public slots:
    void sdoReadPacket();
};

class monitor_sdo_data : public QObject
{
    Q_OBJECT

private :
    static monitor_sdo_data* instance;
    QThread mainThread;
    SDOreadThread* sdoThread;

public :
    explicit monitor_sdo_data(QObject *parnet = 0);
    static monitor_sdo_data* getInstance();
    void startThread();
};



#endif // MONITOR_SDO_DATA

