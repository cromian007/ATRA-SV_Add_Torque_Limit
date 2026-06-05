#include <QWidget>
#include <QMessageBox>
#include <QDebug>

#include "dlg_keyboard.h"
#include "ui_dlg_keyboard.h"
#include "mainwindow.h"
#include "dlg_messagebox.h"
#include "job_teach_program.h"

dlg_keyboard::dlg_keyboard(QWidget *parent) : QDialog(parent),
        ui(new Ui::dlg_keyboard){
    ui->setupUi(this);

    setWindowTitle("Input");

    foreach (QObject* child, this->children()){
        foreach(QObject* element, child->children()){
            if(QWidget *widget = qobject_cast<QWidget *>(element)){
                if(widget != ui->lineEdit_keyboard){
                    widget->setFocusPolicy(Qt::NoFocus);
                }
                if(QPushButton *button = qobject_cast<QPushButton *>(widget)){
                    connect(button, SIGNAL(clicked()),
                        this, SLOT(handdleButton()));
                    buttons.append(button);
                }
            }
        }
    }

    enErrorHandle(true);
}

dlg_keyboard::~dlg_keyboard(){
    delete ui;
}

void dlg_keyboard::keyBoardSetting(const QString &contents){
    ui->lineEdit_keyboard->setText(contents);
}


void dlg_keyboard::on_btn_shft()
{
    if(ui->btn_shft->isChecked()){
        foreach (QPushButton *button, buttons){
            if(button->text().length() == 1){
                QChar val = button->text().at(0);

                if(val.isLetter()){
                    button->setText(button->text().toUpper());
                }
            }
        }

        ui->btn_minus->setText("-");
    }
    else{
        foreach (QPushButton *button, buttons){
            if(button->text().length() == 1){
                QChar val = button->text().at(0);

                if(val.isLetter()){
                    button->setText(button->text().toLower());
                }
            }
        }

        ui->btn_minus->setText("_");
    }
}

void dlg_keyboard::handdleButton(){
    if(QPushButton *btn = qobject_cast<QPushButton *>(sender())){
        if(btn == ui->btn_delete){
            ui->lineEdit_keyboard->del();
        }
        else if(btn == ui->btn_OK){
            sValue = ui->lineEdit_keyboard->text();

            accept();
        }
        else if(btn == ui->btn_cancel){
            reject();
        }
        else if(btn == ui->btn_shft){
            on_btn_shft();
        }
        else if(btn == ui->btn_curmov_left){
            ui->lineEdit_keyboard->cursorBackward(false,1);
        }
        else if(btn == ui->btn_curmov_right){
            ui->lineEdit_keyboard->cursorForward(false,1);
        }
        else if(btn == ui->btn_back){
            ui->lineEdit_keyboard->backspace();
        }
        else if(btn == ui->btn_clear){
            ui->lineEdit_keyboard->clear();
        }
        else if(btn == ui->btn_space){
            ui->lineEdit_keyboard->insert(" ");
        }
        else if(btn->text().length() == 1){
            ui->lineEdit_keyboard->insert(btn->text());
        }
        else{
            emit error("Not defined button");
        }
    }
    else{
        emit error("Not from button");
    }
}

QString dlg_keyboard::getSValue(){
    return sValue;
}

int dlg_keyboard::handleError(const QString &msg){
    QMessageBox msgBox;

    msgBox.setIcon(QMessageBox::Critical);
    msgBox.setText(tr("Keyboard input error"));
    msgBox.setInformativeText(msg);
    msgBox.setStandardButtons(QMessageBox::Ok);
    msgBox.setDefaultButton(QMessageBox::Ok);

    return msgBox.exec();
}

void dlg_keyboard::enErrorHandle(bool enable){
    if(enable){
        connect(this, SIGNAL(error(QString)), this, SLOT(handleError(QString)));
    }
    else{
        disconnect(this, SIGNAL(error(QString)), this, SLOT(handleError(QString)));
    }
}

int dlg_keyboard::executeStr(QString oriStr){
    ui->lineEdit_keyboard->setText(oriStr);

    return exec();
}

