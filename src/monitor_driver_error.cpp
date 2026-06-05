#include "monitor_driver_error.h"
#include "ui_monitor_driver_error.h"

monitor_driver_error* monitor_driver_error::m_pInstance = NULL;

monitor_driver_error* monitor_driver_error::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new monitor_driver_error();
    }
    return m_pInstance;
}


monitor_driver_error::monitor_driver_error(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::monitor_driver_error)
{
    ui->setupUi(this);
    connect(ui->pushButton,SIGNAL(clicked()),this,SLOT(fnGetDriverErrorCheck()));
}

void monitor_driver_error::showEvent(QShowEvent *){

}

void monitor_driver_error::hideEvent(QHideEvent *){

}

monitor_driver_error::~monitor_driver_error()
{
    delete ui;
}

void monitor_driver_error::fnGetDriverErrorCheck()
{
    int args[1] = {0x4DA00220};
    int argLength = 1;
    unsigned long dataList[4];
    unsigned long saEcatError[DEF_MAX_NUM_AXIS];//num_max_driver
    int iSlaveCnt = 0;
    int iDriverSlaveCnt = 0;
    QVector <CNR_SLAVE_TYPE> qvecValues;


    memset(dataList,0,sizeof(dataList));
    memset(saEcatError,0x00,sizeof(saEcatError));

    nrobo->getSlaveCount(iSlaveCnt);
    nrobo->getSlaveType(qvecValues);


    for(int i = 0; i<iSlaveCnt; i++){
        if(qvecValues[i] == CNR_SLAVE_DRIVER)
        {
            nrobo->getSDO(i,args,argLength,dataList);
            saEcatError[iDriverSlaveCnt] = (dataList[0] & 0x7FFF);
            iDriverSlaveCnt++;
        }
    }

    ui->lineEdit_driver1->setText(QString::number(saEcatError[0]>>8)+"."+QString::number(saEcatError[0]& 0x0FF));
    ui->lineEdit_driver2->setText(QString::number(saEcatError[1]>>8)+"."+QString::number(saEcatError[1]& 0x0FF));
    ui->lineEdit_driver3->setText(QString::number(saEcatError[2]>>8)+"."+QString::number(saEcatError[2]& 0x0FF));
    ui->lineEdit_driver4->setText(QString::number(saEcatError[3]>>8)+"."+QString::number(saEcatError[3]& 0x0FF));
    ui->lineEdit_driver5->setText(QString::number(saEcatError[4]>>8)+"."+QString::number(saEcatError[4]& 0x0FF));

    ui->lineEdit_driver6->setText(QString::number(saEcatError[5]>>8)+"."+QString::number(saEcatError[5]& 0x0FF));
    ui->lineEdit_driver7->setText(QString::number(saEcatError[6]>>8)+"."+QString::number(saEcatError[6]& 0x0FF));
    ui->lineEdit_driver8->setText(QString::number(saEcatError[7]>>8)+"."+QString::number(saEcatError[7]& 0x0FF));
    ui->lineEdit_driver9->setText(QString::number(saEcatError[8]>>8)+"."+QString::number(saEcatError[8]& 0x0FF));
    ui->lineEdit_driver10->setText(QString::number(saEcatError[9]>>8)+"."+QString::number(saEcatError[9]& 0x0FF));
}


