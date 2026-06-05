#ifndef COMM_HOST_TCPIP_H
#define COMM_HOST_TCPIP_H

#include <QNetworkInterface>
#include <QNetworkAddressEntry>
#include <QWidget>
#include <QProcess>
#include <QLineEdit>

#include "userparamter.h"
#include "clickablewidgets.h"
#include "dlg_number.h"
#include "comm_interface.h"
#include "comm_log.h"
#include "comm_version_01.h"

#define DEF_TCP_DATA_IP         "ip"
#define DEF_TCP_DATA_MASK       "subnet_mask"
#define DEF_TCP_DATA_PORT       "port"
#define DEF_TCP_DATA_TYPE       "type"
#define DEF_TCP_DATA_WATCHDOG   "watchdog"

enum COMM_TYPE{
    COMM_NONE,  COMM_VER_01
};

namespace Ui {
class comm_host_tcpip;
}

class comm_host_tcpip : public QWidget
{
    Q_OBJECT

public:
    ~comm_host_tcpip();
    static comm_host_tcpip* getInstance();
    void setIp(QString ip, QString mask);

private:
    Ui::comm_host_tcpip *ui;
    explicit comm_host_tcpip(QWidget *parent = 0);
    static comm_host_tcpip* instance;

    QString curIP;
    QString curMask;
    int curPort;
    COMM_TYPE curType;
    int watchdog;
    comm_interface* server;

    void addEvent(QLineEdit** line);
    void initWidgets();
    void getParams();
    void getCurIp();
    void updateView();

private slots:
    void onLableClicked();
    void onSaveButton();
};

#endif // COMM_HOST_TCPIP_H

