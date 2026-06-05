#include "monitor_sdo_data.h"
#include "mainwindow.h"
#include <QDebug>
#include <QThread>

SDOreadThread* SDOreadThread::instance = NULL;
SDOreadThread* SDOreadThread::getInstance(){
    if(instance == NULL){
        instance = new SDOreadThread();
    }
    return instance;
}

monitor_sdo_data* monitor_sdo_data::instance = NULL;

monitor_sdo_data* monitor_sdo_data::getInstance(){
    if(instance == NULL){
        instance = new monitor_sdo_data();
    }
    return instance;
}

monitor_sdo_data::monitor_sdo_data(QObject *parent):QObject(parent),
    sdoThread(SDOreadThread::getInstance()){
    sdoThread->moveToThread(&mainThread);
    //mainThread.setPriority(QThread::LowPriority);
    QObject::connect(&mainThread, SIGNAL(started()),sdoThread,SLOT(sdoReadPacket()));
    memset(sdoThread->g_saLoad,0,sizeof(sdoThread->g_saLoad));
}

void monitor_sdo_data::startThread(){
    mainThread.start();
}

void SDOreadThread::sdoReadPacket()
{
    while(1){
        int args[1] = {0x4D290010};
        int argLength = 1;
        unsigned long dataList[4];

        int axisCount = nrobo->getAxisCount();

        memset(dataList,0,sizeof(dataList));

        for(int i = 0; i<axisCount; i++){
//           nrobo->getSDO(i,args,argLength,dataList);
            g_saLoad[i] = dataList[0];
        }

        usleep(1000000);
    }
}
