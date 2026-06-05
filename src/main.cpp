#ifdef DEF_TYPE_LIB
    #include <stdio.h>
#else
    #include <QApplication>
    #include <QFile>
#endif

#include "corerobotdefine.h"
#include "mainwindow.h"
#include "unistd.h"
#include "dlg_messagebox.h"

#ifndef DEF_TYPE_LIB
CNRobo* nrobo = CNRobo::getInstance();

int main(int argc, char *argv[]){

    qDebug(" >>>>>>>>>>>>>>>>>>>> int main(int argc, char *argv[])");
    QApplication a(argc, argv);
    QStringList argList = a.arguments();

    /* check server address */
    QString serverAddress = "127.0.0.1";
    bool isServerAddr = false;

    foreach(QString argument, argList){
        if(!isServerAddr){  /* check option command */
            if(argument.compare("-server", Qt::CaseInsensitive) == 0){
                isServerAddr = true;
            }
        }
        else{
            serverAddress = argument;

            break;
        }
    }

    //controller
    nrobo->setServerAddress(serverAddress);
    nrobo->setRtTaskFlag(false);
    nrobo->startService();

    /* set styles */
    QFile styleFile(":/style/styles/raon1.css");

    if(styleFile.open(QFile::ReadOnly)){
        a.setStyleSheet(styleFile.readAll());
    }
    styleFile.close();

    // ui load
    MainWindow* vtr = MainWindow::getInstance();
#ifdef DEV_DTP7
    vtr->showFullScreen();
    a.setOverrideCursor(Qt::BlankCursor);
#else
    vtr->show();
#endif
    return a.exec();
}
#else //#ifndef DEF_TYPE_LIB
CUIApp* nrobo = CUIApp::getInstance();

#if IS_CUIECAT
CUIEcat* crEcat = CUIEcat::getInstance();
#endif

#ifdef __cplusplus
extern "C"{
#endif

static void* s_widget_ptr = NULL;

void* createTestWidget(){
    return (void*)MainWindow::getInstance();
}

void* cui_get_widget(){

    sleep(10);

    QString strRobotName, strDefRobotModelName;
      nrobo->getRobotName(strRobotName);

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)
      strDefRobotModelName = ROBOT_NAME_WTR_SD_300_G;
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)
      strDefRobotModelName = ROBOT_NAME_WTR_SD_300_P;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
      strDefRobotModelName = ROBOT_NAME_VACTRA_SP_300;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
      strDefRobotModelName = ROBOT_NAME_VACTRC_Q;
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P)
      strDefRobotModelName = ROBOT_NAME_WTR_SD_300_G_3P;
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
      strDefRobotModelName = ROBOT_NAME_VACTRA_ORBIT;
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)
      strDefRobotModelName = ROBOT_NAME_ATRA_SV;
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)
      strDefRobotModelName = ROBOT_NAME_ATRA_SC;
#else
      strDefRobotModelName = "Robot Type None";
#endif

      if(strRobotName != strDefRobotModelName)
      {
          QString str = QString("Robot setting is incorrect!\nThe name of this robot is %1!!"
                                "\nThe name is incorrect, and it is scheduled to shut down!!").arg(strDefRobotModelName);
          dlg_messagebox msg;
          msg.msgInfo(MSG_FORBID, "ERROR", str);
          msg.exec();
      }

    if(s_widget_ptr == NULL)
        s_widget_ptr = (void*)createTestWidget();

    return s_widget_ptr;
}

long uFunc1(cui_variant*, int);

long cx_user_function(int index, cui_variant* vals, int nvals){
    long retVal = 0L;

    switch(index){
        case 1:
            retVal = uFunc1(vals, nvals);
            break;

        default :
            break;
    }

    return 0;
}

#ifdef __cplusplus
}
#endif

long uFunc1(cui_variant *, int){
    long retVal = 0;
    bool isWait = true;

    nrobo->setSoftLimitMonitorFlag(false);

    retVal = (long)nrobo->setHomeStart();

    if(retVal == 0){
        while(isWait){
            sleep(1);

            switch(nrobo->getHomeStatus()){
                case CNR_HOME_SERCHING :
                    break;

                case CNR_HOME_READY :
                    isWait = false;
                    break;

                case CNR_HOME_FOUNDED :
                    nrobo->setHomeStop();
                    break;

                default :
                    retVal = -1;
                    isWait = false;
                    break;
            }
        }
    }

    sleep(1);

    nrobo->setSoftLimitMonitorFlag(true);

    return retVal;
}
#endif//#ifndef DEF_TYPE_LIB
