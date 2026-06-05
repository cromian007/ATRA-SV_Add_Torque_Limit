#include "monitor_axis_count.h"
#include "ui_monitor_axis_count.h"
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

    valNames.append(DEF_VAL_ZAXISCOUNT);
    valNames.append(DEF_VAL_TAXISCOUNT);
    valNames.append(DEF_VAL_RAXISCOUNT);

    nrobo->getVariables(valNames,values);

    ui->lineEdit_count_z->setText(QString::number(values[0].val.f32));
    ui->lineEdit_count_t->setText(QString::number(values[1].val.f32));
    ui->lineEdit_count_r->setText(QString::number(values[2].val.f32));
}

void monitor_axis_count::on_reset_btn_clicked()
{
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;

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

    nrobo->setVariables(valNames, values);
}

void monitor_axis_count::on_smooth_on_btn_clicked()
{
    msg = new dlg_messagebox(this);

    QString valName = VAR_MOVE_ACCURACY;
    cn_variant value;
    value.val.f32 = 300.0f;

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
