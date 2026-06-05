//#include <QHeaderView>

#include "setuphostmanager.h"
#include "userparamter.h"

SetupHostManager::SetupHostManager(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 315);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 280));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("TCP-IP", comm_host_tcpip::getInstance());
//    addMenu("RS-232", new Rs232Manager(this));

    alignBtnsHorizontal(5);
}

Rs232Manager::Rs232Manager(QWidget *parent) :
        QWidget(parent),
//        rs232(new SerialComm(this)),
        table(new QTableWidget(this)){
    setGeometry(0, 0, 620, 280);

    initTable();
}

void Rs232Manager::initTable(){
    table->setGeometry(10, 10, 500, 295);
    QStringList headers;

    headers.append("BAUDRATE");
    headers.append("DATA BIT");
    headers.append("PARITY BIT");
    headers.append("STOP BIT");
    table->setRowCount(headers.size());
    table->setVerticalHeaderLabels(headers);
//#if QT_VERSION >= 0x050000
//    table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//#else
//    table->verticalHeader()->setResizeMode(QHeaderView::Stretch);
//#endif
}

void Rs232Manager::updateTable(const bool &isUpdate){
    if(isUpdate){

    }
}

