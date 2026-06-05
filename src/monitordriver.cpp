#include <stdio.h>
#include <time.h>
#include <QProcess>
#include <QDebug>

#include "monitordriver.h"
#include "formsubmenu.h"


SlaveThread::SlaveThread(QObject* parent) : QThread(parent){

}

void SlaveThread::setParams(int nSlave, int iTab, QTableWidget *curTable){
    numSlaves = nSlave;
    tabIndex = iTab;
    table = curTable;
}

void SlaveThread::run(){
    QProcess bash;
    QList<int> regList;

    regList.append(0x0300);
    regList.append(0x0301);
    regList.append(0x0310);

    for(int i=0; i<numSlaves; i++){
        for(int j=0; j<regList.size(); j++){
            bash.start(tr("ethercat reg_read -p %1 %2 0x01").arg(i)
                                            .arg(regList[j] + tabIndex));
            bash.waitForFinished();

            QTableWidgetItem* item =
                    new QTableWidgetItem(QString(bash.readLine(5)));
            item->setTextAlignment(Qt::AlignCenter);

            table->setItem(i, j, item);
        }
    }
}


MonitorDriver::MonitorDriver(QWidget *parent) : QWidget(parent),
        dataTab(new QTabWidget(this)),
        readThread(new SlaveThread(this)){
    if(FormSubMenu* uperWidget = qobject_cast<FormSubMenu*>(parent)){
        setGeometry(0, 0, uperWidget->widgetFrame->width(),
                        uperWidget->widgetFrame->height());
    }
    else{
        setGeometry(0, 0, 620, 350);
    }

    updateNumSlaves();

    initWidget();

    connect(readThread, SIGNAL(finished()), this, SLOT(onReadFinished()));
}

void MonitorDriver::updateNumSlaves(){
    QProcess bash;
    QString key = "Slaves:";
    QString result;
    bool isData = false;

    bash.start("ethercat master");
    bash.waitForFinished(-1);

    while(!bash.atEnd() && !isData){
        result = QString(bash.readLine());

        if(result.contains(key)){
            isData = true;
        }
    }

    result.remove(key);
    result = result.trimmed();

    numSlaves = result.toInt();
}

void MonitorDriver::initWidget(){
    int gap = 20;
    int pbWidth = 100;
    int tabWidth = width() - (gap * 3) - pbWidth;

    dataTab->clear();
    dataTab->setGeometry(gap, gap, tabWidth, height() - (gap * 2));

    for(int i=0; i<4; i++){
        dataTab->addTab(genTable(), tr("port%1").arg(i));
    }

    pbRead = new QPushButton("READ", this);
    pbRead->setGeometry(tabWidth + (gap * 2), gap, pbWidth, 145);

    connect(pbRead, SIGNAL(clicked()), this, SLOT(onRead()));
}

QTableWidget* MonitorDriver::genTable(){
    QTableWidget* table = new QTableWidget(this);
    QStringList columnNames;
    QStringList rowNames;

    columnNames.append(" CRC error count ");
    columnNames.append(" RX error count ");
    columnNames.append(" Link lost count ");

    table->setGeometry(0, 0, dataTab->width(), dataTab->height());
    table->setColumnCount(columnNames.size());
    table->setHorizontalHeaderLabels(columnNames);

    for(int i=1; i<=numSlaves; i++){
        rowNames.append(tr("Slave_%1").arg(i));
    }

    table->setRowCount(numSlaves);
    table->setVerticalHeaderLabels(rowNames);

    return table;
}

void MonitorDriver::onRead(){
    pbRead->setEnabled(false);

    readThread->setParams(numSlaves, dataTab->currentIndex(),
            qobject_cast<QTableWidget*>(dataTab->currentWidget()));

    readThread->start(QThread::LowPriority);
}

void MonitorDriver::onReadFinished(){
    pbRead->setEnabled(true);
}

