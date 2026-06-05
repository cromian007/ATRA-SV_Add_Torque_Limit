#include <QDebug>

#include "dlg_iomanager.h"
#include "ui_dlg_iomanager.h"
#include "dlg_keyboard.h"
#include "dlg_number.h"
#include "dlg_messagebox.h"
#include "mainwindow.h"


dlg_iomanager::dlg_iomanager(QWidget *parent) : QDialog(parent),
        ui(new Ui::dlg_iomanager){
    ui->setupUi(this);

    setWindowTitle("I/O Manage");

    ui->btn_input->setChecked(true);
    ui->btn_Acon->setChecked(true);
    ui->btn_robot->setChecked(true);

    foreach(QObject* obj, this->children()){
        if(QPushButton* btn = qobject_cast<QPushButton*>(obj)){
            connect(btn, SIGNAL(clicked()), this, SLOT(handleButton()));
        }
    }
}

dlg_iomanager::~dlg_iomanager(){
    delete ui;
}

void dlg_iomanager::handleButton(){
    dlg_messagebox msg;
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if(btn == ui->btn_input){
            ui->btn_input->setChecked(true);
            ui->btn_output->setChecked(false);
        }
        else if(btn == ui->btn_output){
            ui->btn_input->setChecked(false);
            ui->btn_output->setChecked(true);
        }
        else if(btn == ui->btn_Acon){
            ui->btn_Acon->setChecked(true);
            ui->btn_Bcon->setChecked(false);
        }
        else if(btn == ui->btn_Bcon){
            ui->btn_Acon->setChecked(false);
            ui->btn_Bcon->setChecked(true);
        }
        else if(btn == ui->btn_robot){
            ui->btn_robot->setChecked(true);
            ui->btn_system->setChecked(false);
            ui->btn_ext->setChecked(false);
        }
        else if(btn == ui->btn_system){
            ui->btn_robot->setChecked(false);
            ui->btn_system->setChecked(true);
            ui->btn_ext->setChecked(false);
        }
        else if(btn == ui->btn_ext){
            ui->btn_robot->setChecked(false);
            ui->btn_system->setChecked(false);
            ui->btn_ext->setChecked(true);
        }
        else if(btn == ui->btn_edit_port){
            dlg_number dlg;
            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(480,115)));
            if(dlg.exec()){
                float num = dlg.getFValue();

                if((num != (int)num) || (num <= 0)){
                    msg.msgInfo(MSG_FORBID, "critical", "Invalid Value..");
                    msg.exec();

                    return;
                }
                ui->lied_port->setText(QString::number(num));
            }
            else{
                return;
            }
        }
        else if(btn == ui->btn_edit_label){
            dlg_keyboard dlg;
            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(40,40)));
            dlg.keyBoardSetting(ui->lied_label->text());

            if(dlg.exec()){
                ui->lied_label->setText(dlg.getSValue());
            }
            else{
                return;
            }
        }
        else if(btn == ui->btn_edit_mainLabel){
            dlg_keyboard dlg;
            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(40,40)));
            dlg.keyBoardSetting(ui->lied_mainLabel->text());

            if(dlg.exec()){
                ui->lied_mainLabel->setText(dlg.getSValue());
            }
            else{
                return;
            }
        }
        else if(btn == ui->btn_veiwTogl){
            if(ui->btn_veiwTogl->isChecked()){
                ui->btn_veiwTogl->setChecked(true);
                ui->btn_veiwTogl->setText("ON");
            }
            else{
                ui->btn_veiwTogl->setChecked(false);
                ui->btn_veiwTogl->setText("OFF");
            }
        }
        else if(btn == ui->btn_done){
            if(ui->lied_label->text() == NULL || ui->lied_mainLabel->text() == NULL){
                msg.msgInfo(MSG_FORBID, "critical", "Input the name!");
                msg.exec();

                return;
            }

            if(ui->btn_robot->isChecked()){
                setIO.ctgry = ROBOT;
            }
            else if(ui->btn_system->isChecked()){
                setIO.ctgry = SYSTEM;
            }
            else if(ui->btn_ext->isChecked()){
                setIO.ctgry = EXTERNAL;
            }
            else{
                setIO.ctgry = ROBOT;
            }

            setIO.isInput = ui->btn_input->isChecked();
            setIO.port = ui->lied_port->text().toInt();
            setIO.name = ui->lied_label->text();
            setIO.isAcon = ui->btn_Acon->isChecked();
            setIO.mainName = ui->lied_mainLabel->text();
            setIO.isView = ui->btn_veiwTogl->isChecked();

            accept();
        }
        else if(btn == ui->btn_cancel){
            reject();
        }
    }
}

void dlg_iomanager::setting(DIO ioinfo){
    if(ioinfo.isInput){
        ui->btn_input->setChecked(true);
        ui->btn_output->setChecked(false);
    }
    else{
        ui->btn_input->setChecked(false);
        ui->btn_output->setChecked(true);
    }

    if(ioinfo.isAcon){
        ui->btn_Acon->setChecked(true);
        ui->btn_Bcon->setChecked(false);
    }
    else{
        ui->btn_Acon->setChecked(false);
        ui->btn_Bcon->setChecked(true);
    }

    switch (ioinfo.ctgry) {
    case ROBOT:
        ui->btn_robot->setChecked(true);
        ui->btn_system->setChecked(false);
        ui->btn_ext->setChecked(false);
        break;
    case SYSTEM:
        ui->btn_robot->setChecked(false);
        ui->btn_system->setChecked(true);
        ui->btn_ext->setChecked(false);
        break;
    case EXTERNAL:
        ui->btn_robot->setChecked(false);
        ui->btn_system->setChecked(false);
        ui->btn_ext->setChecked(true);
        break;
    default:
        break;
    }


    if(ioinfo.isView){
        ui->btn_veiwTogl->setChecked(true);
        ui->btn_veiwTogl->setText("ON");
    }
    else{
        ui->btn_veiwTogl->setChecked(false);
        ui->btn_veiwTogl->setText("OFF");
    }

    ui->lied_label->setText(ioinfo.name);
    ui->lied_mainLabel->setText(ioinfo.mainName);
    ui->lied_port->setText(QString::number(ioinfo.port));
}

DIO dlg_iomanager::getSetIO(){
    return setIO;
}
