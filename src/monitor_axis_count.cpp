#include "monitor_axis_count.h"
#include "ui_monitor_axis_count.h"
#include "dlg_messagebox.h"
#include <QTimer>
#include <QDebug>

monitor_axis_count::monitor_axis_count(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::monitor_axis_count)
{
    ui->setupUi(this);

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(ontimer()));
}

monitor_axis_count::~monitor_axis_count()
{
    delete ui;
}

void monitor_axis_count::showEvent(QShowEvent *){
    m_timer->start(500);
}

void monitor_axis_count::hideEvent(QHideEvent *){
    m_timer->stop();
}

void monitor_axis_count::ontimer(){

    QStringList valNames;
    QList<cn_variant> values;
    QString valName;
    cn_variant value;
    float fGetAccuracy;

    int izAxis = 0;
    int itAxis = 0;
    int irAxis = 0;
    int izAxisOverflow = 0;
    int itAxisOverflow = 0;
    int irAxisOverflow = 0;

    valNames.append(DEF_VAL_ZAXISCOUNT);
    valNames.append(DEF_VAL_TAXISCOUNT);
    valNames.append(DEF_VAL_RAXISCOUNT);

    valNames.append(DEF_VAL_ZAXISCOUNT_OVERFLOW);
    valNames.append(DEF_VAL_TAXISCOUNT_OVERFLOW);
    valNames.append(DEF_VAL_RAXISCOUNT_OVERFLOW);

    nrobo->getVariables(valNames,values);

    izAxis = (int)(values[0].val.f32 + 0.5);
    itAxis = (int)(values[1].val.f32 + 0.5);
    irAxis = (int)(values[2].val.f32 + 0.5);
    izAxisOverflow = (int)(values[3].val.f32 + 0.5);
    itAxisOverflow = (int)(values[4].val.f32 + 0.5);
    irAxisOverflow = (int)(values[5].val.f32 + 0.5);

    ui->lineEdit_count_z->setText(QString::number(izAxis));
    ui->lineEdit_count_t->setText(QString::number(itAxis));
    ui->lineEdit_count_r->setText(QString::number(irAxis));

    ui->lineEdit_count_z_overflow->setText(QString::number(izAxisOverflow));
    ui->lineEdit_count_t_overflow->setText(QString::number(itAxisOverflow));
    ui->lineEdit_count_r_overflow->setText(QString::number(irAxisOverflow));

    valName = VAR_MOVE_ACCURACY;
    nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, &value);
    fGetAccuracy = value.val.f32;

    //qDebug()<<fGetAccuracy;
    if(fGetAccuracy != 0){
        ui->smooth_on_btn->setChecked(true);
        ui->smooth_off_btn->setChecked(false);
    }
    else{
        ui->smooth_on_btn->setChecked(false);
        ui->smooth_off_btn->setChecked(true);
    }
}

void monitor_axis_count::on_reset_btn_clicked()
{
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;
    dlg_messagebox msg;

    valNames.append(DEF_VAL_ZAXISCOUNT);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0f;
    values.append(value);

    valNames.append(DEF_VAL_TAXISCOUNT);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0f;
    values.append(value);

    valNames.append(DEF_VAL_RAXISCOUNT);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0f;
    values.append(value);

    valNames.append(DEF_VAL_ZAXISCOUNT_OVERFLOW);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0f;
    values.append(value);

    valNames.append(DEF_VAL_TAXISCOUNT_OVERFLOW);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0f;
    values.append(value);

    valNames.append(DEF_VAL_RAXISCOUNT_OVERFLOW);
    value.type = CNVAR_FLOAT;
    value.val.f32 = 0.0f;
    values.append(value);


    if(nrobo->setVariables(valNames,values) == 0){
        nrobo->saveVariable();
        msg.msgInfo(MSG_INFORM, "critical","Working Count Reset Complete");
        msg.exec();
        return;
    }
}

void monitor_axis_count::on_smooth_on_btn_clicked()
{
    msg = new dlg_messagebox(this);

    QString valName = VAR_MOVE_ACCURACY;
    cn_variant value;
    value.val.f32 = 100.0f;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    msg->msgInfo(MSG_INFORM, "setting", "SMOOTHING MOTION ON");
    msg->exec();

}

void monitor_axis_count::on_smooth_off_btn_clicked()
{
    msg = new dlg_messagebox(this);

    QString valName = VAR_MOVE_ACCURACY;
    cn_variant value;
    value.val.f32 = 0.0f;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER,valName, value, true);
    msg->msgInfo(MSG_INFORM, "setting", "SMOOTHING MOTION OFF");
    msg->exec();
}
