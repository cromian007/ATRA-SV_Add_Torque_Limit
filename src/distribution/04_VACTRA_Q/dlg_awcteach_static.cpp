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

    columnNames.append("Distance\nA to B Left");
    columnNames.append("Distance\nC to D Left");
    columnNames.append("Add\nA and B Left");
    columnNames.append("Add\nC and D Left");

    columnNames.append("Distance\nA to B Right");
    columnNames.append("Distance\nC to D Right");
    columnNames.append("Add\nA and B Right");
    columnNames.append("Add\nC and D Right");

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

void dlg_awcteach_static::ontimer(){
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
        valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_L).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_L).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_L).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_L).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_R).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_R).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_R).arg(i));
        valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_R).arg(i));
    }

    size = valNames.size();

    valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_AVR_R));

    nrobo->getVariables(valNames, values);

    for(int i=0; i<size; i++){
        index = (int)floor(i / 8.0) + 1;

        switch(i % 8){
            case 0:
                awc.atob_l[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.atob_max_l = (index == 1) ? awc.atob_l[index]
                                    : fmax(awc.atob_max_l, awc.atob_l[index]);
                awc.atob_min_l = (index == 1) ? awc.atob_l[index]
                                    : fmin(awc.atob_min_l, awc.atob_l[index]);
                break;

            case 1:
                awc.ctod_l[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.ctod_max_l = (index == 1) ? awc.ctod_l[index]
                                    : fmax(awc.ctod_max_l, awc.ctod_l[index]);
                awc.ctod_min_l = (index == 1) ? awc.ctod_l[index]
                                    : fmin(awc.ctod_min_l, awc.ctod_l[index]);
                break;

            case 2:
                awc.anb_l[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.anb_max_l = (index == 1) ? awc.anb_l[index]
                                    : fmax(awc.anb_max_l, awc.anb_l[index]);
                awc.anb_min_l = (index == 1) ? awc.anb_l[index]
                                    : fmin(awc.anb_min_l, awc.anb_l[index]);
                break;

            case 3:
                awc.cnd_l[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.cnd_max_l = (index == 1) ? awc.cnd_l[index]
                                    : fmax(awc.cnd_max_l, awc.cnd_l[index]);
                awc.cnd_min_l = (index == 1) ? awc.cnd_l[index]
                                    : fmin(awc.cnd_min_l, awc.cnd_l[index]);
                break;

            case 4:
                awc.atob_r[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.atob_max_r = (index == 1) ? awc.atob_r[index]
                                    : fmax(awc.atob_max_r, awc.atob_r[index]);
                awc.atob_min_r = (index == 1) ? awc.atob_r[index]
                                    : fmin(awc.atob_min_r, awc.atob_r[index]);
                break;

            case 5:
                awc.ctod_r[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.ctod_max_r = (index == 1) ? awc.ctod_r[index]
                                    : fmax(awc.ctod_max_r, awc.ctod_r[index]);
                awc.ctod_min_r = (index == 1) ? awc.ctod_r[index]
                                    : fmin(awc.ctod_min_r, awc.ctod_r[index]);
                break;

            case 6:
                awc.anb_r[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.anb_max_r = (index == 1) ? awc.anb_r[index]
                                    : fmax(awc.anb_max_r, awc.anb_r[index]);
                awc.anb_min_r = (index == 1) ? awc.anb_r[index]
                                    : fmin(awc.anb_min_r, awc.anb_r[index]);
                break;

            case 7:
                awc.cnd_r[index] = (values[i].type == CNVAR_FLOAT)
                                    ? values[i].val.f32 : 0;
                awc.cnd_max_r = (index == 1) ? awc.cnd_r[index]
                                    : fmax(awc.cnd_max_r, awc.cnd_r[index]);
                awc.cnd_min_r = (index == 1) ? awc.cnd_r[index]
                                    : fmin(awc.cnd_min_r, awc.cnd_r[index]);
                break;

            default:
                break;
        }
    }

    awc.atob_avr_l = (values[size].type == CNVAR_FLOAT)
                                ? values[size].val.f32 : 0;
    awc.ctod_avr_l = (values[size + 1].type == CNVAR_FLOAT)
                                ? values[size + 1].val.f32 : 0;
    awc.anb_avr_l = (values[size + 2].type == CNVAR_FLOAT)
                                ? values[size + 2].val.f32 : 0;
    awc.cnd_avr_l = (values[size + 3].type == CNVAR_FLOAT)
                                ? values[size + 3].val.f32 : 0;
    awc.atob_avr_r = (values[size + 4].type == CNVAR_FLOAT)
                                ? values[size + 4].val.f32 : 0;
    awc.ctod_avr_r = (values[size + 5].type == CNVAR_FLOAT)
                                ? values[size + 5].val.f32 : 0;
    awc.anb_avr_r = (values[size + 6].type == CNVAR_FLOAT)
                                ? values[size + 6].val.f32 : 0;
    awc.cnd_avr_r = (values[size + 7].type == CNVAR_FLOAT)
                                ? values[size + 7].val.f32 : 0;

    //Standard Deviation =====================================
    //child = {0,0,0,0,0,0};

    for(int i=1; i<=awc.curCycle; i++){
        child[0] = child[0] + pow((awc.atob_l[i] - awc.atob_avr_l), 2.0);
        child[1] = child[1] + pow((awc.ctod_l[i] - awc.ctod_avr_l), 2.0);
        child[2] = child[2] + pow((awc.anb_l[i] - awc.anb_avr_l), 2.0);
        child[3] = child[3] + pow((awc.cnd_l[i] - awc.cnd_avr_l), 2.0);
        child[4] = child[4] + pow((awc.atob_r[i] - awc.atob_avr_r), 2.0);
        child[5] = child[5] + pow((awc.ctod_r[i] - awc.ctod_avr_r), 2.0);
        child[6] = child[6] + pow((awc.anb_r[i] - awc.anb_avr_r), 2.0);
        child[7] = child[7] + pow((awc.cnd_r[i] - awc.cnd_avr_r), 2.0);
    }

    awc.atob_dev_l = sqrt(child[0] / awc.curCycle);
    awc.ctod_dev_l = sqrt(child[1] / awc.curCycle);
    awc.anb_dev_l = sqrt(child[2] / awc.curCycle);
    awc.cnd_dev_l = sqrt(child[3] / awc.curCycle);
    awc.atob_dev_r = sqrt(child[4] / awc.curCycle);
    awc.ctod_dev_r = sqrt(child[5] / awc.curCycle);
    awc.anb_dev_r = sqrt(child[6] / awc.curCycle);
    awc.cnd_dev_r = sqrt(child[7] / awc.curCycle);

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
            table->setItem(3 + i, 0, makeItem(awc.atob_l[i]));
            table->setItem(3 + i, 1, makeItem(awc.ctod_l[i]));
            table->setItem(3 + i, 2, makeItem(awc.anb_l[i]));
            table->setItem(3 + i, 3, makeItem(awc.cnd_l[i]));
            table->setItem(3 + i, 4, makeItem(awc.atob_r[i]));
            table->setItem(3 + i, 5, makeItem(awc.ctod_r[i]));
            table->setItem(3 + i, 6, makeItem(awc.anb_r[i]));
            table->setItem(3 + i, 7, makeItem(awc.cnd_r[i]));
        }

        // MAXIMUM ================================================
        table->setItem(0, 0, makeItem(awc.atob_max_l));
        table->setItem(0, 1, makeItem(awc.ctod_max_l));
        table->setItem(0, 2, makeItem(awc.anb_max_l));
        table->setItem(0, 3, makeItem(awc.cnd_max_l));
        table->setItem(0, 4, makeItem(awc.atob_max_r));
        table->setItem(0, 5, makeItem(awc.ctod_max_r));
        table->setItem(0, 6, makeItem(awc.anb_max_r));
        table->setItem(0, 7, makeItem(awc.cnd_max_r));

        // MINIMUM ================================================
        table->setItem(1, 0, makeItem(awc.atob_min_l));
        table->setItem(1, 1, makeItem(awc.ctod_min_l));
        table->setItem(1, 2, makeItem(awc.anb_min_l));
        table->setItem(1, 3, makeItem(awc.cnd_min_l));
        table->setItem(1, 4, makeItem(awc.atob_min_r));
        table->setItem(1, 5, makeItem(awc.ctod_min_r));
        table->setItem(1, 6, makeItem(awc.anb_min_r));
        table->setItem(1, 7, makeItem(awc.cnd_min_r));

        // AVERAGE ===============================================
        table->setItem(2, 0, makeItem(awc.atob_avr_l));
        table->setItem(2, 1, makeItem(awc.ctod_avr_l));
        table->setItem(2, 2, makeItem(awc.anb_avr_l));
        table->setItem(2, 3, makeItem(awc.cnd_avr_l));
        table->setItem(2, 4, makeItem(awc.atob_avr_r));
        table->setItem(2, 5, makeItem(awc.ctod_avr_r));
        table->setItem(2, 6, makeItem(awc.anb_avr_r));
        table->setItem(2, 7, makeItem(awc.cnd_avr_r));

        // Standard Deviation ================================================
        table->setItem(3, 0, makeItem(awc.atob_dev_l));
        table->setItem(3, 1, makeItem(awc.ctod_dev_l));
        table->setItem(3, 2, makeItem(awc.anb_dev_l));
        table->setItem(3, 3, makeItem(awc.cnd_dev_l));
        table->setItem(3, 4, makeItem(awc.atob_dev_r));
        table->setItem(3, 5, makeItem(awc.ctod_dev_r));
        table->setItem(3, 6, makeItem(awc.anb_dev_r));
        table->setItem(3, 7, makeItem(awc.cnd_dev_r));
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

    valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_RET_ATOB_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_RET_CTOD_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_RET_APLUSB_AVR_L));
    valNames.append(tr(VAR_AWC_TEACHING_RET_CPLUSD_AVR_L));

    valNames.append(tr(VAR_AWC_TEACHING_EXT_ATOB_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CTOD_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_APLUSB_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_EXT_CPLUSD_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_RET_ATOB_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_RET_CTOD_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_RET_APLUSB_AVR_R));
    valNames.append(tr(VAR_AWC_TEACHING_RET_CPLUSD_AVR_R));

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

    awc.atob_avr_l = values[0].val.f32;
    awc.ctod_avr_l = values[1].val.f32;
    awc.anb_avr_l = values[2].val.f32;
    awc.cnd_avr_l = values[3].val.f32;
    awc.ret_atob_avr_l = values[4].val.f32;
    awc.ret_ctod_avr_l = values[5].val.f32;
    awc.ret_anb_avr_l = values[6].val.f32;
    awc.ret_cnd_avr_l = values[7].val.f32;

    awc.atob_avr_r = values[8].val.f32;
    awc.ctod_avr_r = values[9].val.f32;
    awc.anb_avr_r = values[10].val.f32;
    awc.cnd_avr_r = values[11].val.f32;
    awc.ret_atob_avr_r = values[12].val.f32;
    awc.ret_ctod_avr_r = values[13].val.f32;
    awc.ret_anb_avr_r = values[14].val.f32;
    awc.ret_cnd_avr_r = values[15].val.f32;

    curMasterArm = (int)values[16].val.f32;

    valNames.clear();
    values.clear();

    if(curMasterArm < 1){
        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.atob_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ctod_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_ANB_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.anb_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_CND_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.cnd_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_atob_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_ctod_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_ANB_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_anb_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_CND_LL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_cnd_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.atob_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ctod_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_ANB_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.anb_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_CND_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.cnd_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_atob_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_ctod_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_ANB_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_anb_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_CND_LR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_cnd_avr_r;
        values.append(value);
    }
    else{
        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.atob_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ctod_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_ANB_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.anb_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_CND_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.cnd_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_atob_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_ctod_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_ANB_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_anb_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_CND_UL).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_cnd_avr_l;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_DIS_ATOB_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.atob_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_DIS_CTOD_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ctod_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_ANB_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.anb_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_EXT_ADD_CND_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.cnd_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_ATOB_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_atob_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_DIS_CTOD_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_ctod_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_ANB_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_anb_avr_r;
        values.append(value);

        valNames.append(tr(VAR_AWC_RET_ADD_CND_UR).arg(stationNO));
        value.type = CNVAR_FLOAT;
        value.val.f32 = awc.ret_cnd_avr_r;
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
