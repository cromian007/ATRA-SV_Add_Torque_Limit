#include <QDebug>

#include "job_teach_data.h"
#include "ui_job_teach_data.h"
#include "dlg_number.h"


job_teach_data::job_teach_data(QWidget *parent) : QWidget(parent),
        ui(new Ui::job_teach_data),
        axis(SetupJogAxis::getInstance()){
    ui->setupUi(this);

    connect(axis, SIGNAL(axisUpdate()), this, SLOT(initTable()));
}

job_teach_data::~job_teach_data(){
    delete ui;
}

void job_teach_data::initTable(){
    QTableWidget* tbl;
    QStringList labels;

    labels.append("Name");
    labels.append("Value");

    setBaseTabel(ui->tableWidget_job_teach_data_number, labels);
    setBaseTabel(ui->tableWidget_job_teach_data_string, labels);

    for(int i=0; i<DEF_NUM_COORD; i++){
        int nAxis = axis->getNumAxis(i);
        QList<AXIS_INFO> infos = axis->getAxisList(i);
        QMap<int, AXIS_INFO> sortMap;

        foreach(AXIS_INFO info, infos){
            sortMap.insert(info.id, info);
        }

        infos.clear();

        foreach(int id, sortMap.keys()){
            infos.append(sortMap[id]);
        }

        labels.clear();
        labels.append("Name");

        foreach(AXIS_INFO info, infos){
            labels.append(info.name);
        }

        switch(i){
            case 0:
                tbl = ui->tableWidget_job_teach_data_joint;
                break;

            case 1:
                tbl = ui->tableWidget_job_teach_data_trans;
                break;

            default:
                return;
        }

        setBaseTabel(tbl, labels);

        for(int j=1; j<nAxis; j++){
            tbl->setColumnWidth(j, 75);
        }
    }
}

void job_teach_data::setBaseTabel(QTableWidget *table, QStringList labels){
    table->setColumnCount(labels.size());
    table->setHorizontalHeaderLabels(labels);
    table->setColumnWidth(0, 230);
    table->horizontalHeader()->setStretchLastSection(true);
    table->horizontalHeader()->setMinimumWidth(30);
    table->verticalHeader()->setMinimumWidth(25);
#if (QT_VERSION < 0x050000)
    table->verticalHeader()->setResizeMode(QHeaderView::Interactive);
#else
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
#endif
    table->setSortingEnabled(false);
}

void job_teach_data::showEvent(QShowEvent *){
    regenData();
}

void job_teach_data::regenData(){
    for(int i=1; i<=4; i++){
        QTableWidget* table;
        QStringList valNames;
        QVector<cn_variant> values;

        switch(i) {
            case 1:
                table = ui->tableWidget_job_teach_data_joint;
                break;

            case 2:
                table = ui->tableWidget_job_teach_data_trans;
                break;

            case 3:
                table = ui->tableWidget_job_teach_data_number;
                break;

            case 4:
                table = ui->tableWidget_job_teach_data_string;
                break;

            default:
                table = NULL;
        }

        if(table != NULL){
            table->clearContents();

            nrobo->getVariableList(i, valNames, values);

            int numValues = valNames.size();
            int numDatas = table->columnCount() - 1;

            table->setRowCount(numValues);

            for(int j=0; j<numValues; j++){
                table->setItem(j, 0, new QTableWidgetItem(valNames[j]));

                for(int k=0; k<numDatas;){
                    QString strData;

                    switch(i){
                        case 1:
                            strData.sprintf("%.3f", values[j].val.joint.joint[k]);
                            break;

                        case 2:
                            if(k < 3){
                                strData.sprintf("%.3f", values[j].val.trans.p[k]);
                            }
                            else if(k < 6){
                                strData.sprintf("%.3f", values[j].val.trans.eu[k - 3]);
                            }
                            else if(k < 12){
                                strData.sprintf("%.3f", values[j].val.trans.ext[k - 6]);
                            }
                            break;

                        case 3:
                            strData.sprintf("%.3f", values[j].val.f32);
                            break;

                        case 4:
                            strData.sprintf("%s", values[j].val.str);
                            break;

                        default:    ;
                    }

                    table->setItem(j, ++k, new QTableWidgetItem(strData));
                }
            }
        }
    }
}

