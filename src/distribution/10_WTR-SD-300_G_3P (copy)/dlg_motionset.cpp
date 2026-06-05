#include "dlg_motionset.h"
#include "ui_dlg_motionset.h"
#include "define_default.h"
#include "mainwindow.h"

#include "dlg_number.h"
#include "clickablewidgets.h"

dlg_motionSet::dlg_motionSet(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dlg_motionSet){

    ui->setupUi(this);
    struct MOTION_SET motion;
    memset(&motion,0,sizeof(struct MOTION_SET));

    setWindowTitle("Motion Setting");
    connect(ui->btn_done,SIGNAL(clicked()), this,SLOT(handdleButton()));
    connect(ui->btn_cancel,SIGNAL(clicked()), this,SLOT(handdleButton()));

#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
    //2024_08_09_shha
    addClickable(&ui->lineEdit_WfrHandlingCnt);
    connect(ui->lineEdit_WfrHandlingCnt, SIGNAL(clicked()), this, SLOT(LineEditClicked()));
#endif
    ui->lineEdit_WfrHandlingCnt->setText(QString::number(settingValue.WaferCount));

    //m_timer = new QTimer(this);
    //connect(m_timer, SIGNAL(timeout()), this, SLOT(on_timer()));


}

dlg_motionSet::~dlg_motionSet(){
    delete ui;
}


void dlg_motionSet::showEvent(QShowEvent *)
{
    //m_timer->start(100);
}

void dlg_motionSet::hideEvent(QShowEvent *)
{
    //m_timer->stop();
}

//void dlg_motionSet::on_timer()
//{
    //if(ui->radioButton_dualarm->isChecked())
    //{
    //    ui->radioButton_upperarm->setChecked(false);
    //    ui->radioButton_lowarm->setChecked(true);
    //}
//}

void dlg_motionSet::handdleButton()
{

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_done)
    {
        //motion setting
        if(ui->radioButton_pick->isChecked()){
            settingValue.motion = PICK_MOTION;
        }
        else if(ui->radioButton_place->isChecked()){
            settingValue.motion = PLACE_MOTION;
        }

        if(ui->radioButton_lowarm->isChecked()){
            settingValue.masterarm = LOWER_ARM;
        }
        else if(ui->radioButton_upperarm->isChecked())
        {
            settingValue.masterarm = UPPER_ARM;
        }

        if(ui->radioButton_singlearm->isChecked())
        {
            settingValue.isDualarm = SINGLE_ARM;
        }
        else if(ui->radioButton_dualarm->isChecked())
        {
            settingValue.isDualarm = DUAL_ARM;
        }

#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV
        //2024_08_09_shha
        QString str = ui->lineEdit_WfrHandlingCnt->text();
        settingValue.WaferCount = str.toInt();
#endif
        accept();
    }
    else if(btn == ui->btn_cancel){
        reject();
    }
}


void dlg_motionSet::valueSetting(MOTION_SET set){

    switch (set.motion) {
        case PICK_MOTION:
            ui->radioButton_pick->setChecked(true);
            break;
        case PLACE_MOTION:
            ui->radioButton_place->setChecked(true);
            break;
        default:
            break;
    }

    //19.01.31 SB
    // ADD master arm, and hint UI
    switch(set.masterarm){
        case LOWER_ARM:
            ui->radioButton_lowarm->setChecked(true);
        break;
        case UPPER_ARM:
            ui->radioButton_upperarm->setChecked(true);
        break;
    }

    switch(set.isDualarm){
        case SINGLE_ARM:
            ui->radioButton_singlearm->setChecked(true);
        break;
        case DUAL_ARM:
            ui->radioButton_dualarm->setChecked(true);
        break;
    }
}

MOTION_SET dlg_motionSet::getValue()
{
    return settingValue;
}

void dlg_motionSet::autoPosition(QWidget *hint){
    QWidget* parentWidget = MainWindow::getInstance()->
                                getSubMenu()->widgetFrame;
    QPoint targetPos;
    targetPos.setX(parentWidget->width() - width() - 5);
    targetPos.setY(parentWidget->height() - height() - 35);
    if(hint){
        QPoint hintPos = hint->mapTo(parentWidget, QPoint(0, 0));

        if((hintPos.x() + (hint->width() / 2.0))
                        > (parentWidget->width() / 2.0)){
            targetPos.setX(0);
        }

        if((hintPos.y() + (hint->height() /2.0))
                        > (parentWidget->height() / 2.0)){
            targetPos.setY(0);
        }
    }
    move(parentWidget->mapToGlobal(targetPos));
}


//2024_08_09_shha
void dlg_motionSet::LineEditClicked()
{
    QLineEdit* lineEdit = qobject_cast<QLineEdit*>(sender());
    dlg_number keypad;

    qDebug("%s >>> Start\n", Q_FUNC_INFO);

    if(lineEdit == ui->lineEdit_WfrHandlingCnt)
    {
        int count;
        if(keypad.exec() == QDialog :: Accepted)
        {
            count = (int)keypad.getFValue();
            qDebug("%s >>> Wafer Count %d\n", Q_FUNC_INFO, count);
            ui->lineEdit_WfrHandlingCnt->setText(QString::number(count));
        }
    }

}
