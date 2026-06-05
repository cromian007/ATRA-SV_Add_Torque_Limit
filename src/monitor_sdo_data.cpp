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

    g_isMessage = false;
    backupBatWarning = false;

    sdoThread->moveToThread(&mainThread);

    QObject::connect(&mainThread, SIGNAL(started()),sdoThread,SLOT(sdoReadPacket()));

    memset(sdoThread->g_saLoad,0,sizeof(sdoThread->g_saLoad));

    connect(SDOreadThread::getInstance(),SIGNAL(warningOccured()),
            this,SLOT(messageOn()));
    connect(SDOreadThread::getInstance(),SIGNAL(warningOccured()),
            this,SLOT(backupBatFlagOn()));
    connect(SDOreadThread::getInstance(),SIGNAL(noOccured()),
            this,SLOT(backupBatFlagOff()));
}

void monitor_sdo_data::startThread(){
    mainThread.start();
}

void monitor_sdo_data::messageOn(){

    if(!g_isMessage){

        dlg_messagebox msg;

        msg.msgInfo(MSG_WARNING, "Encoder Battery Warning", "Low Encoder Battery voltage is Detected.\nPlease Change Encoder Battery and Reboot.");
        g_isMessage = true;

        if(msg.exec() == dlg_messagebox::Accepted){
            g_isMessage = false;
        }
    }
}

void SDOreadThread::sdoReadPacket(){

    while(1){
        int args[2] = {0,0};
        int argLength = 2;
        unsigned long dataList[5];
        int iSlaveCnt = 0;
        int iDriverSlaveCnt = 0;
        int iStatus = 0;
        int iWaringFlag = 0;
        int iIoCnt = 0;
        QVector <CNR_SLAVE_TYPE> qvecValues;

        g_bWarning = false;

        memset(dataList,0,sizeof(dataList));

        nrobo->getSlaveCount(iSlaveCnt);
        nrobo->getSlaveType(qvecValues);

        args[0] = SDO_INDEX_OVERLOAD_FACTOR;
        args[1] = SDO_INDEX_ERROR_CODE;

        for(int i = 0; i<iSlaveCnt; i++)
        {

           if(qvecValues[i] == CNR_SLAVE_DRIVER)
           {
               crEcat->getSlaveStatus(i-iIoCnt,iStatus);

               iWaringFlag = iStatus & 0x80;

               //iWaringFlag = 00000000 (0x00) -> No warning
               //iWaringFlag = 10000000 (0x80) -> Warning

               if(iWaringFlag == 0x80)
               { //is Warning?
                   argLength = 2;
                   nrobo->getSDO(i,args,argLength,dataList);

                   if((dataList[1] & 0x00A2) == 0xA2)
                   { //Backup Battery Alarm On
                       if(!g_bWarning)
                       {
                           g_bWarning = true;
                           emit warningOccured();
                       }
                   }
                   else
                   { //Backup Battery Alarm Off
                       emit noOccured();
                   }
               }
               else
               {
                   argLength = 1;
                   nrobo->getSDO(i,args,argLength,dataList);
               }

               g_saLoad[iDriverSlaveCnt] = dataList[0];
               iDriverSlaveCnt++;
           }
           else
           {
               iIoCnt++;
           }
        }

        usleep(5000000);
    }
}

void monitor_sdo_data::backupBatFlagOn(){
    backupBatWarning = true;
}

void monitor_sdo_data::backupBatFlagOff(){
    backupBatWarning = false;
}

bool monitor_sdo_data::isBackupBatWarning(){
    return backupBatWarning;
}

int monitor_sdo_data :: getOverload(short *overload)
{
    for(int i=0; i < DEF_MAX_NUM_AXIS; i++)
        overload[i] = sdoThread->g_saLoad[i];

    return 0;
}
