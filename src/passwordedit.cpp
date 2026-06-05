#include "passwordedit.h"
#include "ui_passwordedit.h"
#include "dlg_messagebox.h"
#include "mainwindow.h"


PasswordEdit::PasswordEdit(QWidget *parent) : QDialog(parent),
        ui(new Ui::PasswordEdit){
    ui->setupUi(this);

    setWindowTitle("PASSWORD SETTING");

    move(MainWindow::getInstance()->mapToGlobal(QPoint(110,115)));

    ui->label_inform->setText("Set\nPassword");
    ui->label_inform->setAlignment(Qt::AlignCenter);
    ui->lineEdit_password->setAlignment(Qt::AlignCenter);

    isSecond = false;

    foreach(QObject* element, this->children()){
        if(QPushButton* button = qobject_cast<QPushButton*>(element)){
            connect(button, SIGNAL(clicked()), this, SLOT(handdleButton()));
        }
    }
}

PasswordEdit::~PasswordEdit(){
    delete ui;
}

void PasswordEdit::setLevel(LOGIN_LEVEL lev){
    curLevel = lev;

    switch(curLevel){
        case LEVEL_1:
            ui->lineEdit_password->setMaxLength(DEF_PASS_LENGTH_LEV1);
            break;

        case LEVEL_2:
            ui->lineEdit_password->setMaxLength(DEF_PASS_LENGTH_LEV2);
            break;

        case LEVEL_3:
            ui->lineEdit_password->setMaxLength(DEF_PASS_LENGTH_LEV3);
            break;

        default:
            ui->lineEdit_password->setMaxLength(DEF_PASS_LENGTH_UNDEF);
            break;
    }
}

void PasswordEdit::handdleButton(){
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if((btn->text().length() == 1 && btn->text().at(0).isNumber())){
            ui->lineEdit_password->insert(btn->text());
        }
        else if(btn == ui->btnClear){
            ui->lineEdit_password->clear();
        }
        else if(btn == ui->btnDel){
            ui->lineEdit_password->backspace();
        }
        else if(btn == ui->btnCancel){
            reject();
        }
        else if(btn == ui->btnOK){
            if(ckLength() || isSecond){
                if(ckPassword()){
                    ui->label_inform->setText("Set\nPassword");

                    accept();
                }
                else{
                    ui->label_inform->setText("Retype\nPassword");
                }
            }
        }
    }
}

bool PasswordEdit::ckLength(){
    dlg_messagebox msg;
    int length = ui->lineEdit_password->text().length();
    int compLength = 0;

    switch(curLevel){
        case LEVEL_1:
            compLength = DEF_PASS_LENGTH_LEV1;
            break;

        case LEVEL_2:
            compLength = DEF_PASS_LENGTH_LEV2;
            break;

        case LEVEL_3:
            compLength = DEF_PASS_LENGTH_LEV3;
            break;

        default:
            compLength = DEF_PASS_LENGTH_UNDEF;
            break;
    }

    if(length != compLength){
        msg.msgInfo(MSG_FORBID, "critical",
            tr("Password setting failed :\nlevel %1 password length is %2!!")
                    .arg((int)curLevel).arg(compLength));
        msg.exec();

        return false;
    }

    return true;
}

bool PasswordEdit::ckPassword(){
    dlg_messagebox msg;

    if(!isSecond){
        pw_1st = ui->lineEdit_password->text();

        ui->lineEdit_password->clear();

        isSecond = true;
    }
    else{
        pw_2nd = ui->lineEdit_password->text();

        if(pw_1st == pw_2nd){
            ui->lineEdit_password->clear();

            isSecond = false;

            return true;
        }
        else{
            msg.msgInfo(MSG_FORBID,"Registration Fail","Password is not consistent");
            msg.exec();
        }
    }

    return false;
}

