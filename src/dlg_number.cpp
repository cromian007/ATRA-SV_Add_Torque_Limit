#include <QDebug>

#include "mainwindow.h"
#include "dlg_messagebox.h"
#include "dlg_number.h"
#include "ui_dlg_number.h"


dlg_number::dlg_number(QWidget *parent) : QDialog(parent),
        ui(new Ui::dlg_number){
    ui->setupUi(this);

    setWindowTitle("Input Number");
    fValue = 0.0f;

    curLocaFunc = NULL;

    ui->btn_curloca->hide();

    QObjectList elements = this->children();

    foreach(QObject* element, elements){
        if(QWidget* widget = qobject_cast<QWidget*>(element)){
            if(widget != ui->numberInput){
                widget->setFocusPolicy(Qt::NoFocus);
            }

            if(QPushButton* button = qobject_cast<QPushButton*>(widget)){
                connect(button, SIGNAL(clicked()), this, SLOT(handdleButton()));
            }
        }
    }

    setModal(true);
}

dlg_number::~dlg_number(){
    delete ui;
}

int dlg_number::execCurLoca(){
    ui->btn_curloca->show();

    return QDialog::exec();
}

int dlg_number::exec(){
    ui->btn_curloca->hide();

    return QDialog::exec();
}

void dlg_number::setCurLocaFunction(QString (*func)()){
    curLocaFunc = func;
}

void dlg_number::handdleButton(){
    dlg_messagebox msg;

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if((btn->text().length() == 1) && (btn->text().at(0).isNumber())){
            ui->numberInput->insert(btn->text());
        }
        else if(btn == ui->btnDot){
            if(!ui->numberInput->text().contains(".")){
                if((ui->numberInput->text().length() == 0) ||
                        (ui->numberInput->text() == "-")){
                    ui->numberInput->insert("0");
                }
                ui->numberInput->insert(".");
            }
        }
        else if(btn == ui->btnDel){
            ui->numberInput->backspace();
        }
        else if(btn == ui->btnClear){
            ui->numberInput->clear();
        }
        else if(btn == ui->btnMinus){
            if(ui->numberInput->text().contains("-")){
                ui->numberInput->setText(ui->numberInput->text().remove("-"));
            }
            else{
                ui->numberInput->setText(ui->numberInput->text().insert(0, "-"));
            }
        }
        else if(btn == ui->btnCancel){
            reject();
        }
        else if(btn == ui->btnOK){
            if(ui->numberInput->text().length() == 0){
                msg.msgInfo(MSG_FORBID, "error", "Input the Number!");
                msg.exec();

                return;
            }
            else{
                bool isOk;

                fValue = ui->numberInput->text().toFloat(&isOk);
                if(isOk){
                    accept();
                }
                else{
                    msg.msgInfo(MSG_FORBID, "error", "Number Input Error..");
                    msg.exec();
                    return;
                }
            }
        }
        else if(btn == ui->btn_curloca){
            if(curLocaFunc != NULL){
                ui->numberInput->setText(curLocaFunc());
            }
        }
        else{
            msg.msgInfo(MSG_FORBID, "error", "Number Input Error..");
            msg.exec();

            return;
        }
    }
    else{
        msg.msgInfo(MSG_FORBID, "error", "Number Input Error..");
        msg.exec();

        return;
    }
}

float dlg_number::getFValue(){
    return fValue;
}

void dlg_number::autoPosition(QWidget *hint){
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


