#include "mainwindow.h"
#include <QApplication>
#include <QFile>

#include "cnrobo.h"

#include <QDebug>

#define ARG_SERVER_ADDRESS  1

void loadStyle()
{
    QApplication* pApp  = (QApplication*)QApplication::instance();

    QString dirApp = pApp->applicationDirPath();

#ifdef OS_IS_ANDROID
    QFile file(":/style/styles/androidstyle.css");
#else
    //QFile file(":/style/styles/defstyle.css");
    QFile file(dirApp.append("/defstyle.css"));
#endif

    if(file.open(QFile::ReadOnly))
    {
        QString str = file.readAll();
        file.close();
        pApp->setStyleSheet(str);
    }

}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QStringList argList = a.arguments();

    /* arg data */
    QString serverAddress = "127.0.0.1";

    for(int i = 0; i < argList.size(); i++)
    {
        if(argList.size() < 3)
            break;

        QString str = argList[i];
        QString addr = argList[i+1];

        if(str.compare("-server", Qt::CaseInsensitive) == 0)
        {
            serverAddress = addr;
            break;
        }
    }

    /* controller */
    CNRobo* pCon = CNRobo::getInstance();

    pCon->setRtTaskFlag(false);
    pCon->setCommandCycleTime(20);
    pCon->setServerAddress(serverAddress);
    pCon->startService();

    /* set styles */
    loadStyle();

    /* ui load */
    MainWindow w;
    w.show();

    return a.exec();
}
