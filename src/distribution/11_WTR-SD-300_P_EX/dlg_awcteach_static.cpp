#include <math.h>
#include <QDebug>

#include "dlg_awcteach_static.h"
#include "ui_dlg_awcteach_static.h"
#include "dlg_messagebox.h"
#include "mainwindow.h"

dlg_awcteach_static::dlg_awcteach_static(QWidget *parent,
            int teachStn, int totalCycle) : QDialog(parent),
        ui(new Ui::dlg_awcteach_static),
        system(SystemStatus::getInstance()){

    ui->setupUi(this);

    stnNo = teachStn;
    cycleNo = totalCycle;

    setWindowTitle("AWC TEACH");
    move(MainWindow::getInstance()->mapToGlobal(QPoint(50, 30)));

    prevCycle = -1;

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(ontimer()));
}

void dlg_awcteach_static::drwaingTable(){

    QTableWidget* table = ui->tableWidget;
    QStringList columnNames;
    QStringList rowNames;

    columnNames.append("Distance\nA to B");
    columnNames.append("Distance\nC to D");
    columnNames.append("Add\nA and B");
    columnNames.append("Add\nC and D");

    rowNames.append("MAX");
    rowNames.append("MIN");
    rowNames.append("Average");
    rowNames.append("Std Dev");

    for(int i=1; i<=cycleNo; i++){
        rowNames.append(tr("Count %1").arg(i));
    }

    table->setColumnCount(columnNames.size());
    table->setRowCount(rowNames.size());

    table->setHorizontalHeaderLabels(columnNames);
    table->setVerticalHeaderLabels(rowNames);
    table->setSortingEnabled(false);
    #if QT_VERSION < 0x050000
        table->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setResizeMode(QHeaderView::Stretch);
    #else
        table->horizontalHeader()->
                        setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    #endif
}

dlg_awcteach_static::~dlg_awcteach_static(){
    delete ui;
}

void dlg_awcteach_static::on_btn_close_clicked(){
    reject();
}

void dlg_awcteach_static::showEvent(QShowEvent *){    
    drwaingTable();
    m_timer->start(500);
}

void dlg_awcteach_static::hideEvent(QHideEvent *){
    m_timer->stop();
}

void dlg_awcteach_static::ontimer()
{
    cn_variant value;
    QString str = VAR_AWCTEACH_CURCOUNT;

    if(nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, str, &value) != CN_ERR_NONE){
        awc.curCycle = -1;
    }
    else{
        awc.curCycle = value.val.f32 - 1;
    }

    if(prevCycle != awc.curCycle){
        updateStatus();
        prevCycle = awc.curCycle;
    }
}

void dlg_awcteach_static::updateStatus(){

    QStringList valNames;
    QList<cn_variant> values;
    int size;
    int index;
    float child[8] = {0};

    for(int i=1; i<=awc.curCycle; i++){
        valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD).arg(i));
    }

    size = valNames.size();

    valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_AVR));

    nrobo->getVariables(valNames, values);

    for(int i=0; i<size; i++){
        index = (int)floor(i / 4.0) + 1;

        switch(i % 4){
            case 0:
                awc.atob[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.atob_max = (index == 1) ? awc.atob[index]
                                    : fmax(awc.atob_max, awc.atob[index]);
                awc.atob_min = (index == 1) ? awc.atob[index]
                                    : fmin(awc.atob_min, awc.atob[index]);
                break;

            case 1:
                awc.ctod[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.ctod_max = (index == 1) ? awc.ctod[index]
                                    : fmax(awc.ctod_max, awc.ctod[index]);
                awc.ctod_min = (index == 1) ? awc.ctod[index]
                                    : fmin(awc.ctod_min, awc.ctod[index]);
                break;

            case 2:
                awc.anb[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.anb_max = (index == 1) ? awc.anb[index]
                                    : fmax(awc.anb_max, awc.anb[index]);
                awc.anb_min = (index == 1) ? awc.anb[index]
                                    : fmin(awc.anb_min, awc.anb[index]);
                break;

            case 3:
                awc.cnd[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.cnd_max = (index == 1) ? awc.cnd[index]
                                    : fmax(awc.cnd_max, awc.cnd[index]);
                awc.cnd_min = (index == 1) ? awc.cnd[index]
                                    : fmin(awc.cnd_min, awc.cnd[index]);
                break;

            default:
                break;
        }
    }

    awc.atob_avr = (values[size].type == CNVAR_FLOAT)
                                ? values[size].val.f32 : 0;
    awc.ctod_avr = (values[size + 1].type == CNVAR_FLOAT)
                                ? values[size + 1].val.f32 : 0;
    awc.anb_avr = (values[size + 2].type == CNVAR_FLOAT)
                                ? values[size + 2].val.f32 : 0;
    awc.cnd_avr = (values[size + 3].type == CNVAR_FLOAT)
                                ? values[size + 3].val.f32 : 0;

    //Standard Deviation =====================================
    //child = {0,0,0,0,0,0};

    for(int i=1; i<=awc.curCycle; i++){
        child[0] = child[0] + pow((awc.atob[i] - awc.atob_avr), 2.0);
        child[1] = child[1] + pow((awc.ctod[i] - awc.ctod_avr), 2.0);
        child[2] = child[2] + pow((awc.anb[i] - awc.anb_avr), 2.0);
        child[3] = child[3] + pow((awc.cnd[i] - awc.cnd_avr), 2.0);
    }

    awc.atob_dev = sqrt(child[0] / awc.curCycle);
    awc.ctod_dev = sqrt(child[1] / awc.curCycle);
    awc.anb_dev = sqrt(child[2] / awc.curCycle);
    awc.cnd_dev = sqrt(child[3] / awc.curCycle);

    itemView();
}

QTableWidgetItem* dlg_awcteach_static::makeItem(QString str){
    QTableWidgetItem* item = new QTableWidgetItem(str);

    item->setTextAlignment(Qt::AlignCenter);

    return item;
}

QTableWidgetItem* dlg_awcteach_static::makeItem(float value){
    QString strFormat;

    return makeItem(strFormat.sprintf("%5.2f", value));
}

void dlg_awcteach_static::itemView(){

    QTableWidget* table = ui->tableWidget;

    if(awc.curCycle == 0){
        table->setItem(0, 0, makeItem("No Data.."));
    }
    else{

        for(int i=1; i<=awc.curCycle; i++){
            table->setItem(3 + i, 0, makeItem(awc.atob[i]));
            table->setItem(3 + i, 1, makeItem(awc.ctod[i]));
            table->setItem(3 + i, 2, makeItem(awc.anb[i]));
            table->setItem(3 + i, 3, makeItem(awc.cnd[i]));
        }

        // MAXIMUM ================================================
        table->setItem(0, 0, makeItem(awc.atob_max));
        table->setItem(0, 1, makeItem(awc.ctod_max));
        table->setItem(0, 2, makeItem(awc.anb_max));
        table->setItem(0, 3, makeItem(awc.cnd_max));

        // MINIMUM ================================================
        table->setItem(1, 0, makeItem(awc.atob_min));
        table->setItem(1, 1, makeItem(awc.ctod_min));
        table->setItem(1, 2, makeItem(awc.anb_min));
        table->setItem(1, 3, makeItem(awc.cnd_min));

        // AVERAGE ===============================================
        table->setItem(2, 0, makeItem(awc.atob_avr));
        table->setItem(2, 1, makeItem(awc.ctod_avr));
        table->setItem(2, 2, makeItem(awc.anb_avr));
        table->setItem(2, 3, makeItem(awc.cnd_avr));

        // Standard Deviation ================================================
        table->setItem(3, 0, makeItem(awc.atob_dev));
        table->setItem(3, 1, makeItem(awc.ctod_dev));
        table->setItem(3, 2, makeItem(awc.anb_dev));
        table->setItem(3, 3, makeItem(awc.cnd_dev));
    }

    table->show();
}

void dlg_awcteach_static::on_btn_save_clicked(){

    dlg_messagebox msg;

    if(awc.curCycle <= 0){
        msg.msgInfo(MSG_FORBID, "SAVE", "No Exist Save Data..");
        msg.exec();

        return;
    }
    else if(awc.curCycle != cycleNo){
        msg.msgInfo(MSG_QUESTION, "SAVE",
            "Teaching is not complete...\nAre you sure to save Current Data??");

        if(msg.exec() == dlg_messagebox::Rejected){
            return;
        }
    }
    else{
        msg.msgInfo(MSG_QUESTION, "SAVE", "Are you sure\nyou want to save Data?");

        if(msg.exec() == dlg_messagebox::Rejected){
            return;
        }
    }

    dataSave(stnNo);
}

void dlg_awcteach_static::dataSave(int stationNO){

    dlg_messagebox msg;
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;
    int curMasterArm;

    valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_RET_ATOB_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_RET_CTOD_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_RET_APLUSB_AVR));
    valNames.append(tr(VAR_AWC_TEACHING_RET_CPLUSD_AVR));
    valNames.append(VAL_MOTION_CURRENTARM);

    nrobo->getVariables(valNames, values);

    if(values.size() < valNames.size()){
        msg.msgInfo(MSG_FORBID, "SAVE FAIL", "Save failed..\nProgram error");
        msg.exec();
        return;
    }

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            msg.msgInfo(MSG_FORBID, "SAVE FAIL", "Save failed..\nProgram error");
            msg.exec();
            return;
        }
    }

    awc.atob_avr = values[0].val.f32;
    awc.ctod_avr = values[1].val.f32;
    awc.anb_avr = values[2].val.f32;
    awc.cnd_avr = values[3].val.f32;
    awc.ret_atob_avr = values[4].val.f32;
    awc.ret_ctod_avr = values[5].val.f32;
    awc.ret_anb_avr = values[6].val.f32;
    awc.ret_cnd_avr = values[7].val.f32;
    curMasterArm = (int)values[8].val.f32;

    valNames.clear();
    values.clear();

    if(curMasterArm < 1){
        valNames.append(tr(VAR_AWC_DS_EXT_DIS_ATOB_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.atob_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_DIS_CTOD_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ctod_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_ANB_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.anb_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_CND_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.cnd_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_ATOB_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_atob_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_CTOD_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_ctod_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_ANB_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_anb_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_CND_LOW).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_cnd_avr;
        values.append(value);
    }
    else{
        valNames.append(tr(VAR_AWC_DS_EXT_DIS_ATOB_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.atob_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_DIS_CTOD_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ctod_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_ANB_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.anb_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_EXT_ADD_CND_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.cnd_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_ATOB_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_atob_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_DIS_CTOD_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_ctod_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_ANB_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_anb_avr;
        values.append(value);

        valNames.append(tr(VAR_AWC_DS_RET_ADD_CND_UP).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_cnd_avr;
        values.append(value);
    }

    nrobo->setVariables(valNames, values);

    foreach(cn_variant val, values){
        if(val.type == CNVAR_NONE){
            msg.msgInfo(MSG_FORBID, "SAVE FAIL", "Save failed..\nProgram error");
            msg.exec();
            return;
        }
    }

    nrobo->saveVariable();

    msg.msgInfo(MSG_INFORM,"complete","Save Complete!");
    msg.exec();
}
