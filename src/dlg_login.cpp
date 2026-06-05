#include <QDebug>

#include "dlg_login.h"
#include "ui_dlg_login.h"
#include "setup_device_client.h"


dlg_login* dlg_login::m_pInstance = NULL;

dlg_login* dlg_login::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new dlg_login();
    }

    return m_pInstance;
}

dlg_login::dlg_login(QWidget *parent) : QDialog(parent),
        ui(new Ui::dlg_login){
    ui->setupUi(this);

    setWindowTitle("LOGIN");
    curLevel = LOG_OUT;

    foreach(QObject* element, this->children()){
        if(QPushButton* btn = qobject_cast<QPushButton*>(element)){
            connect(btn, SIGNAL(clicked()), this, SLOT(handdleButton()));
        }
    }

    ui->lineEdit_password->setMaxLength(6);
    ui->lineEdit_password->setAlignment(Qt::AlignCenter);

    ui->widget->hide();
}

dlg_login::~dlg_login(){
    delete ui;
}

void dlg_login::handdleButton(){
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        if((btn->text().length() == 1) && btn->text().at(0).isNumber()){
            ui->lineEdit_password->insert(btn->text());
        }
        else if(btn == ui->btnDel){
            ui->lineEdit_password->backspace();
        }
        else if(btn == ui->btnClear){
            ui->lineEdit_password->clear();
        }
        else if(btn == ui->btn_cancel){
            reject();
        }
        else if(btn == ui->btn_login){
            if(ui->btn_login->text() == "LOGOUT"){
                logOutStatus();
            }
            else{
                comparePwd();
            }
        }
    }
}

void dlg_login::logOutStatus(){

    ui->widget->hide();
    ui->btn_login->setText("LOGIN");
    ui->label_info->setText("Please input the Password");

    emit levelChange(LOG_OUT);
}


void dlg_login::comparePwd()
{
    QString pwd = ui->lineEdit_password->text();

    switch(pwd.length()){
        case DEF_PASS_LENGTH_LEV1:
            curLevel = LEVEL_1;
            break;

        case DEF_PASS_LENGTH_LEV2:
            curLevel = LEVEL_2;
            break;

        case DEF_PASS_LENGTH_LEV3:
            curLevel = LEVEL_3;
            break;

        default:
            curLevel = DEVELOPER;
            break;
    }

    if(setup_device_client::getInstance()->ckPassword(curLevel, pwd))
    {
        ui->lcdNumber_lev->display((int)curLevel);

        emit levelChange(curLevel);

        ui->label_info->setText("Welcome!");
        ui->btn_login->setText("LOGOUT");
        ui->widget->show();
    }
    else{
        ui->label_info->setText("Incorrect Password!\nTry again!");
    }

    ui->lineEdit_password->clear();
}

LOGIN_LEVEL dlg_login::getCurLevel(){
    return curLevel;
}

