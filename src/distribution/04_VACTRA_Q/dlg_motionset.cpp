#include "dlg_motionset.h"
#include "ui_dlg_motionset.h"
#include "define_default.h"
#include "mainwindow.h"

dlg_motionSet::dlg_motionSet(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dlg_motionSet){

    ui->setupUi(this);
    struct MOTION_SET motion;
    memset(&motion,0,sizeof(struct MOTION_SET));

    setWindowTitle("Motion Setting");
    connect(ui->btn_done,SIGNAL(clicked()),
            this,SLOT(handdleButton()));
    connect(ui->btn_cancel,SIGNAL(clicked()),
            this,SLOT(handdleButton()));
}

dlg_motionSet::~dlg_motionSet(){
    delete ui;
}

void dlg_motionSet::showEvent(QShowEvent *){

}

void dlg_motionSet::handdleButton(){

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_done){
        //motion setting
        if(ui->radioButton_pick->isChecked()){
            settingValue.motion = PICK_MOTION;
            settingValue.ext_motion = NORMAL_MOTION;
        }
        else if(ui->radioButton_place->isChecked()){
            settingValue.motion = PLACE_MOTION;
            settingValue.ext_motion = NORMAL_MOTION;
        }
        else if(ui->radioButton_ex_pick->isChecked()){
            settingValue.motion = PICK_MOTION;
            settingValue.ext_motion = EXTEND_MOTION;
        }
        else if(ui->radioButton_ex_place->isChecked()){
            settingValue.motion = PLACE_MOTION;
            settingValue.ext_motion = EXTEND_MOTION;
        }
        else if(ui->radioButton_re_pick->isChecked()){
            settingValue.motion = PICK_MOTION;
            settingValue.ext_motion = RETRACT_MOTION;
        }
        else if(ui->radioButton_re_place->isChecked()){
            settingValue.motion = PLACE_MOTION;
            settingValue.ext_motion = RETRACT_MOTION;
        }

        if(ui->radioButton_lowarm->isChecked()){
            settingValue.arm = LOWER_ARM;
        }
        else if(ui->radioButton_upperarm->isChecked()){
            settingValue.arm = UPPER_ARM;
        }

        if(ui->radioButton_left_single_arm->isChecked()){
            settingValue.dualArm = SINGLE_LEFT_ARM;
        }
        else if(ui->radioButton_right_single_arm->isChecked()){
            settingValue.dualArm = SINGLE_RIGHT_ARM;
        }
        else if(ui->radioButton_dualarm->isChecked()){
            settingValue.dualArm = DUAL_ARM;
        }

        accept();
    }
    else if(btn == ui->btn_cancel){
        reject();
    }
}


void dlg_motionSet::valueSetting(MOTION_SET set){

    switch (set.motion) {
        case PICK_MOTION:        
            if(set.ext_motion == NORMAL_MOTION){
                ui->radioButton_pick->setChecked(true);
            }
            else if(set.ext_motion == EXTEND_MOTION){
                ui->radioButton_ex_pick->setChecked(true);
            }
            else if(set.ext_motion == RETRACT_MOTION){
                ui->radioButton_re_pick->setChecked(true);
            }
            break;
        case PLACE_MOTION:
            if(set.ext_motion == NORMAL_MOTION){
                ui->radioButton_place->setChecked(true);
            }
            else if(set.ext_motion == EXTEND_MOTION){
                ui->radioButton_ex_place->setChecked(true);
            }
            else if(set.ext_motion == RETRACT_MOTION){
                ui->radioButton_re_place->setChecked(true);
            }
            break;
        default:
            break;
    }

    switch(set.arm){
        case LOWER_ARM:
            ui->radioButton_lowarm->setChecked(true);
            break;
        case UPPER_ARM:
            ui->radioButton_upperarm->setChecked(true);
            break;
    }

    switch(set.dualArm){
        case SINGLE_LEFT_ARM:
            ui->radioButton_left_single_arm->setChecked(true);
            break;
        case SINGLE_RIGHT_ARM:
            ui->radioButton_right_single_arm->setChecked(true);
            break;
        case DUAL_ARM:
            ui->radioButton_dualarm->setChecked(true);
            break;
    }
}

MOTION_SET dlg_motionSet::getValue(){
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
