#ifndef SETUPHOSTMANAGER_H
#define SETUPHOSTMANAGER_H

#include <QWidget>
#include <QTableWidget>

#include "formsubmenu.h"
#include "comm_host_tcpip.h"
//#include "serialcomm.h"

class SetupHostManager : public FormSubMenu{
public:
    SetupHostManager(QWidget* parent = 0);
};

class Rs232Manager : public QWidget{
    Q_OBJECT
private:
//    SerialComm* rs232;
    QTableWidget* table;

public:
    explicit Rs232Manager(QWidget* parent = 0);

private:
    void initTable();

private slots:
    void updateTable(const bool &isUpdate);
};

#endif // SETUPHOSTMANAGER_H
