#include "monitor_awc.h"
#include "ui_monitor_awc.h"
#include <QTableWidget>
#include <QTimer>

#define MAX_SIZE 5

monitor_awc* monitor_awc::m_pInstance = NULL;

monitor_awc* monitor_awc::getInstance()
{
    if(m_pInstance == NULL)
    {
        m_pInstance = new monitor_awc();
    }

    return m_pInstance;
}

monitor_awc::monitor_awc(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::monitor_awc),
    system(SystemStatus::getInstance())
{
    ui->setupUi(this);

    drawingTable();

    oldDataExt.CurData[0] = 0.0f;
    oldDataExt.CurData[1] = 0.0f;
    oldDataRet.CurData[0] = 0.0f;
    oldDataRet.CurData[1] = 0.0f;

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(ontimer()));
}

monitor_awc::~monitor_awc()
{
    delete ui;
}

void monitor_awc::showEvent(QShowEvent *){
    m_timer->start(500);
}

void monitor_awc::hideEvent(QHideEvent *){
    m_timer->stop();
}

void monitor_awc::drawingTable(){

    QTableWidget* tableExt = ui->tableWidget_ext;
    QTableWidget* tableRet = ui->tableWidget_ret;
    QStringList columnNames;
    QStringList rowNames;

    columnNames.append("DX");
    columnNames.append("DY");

    for(int i=1; i<=MAX_SIZE; i++){
        rowNames.append(tr("Count %1").arg(i));
    }

    tableExt->setColumnCount(columnNames.size());
    tableExt->setRowCount(rowNames.size());
    tableRet->setColumnCount(columnNames.size());
    tableRet->setRowCount(rowNames.size());

    tableExt->setHorizontalHeaderLabels(columnNames);
    tableExt->setVerticalHeaderLabels(rowNames);
    tableExt->setSortingEnabled(false);
    #if QT_VERSION < 0x050000
        tableExt->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
        tableExt->verticalHeader()->setResizeMode(QHeaderView::Stretch);
    #else
        tableExt->horizontalHeader()->
                        setSectionResizeMode(QHeaderView::Stretch);
        tableExt->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    #endif

    tableRet->setHorizontalHeaderLabels(columnNames);
    tableRet->setVerticalHeaderLabels(rowNames);
    tableRet->setSortingEnabled(false);
    #if QT_VERSION < 0x050000
        tableRet->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
        tableRet->verticalHeader()->setResizeMode(QHeaderView::Stretch);
    #else
        tableRet->horizontalHeader()->
                        setSectionResizeMode(QHeaderView::Stretch);
        tableRet->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    #endif
}

void monitor_awc::ontimer(){

    QStringList valNames;
    QList<cn_variant> values;

    valNames.append(DEF_VAR_IS_EXTAWCXCOR);
    valNames.append(DEF_VAR_IS_EXTAWCYCOR);
    valNames.append(DEF_VAR_IS_RETAWCXCOR);
    valNames.append(DEF_VAR_IS_RETAWCYCOR);

    nrobo->getVariables(valNames,values);

    ui->lineEdit_ext_dx->setText(QString::number(values[0].val.f32));
    ui->lineEdit_ext_dy->setText(QString::number(values[1].val.f32));
    ui->lineEdit_ret_dx->setText(QString::number(values[2].val.f32));
    ui->lineEdit_ret_dy->setText(QString::number(values[3].val.f32));

    dataExt.CurData[0] = values[0].val.f32;
    dataExt.CurData[1] = values[1].val.f32;

    dataRet.CurData[0] = values[2].val.f32;
    dataRet.CurData[1] = values[3].val.f32;

    if( (oldDataExt.CurData[0] != dataExt.CurData[0]) ||
        (oldDataExt.CurData[1] != dataExt.CurData[1])){

        if(lstDataExt.size() < MAX_SIZE){
            lstDataExt.append(dataExt);
        }
        else{
            lstDataExt[MAX_SIZE-1] = lstDataExt[MAX_SIZE-2];
            lstDataExt[MAX_SIZE-2] = lstDataExt[MAX_SIZE-3];
            lstDataExt[MAX_SIZE-3] = lstDataExt[MAX_SIZE-4];
            lstDataExt[MAX_SIZE-4] = lstDataExt[MAX_SIZE-5];
            lstDataExt[MAX_SIZE-5] = dataExt;
        }

        for(int i=0; i<lstDataExt.size(); i++){
            ui->tableWidget_ext->setItem(i,0,makeItem(lstDataExt[i].CurData[0]));
            ui->tableWidget_ext->setItem(i,1,makeItem(lstDataExt[i].CurData[1]));
        }

        oldDataExt = dataExt;
    }


    if( (oldDataRet.CurData[0] != dataRet.CurData[0]) ||
        (oldDataRet.CurData[1] != dataRet.CurData[1])){

        if(lstDataRet.size() < MAX_SIZE){
            lstDataRet.append(dataRet);
        }
        else{
            lstDataRet[MAX_SIZE-1] = lstDataRet[MAX_SIZE-2];
            lstDataRet[MAX_SIZE-2] = lstDataRet[MAX_SIZE-3];
            lstDataRet[MAX_SIZE-3] = lstDataRet[MAX_SIZE-4];
            lstDataRet[MAX_SIZE-4] = lstDataRet[MAX_SIZE-5];
            lstDataRet[MAX_SIZE-5] = dataRet;
        }

        for(int i=0; i<lstDataRet.size(); i++){
            ui->tableWidget_ret->setItem(i,0,makeItem(lstDataRet[i].CurData[0]));
            ui->tableWidget_ret->setItem(i,1,makeItem(lstDataRet[i].CurData[1]));
        }

        oldDataRet = dataRet;
    }
}

QTableWidgetItem* monitor_awc::makeItem(QString str){
    QTableWidgetItem* item = new QTableWidgetItem(str);

    item->setTextAlignment(Qt::AlignCenter);

    return item;
}

QTableWidgetItem* monitor_awc::makeItem(float value){
    QString strFormat;

    return makeItem(strFormat.sprintf("%5.2f", value));
}
