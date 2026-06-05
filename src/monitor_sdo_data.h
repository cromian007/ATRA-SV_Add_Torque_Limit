#ifndef MONITOR_SDO_DATA
#define MONITOR_SDO_DATA

#include <QWidget>
#include <QCoreApplication>
#include <QThread>
#include "unistd.h"
#include "define_default.h"
#include "systemstatus.h"
#include <QMessageBox>

#if (CURRENT_MOTOR_DRIVER == MOTOR_DRIVER_PANASONIC)
#define SDO_INDEX_OVERLOAD_FACTOR       0x4D290010
#define SDO_INDEX_ERROR_CODE          0x603F0010

#elif (CURRENT_MOTOR_DRIVER == MOTOR_DRIVER_SERVOTRONIX)
#define SDO_INDEX_OVERLOAD_FACTOR       0x4D290010
#define SDO_INDEX_ERROR_CODE          0x603F0010
#endif

class SDOreadThread: public QObject
{
    Q_OBJECT
private :
    static SDOreadThread* instance;
    //explicit SDOreadThread(QObject *parent = 0);

public :
    explicit SDOreadThread(QObject *parent = 0):QObject(parent){}
    static SDOreadThread* getInstance();
    short g_saLoad[DEF_MAX_NUM_AXIS];//You can use up to the return nember of "system->getNumAxis()"
    short g_laSpeed[DEF_MAX_NUM_AXIS];//You can use up to the return nember of "system->getNumAxis()"
    bool g_bWarning;
    //~SDOreadThread();

signals :
    void finished();
    void warningOccured();
    void noOccured();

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
    bool g_isMessage;
    bool backupBatWarning;

public :
    explicit monitor_sdo_data(QObject *parnet = 0);
    static monitor_sdo_data* getInstance();
    void startThread();
    bool isBackupBatWarning();
    int getOverload(short *overload);

public slots:
    void messageOn();
    void backupBatFlagOn();
    void backupBatFlagOff();
};

#endif // MONITOR_SDO_DATA

