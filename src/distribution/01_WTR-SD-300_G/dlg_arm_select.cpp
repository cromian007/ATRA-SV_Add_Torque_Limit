#include "dlg_arm_select.h"
#include "ui_dlg_arm_select.h"
#include "define_default.h"
#include "systemstatus.h"
#include "mainwindow.h"
#include "qdebug.h"

dlg_arm_select::dlg_arm_select(QWidget *parent):
    QDialog(parent),
    ui(new::Ui::dlg_arm_select){

    ui->setupUi(this);
    setWindowTitle("Master&Hint Arm Setting");

    struct ARM_HINT_SELECT armset;
    memset(&armset,0,sizeof(struct ARM_HINT_SELECT));

    connect(ui->pushButton_done,SIGNAL(clicked()),
            this,SLOT(handdleButton()));

    connect(ui->pushButton_cancle,SIGNAL(clicked()),
            this,SLOT(handdleButton()));
}

dlg_arm_select::~dlg_arm_select(){
    delete ui;
}

void dlg_arm_select::showEvent(QShowEvent *){

}

void dlg_arm_select::handdleButton(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->pushButton_done){
        if(ui->radioButton_lowarm->isChecked()){
            settingValue.armsel = LOWER_ARM;
        }
        if(ui->radioButton_upperarm->isChecked()){
            settingValue.armsel = UPPER_ARM;
        }

        if(ui->radioButton_hint0->isChecked()){
            settingValue.hintsel = HINT_MODE0;
        }
        if(ui->radioButton_hint1->isChecked()){
            settingValue.hintsel = HINT_MODE1;
        }
        if(ui->radioButton_hint2->isChecked()){
            settingValue.hintsel = HINT_MODE2;
        }
        if(ui->radioButton_hint3->isChecked()){
            settingValue.hintsel = HINT_MODE3;
        }
        if(ui->radioButton_hint4->isChecked()){
            settingValue.hintsel = HINT_MODE4;
        }

        accept();
    }

    else if(btn == ui->pushButton_cancle){
       reject();
    }

    //qDebug()<<"MASTER ARM SEL : "<< settingValue.armsel;
   // qDebug()<<"HINT SEL : "<<settingValue.hintsel;
}

void dlg_arm_select::valueSetting(ARM_HINT_SELECT set){

    switch(set.armsel){
        case LOWER_ARM:
            ui->radioButton_lowarm->setChecked(true);
            break;
        case UPPER_ARM:
            ui->radioButton_upperarm->setChecked(true);
            break;
        default :
            break;
    }

    switch(set.hintsel){
        case HINT_MODE0 :
            ui->radioButton_hint0->setChecked(true);
            break;
        case HINT_MODE1 :
            ui->radioButton_hint1->setChecked(true);
            break;
        case HINT_MODE2 :
            ui->radioButton_hint2->setChecked(true);
            break;
        case HINT_MODE3 :
            ui->radioButton_hint3->setChecked(true);
            break;
        case HINT_MODE4 :
            ui->radioButton_hint4->setChecked(true);
        default :
            break;
    }
}

ARM_HINT_SELECT dlg_arm_select::getVlue(){
    return settingValue;
}

void dlg_arm_select::autoPosition(QWidget *hint){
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

