#include <math.h>
#include <QDebug>

#include "setuptorquelimit.h"
#include "dlg_number.h"


SetupTorqueLimit::SetupTorqueLimit(QWidget *parent) : QWidget(parent),
        system(SystemStatus::getInstance()),
        monBtn(new QPushButton("START", this)),
        isStart(false)
{
    setGeometry(0, 0, 620, 315);

    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(initWidget(bool)));
    connect(monBtn, SIGNAL(clicked()), this, SLOT(onStart()));
}

void SetupTorqueLimit::initWidget(const bool &isConf){
    if(isConf){
        int axisNum = system->getNumAxis();

        for(int i=1; i<=axisNum; i++){
            add(tr("M_%1").arg(i));
        }

        align(10, 50, 40, 70.0f);

        updateData();
    }
}

void SetupTorqueLimit::add(QString name){
    SETUP_AXIS setAxis = {
        new QLabel(name, this),
        {new ClickableLineEdit("-", this), new ClickableLineEdit("-", this)},
        {new QLabel("%", this), new QLabel("%", this)},
        new QPushButton("SAVE", this)
    };

    setAxis.name->setAlignment(Qt::AlignCenter);

    for(int i=0; i<2; i++){
        setAxis.data[i]->setAlignment(Qt::AlignCenter);
        connect(setAxis.data[i], SIGNAL(clicked()), this, SLOT(onDataEdit()));

        setAxis.unit[i]->setAlignment(Qt::AlignCenter);
    }

    connect(setAxis.btn, SIGNAL(clicked()), this, SLOT(onSave()));

    axisList.append(setAxis);
}

void SetupTorqueLimit::align(int gap, int wName, int hName, float perData){
    int size = axisList.size();
    float dataSetWidth = ((width() - wName) / 3.0f) - gap;
    float dataWidth = (dataSetWidth - gap) * perData / 100.0f;
    float unitWidth = dataSetWidth - dataWidth;
    float dataHeight = (height() - hName) / (float)size - gap;
    QLabel* dataName[2] = {new QLabel("MIN", this), new QLabel("MAX", this)};
    int pos[2] = {0, 0};

    dataName[0]->setGeometry(wName, 0, dataSetWidth, hName);
    dataName[0]->setAlignment(Qt::AlignCenter);
    dataName[1]->setGeometry(wName + dataSetWidth, 0, dataSetWidth, hName);
    dataName[1]->setAlignment(Qt::AlignCenter);

    for(int i=0; i<size; i++){
        pos[0] = wName + gap;
        pos[1] = hName + (dataHeight + gap) * i;

        axisList[i].name->setGeometry(0, pos[1], wName, dataHeight);

        for(int j=0; j<2; j++){
            axisList[i].data[j]->setGeometry(pos[0], pos[1], dataWidth, dataHeight);

            pos[0] += dataWidth;

            axisList[i].unit[j]->setGeometry(pos[0], pos[1], unitWidth, dataHeight);

            pos[0] += unitWidth + gap;
        }

        axisList[i].btn->setGeometry(pos[0], pos[1],
                    (dataSetWidth / 2.0f) - gap, dataHeight);
    }

    pos[0] += dataSetWidth / 2.0f;

    monBtn->setGeometry(pos[0], hName,
                (dataSetWidth / 2.0f) - gap, height() - hName - gap);
}

void SetupTorqueLimit::onDataEdit(){
    if(QLineEdit* edit = qobject_cast<QLineEdit*>(sender())){
        dlg_number numDlg;

        numDlg.autoPosition(edit);

        if(numDlg.exec() == QDialog::Accepted){
            QString str;

            str.sprintf("%.1f", numDlg.getFValue());

            edit->setText(str);
        }
    }
}

void SetupTorqueLimit::onSave(){
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        int size = axisList.size();

        for(int i=0; i<size; i++){
            if(axisList[i].btn == btn){
                QStringList valNames;
                QList<cn_variant> values;
                cn_variant value;

                valNames.append(tr(DEF_TORQUELIM_MIN).arg(i));
                value.type = CNVAR_FLOAT;
                value.val.f32 = axisList[i].data[0]->text().toFloat();
                values.append(value);

                valNames.append(tr(DEF_TORQUELIM_MAX).arg(i));
                value.type = CNVAR_FLOAT;
                value.val.f32 = axisList[i].data[1]->text().toFloat();
                values.append(value);

                nrobo->setVariables(valNames, values);
                nrobo->saveVariable();
                break;
            }
        }

        updateData();
    }
}

void SetupTorqueLimit::updateData(){
    QStringList valNames;
    QList<cn_variant> values;
    int size = axisList.size();

    valNames.append(DEF_TORQUELIM_START);

    for(int i=0; i<size; i++){
        valNames.append(tr(DEF_TORQUELIM_MIN).arg(i));
        valNames.append(tr(DEF_TORQUELIM_MAX).arg(i));
    }

    nrobo->getVariables(valNames, values);

    QStringList results;

    foreach(cn_variant value, values){
        results.append(ckValue(value));
    }

    if(results.size() > 0){
        isStart = results[0].toFloat() == 1.0f;
    }
    else{
        isStart = false;
    }

    for(int i=0; i<size; i++){
        short torque[2] = {-5000, 5000};
        int iData = (i * 2) + 1;
        QString str;

        if(results[iData] != "-"){
            torque[0] = results[iData].toFloat() * 10;
        }

        iData++;

        if(results[iData] != "-"){
            torque[1] = results[iData].toFloat() * 10;
        }

#ifdef DEF_TYPE_LIB
        nrobo->setTorqueLimitValue(i, torque[1], torque[0]);
#endif
        str.sprintf("%.1f", torque[0] / 10.0f);
        axisList[i].data[0]->setText(str);
        str.sprintf("%.1f", torque[1] / 10.0f);
        axisList[i].data[1]->setText(str);
    }

#ifdef DEF_TYPE_LIB
    nrobo->setTorqueLimitMonitorFlag(isStart);
#endif

    if(isStart){
        monBtn->setText("STOP");
    }
    else{
        monBtn->setText("START");
    }
}

void SetupTorqueLimit::onStart(){
    QString valName = DEF_TORQUELIM_START;
    cn_variant value;

    value.val.f32 = isStart ? 0.0f : 1.0f;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
    nrobo->saveVariable();

    updateData();
}

QString SetupTorqueLimit::ckValue(cn_variant value){
    QString retVal = "-";

    if((value.type == CNVAR_FLOAT) && (!isnan(value.val.f32))){
        retVal.sprintf("%.1f", value.val.f32);
    }

    return retVal;
}

