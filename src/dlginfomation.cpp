#include <QDebug>
#include <QFile>
#include <QApplication>

#include "dlginfomation.h"
#include "ui_dlginfomation.h"
#include "corerobotdefine.h"
#include "define_default.h"
#include "setup_device_client.h"
#include "dtpkeyfunction.h"
#include "dtphkeyfunction.h"
#include "./Raon/Include/VersionHistory.h"

#include <QProcess>


DlgInfomation::DlgInfomation(QWidget *parent) : QDialog(parent),
        ui(new Ui::DlgInfomation),
        login(dlg_login::getInstance()),
        operation_time(setup_device_actualtime::getInstance())
{
    ui->setupUi(this);
    setWindowTitle("Infomation");

    QString version;
    QString robotName;
    QString robotVersion;


#ifndef DEF_TYPE_LIB
    unsigned int serverVer;

    nrobo->getServerVersion(&serverVer);
    ui->verServer->setText(QString::number(serverVer, 16));
    ui->verServer_3->setText(QString::number(nrobo->getVersion(), 16));
#else
    nrobo->getVersion(CUIApp::VT_KERNEL, version);
    if(version.size() > 33){
        version.insert(33, '\n');
    }
    ui->verServer->setText(version);
    nrobo->getVersion(CUIApp::VT_MASTER, version);
    ui->verServer_2->setText(version);
    nrobo->getVersion(CUIApp::VT_CORECON, version);
    ui->verServer_3->setText(version);    
#endif

    version = RAON_UI_VER;

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)
        robotName = ROBOT_NAME_WTR_SD_300_G;
        robotVersion = ROBOT_VER_WTR_SD_300_G;

#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)
        robotName = ROBOT_NAME_WTR_SD_300_P;
        robotVersion = ROBOT_VER_WTR_SD_300_P;

#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
        robotName = ROBOT_NAME_VACTRA_SP_300;
        robotVersion = ROBOT_VER_VACTRA_SP_300;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
        robotName = ROBOT_NAME_VACTRC_Q;
        robotVersion = ROBOT_VER_VACTRC_Q;
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P)
    robotName = ROBOT_NAME_WTR_SD_300_G_3P;
    robotVersion = ROBOT_VER_WTR_SD_300_G_3P;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    robotName = ROBOT_NAME_VACTRA_ORBIT;
    robotVersion = ROBOT_VER_VACTRA_ORBIT;
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)  //2024_06_07_shha
        robotName = ROBOT_NAME_ATRA_SV;//robotName = ROBOT_NAME_ATRA_SV;
        robotVersion = ROBOT_VER_ATRA_SV;//robotVersion = ROBOT_VER_ATRA_SV;
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)  //2024_06_07_shha
        robotName = ROBOT_NAME_ATRA_SC;//robotName = ROBOT_NAME_ATRA_SV;
        robotVersion = ROBOT_VER_ATRA_SC;//robotVersion = ROBOT_VER_ATRA_SV;
#endif

    //ui->version->setText(robotName + " " + robotVersion + "\n" + version);
    ui->version->setText(version);

    //2024_06_13_shha ATRA-SV
    cn_variant value;
    QString MacroVersion;
    if( nrobo->getVariableData(CNVAR_STRING, DEF_VAL_PROGRAMVER, &value) != 0 )
        ui->labl_MacroVersion->setText("-");
    else
        ui->labl_MacroVersion->setText(value.val.str);
    //end 2024_06_13_shha ATRA-SV

    updateLevel(setup_device_client::getInstance()->getCurLevel());

    connect(ui->pushButton, SIGNAL(clicked()), this, SLOT(close()));

    connect(ui->pbShutdown, SIGNAL(clicked()), this, SLOT(onToggle()));
    connect(ui->pbReboot, SIGNAL(clicked()), this, SLOT(onToggle()));

    //ui->pbReboot->setVisible(false);

    //not yet => 다인큐브 내부 워치독 때문에 몇 초후 시스템 재가동됨
    ui->pbShutdown->setVisible(false);


#ifdef DEF_TYPE_LIB
    connect(login, SIGNAL(levelChange(LOGIN_LEVEL)), this, SLOT(updateLevel(LOGIN_LEVEL)));
#endif
}

DlgInfomation::~DlgInfomation(){
    delete ui;
}

void DlgInfomation::on_pushButton_2_clicked(){
    hide();
#ifdef DEF_TYPE_LIB
    QApplication* a = (QApplication*)QApplication::instance();
    QFile styleFile(a->applicationDirPath() + "/styles/default.css");

    if(styleFile.open(QFile::ReadOnly)){
        a->setStyleSheet(styleFile.readAll());
    }
    styleFile.close();

    //DTPKeyFunction::getInstance()->stop();
    DTPHkeyFunction::getInstance()->stop();

    nrobo->setStandardMode(true);
#endif
    close();
}

void DlgInfomation::updateLevel(const LOGIN_LEVEL &level)
{
    switch(level){
        case DEVELOPER:
            ui->pushButton_2->setVisible(true);
            break;

        default:
            ui->pushButton_2->setVisible(false);
            break;
    }
}

void DlgInfomation :: onToggle()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->pbShutdown)       shutdown();
    else if(btn == ui->pbReboot)    reboot();
}

void DlgInfomation :: reboot()
{
    int mode, servoOn, ret;
    QProcess process;
    QMessageBox msg;

    qDebug() << Q_FUNC_INFO;

    mode = nrobo->getTeachMode();
    servoOn = nrobo->getServoOn();

    if(mode && !servoOn)    //Manual, ServoOff
    {
        //
        //msg.setGeometry(300, 300, 400, 300);
        msg.setGeometry(width() / 2.0, height() / 2.0, msg.width(), msg.height());
        msg.setWindowTitle("System Reboot");
        msg.setText("     Select YES or NO     ");
        msg.addButton(QMessageBox::Yes);
        msg.button(QMessageBox::Yes)->setText("YES");
        //
        msg.addButton(QMessageBox::No);
        msg.button(QMessageBox::No)->setText("NO");
        ret = msg.exec();

        if(ret == QMessageBox::No) return;
        //
        operation_time->timerStop();
        nrobo->saveVariable();
        system("sync");
        process.waitForFinished();
        process.startDetached("reboot");
        QCoreApplication :: quit();
    }
    else
    {
        msg.setText("Change mode to manual\nTurn off servo");
        msg.exec();
    }

}

void DlgInfomation :: shutdown()
{
    int mode, servoOn, ret;
    QProcess process;
    QMessageBox msg;

    qDebug() << Q_FUNC_INFO;

    mode = nrobo->getTeachMode();
    servoOn = nrobo->getServoOn();

    if(mode && !servoOn)    //Manual, ServoOff
    {
        //
        msg.setGeometry(width() / 2.0, height() / 2.0, msg.width(), msg.height());
        msg.setWindowTitle("System Shutdown");
        msg.setText("     Select YES or NO     ");
        msg.addButton(QMessageBox::Yes);
        msg.button(QMessageBox::Yes)->setText("YES");
        //
        msg.addButton(QMessageBox::No);
        msg.button(QMessageBox::No)->setText("NO");
        ret = msg.exec();

        if(ret == QMessageBox::No) return;

        //
        operation_time->timerStop();
        nrobo->saveVariable();
        process.start("sync");
        process.waitForFinished();
        process.startDetached("shutdown -h now");
        QCoreApplication :: quit();//다인큐브 내부 워치독 때문에 몇 초후 시스템 재가동됨
    }
    else
    {
        msg.setText("Change mode to manual\nTurn off servo");
        msg.exec();
    }




}
