#include "mediator.h"
#include "setup_device_client.h"

#include <QApplication>
#include <QMessageBox>
#include <QDir>
#include <QTextCodec>
#include <unistd.h>
#include <QRegExp>
#include <QString>
#include <QCoreApplication>
#include <QProgressBar>

Mediator::Mediator(QObject *parent) : QObject(parent)
{

}

Mediator :: ~Mediator()
{


}

void Mediator::savePrograms(QString programName)
{
    int ret=0, value;
    QString strMsg;
    QMessageBox msg;
    QString strPath = QApplication::instance()->applicationDirPath() + "/programs/";
    Mediator obj;    
    QProgressBar *progressbar;

    if(setup_device_client::getInstance()->getCurLevel() != DEVELOPER)
    {
        msg.setText("No permission!!");
        msg.exec();
        return;
    }

    int curMode = SystemStatus::getInstance()->getMode();
    if(curMode != TEACH_MANUAL)
    {
        msg.setText("Switch to Manual mode");
        msg.exec();
        return;
    }

    int servoStatus = SystemStatus::getInstance()->isServo();
    if(servoStatus)
    {
        msg.setText("Turn Off Servo!!");
        msg.exec();
        return;
    }

    if(programName == "")
    {
        QDir prgDir(strPath);
        QStringList listPrgName = prgDir.entryList(QDir::Files, QDir::Name);
        progressbar = new QProgressBar();

        progressbar->setMaximum(listPrgName.size());

        nrobo->holdProgram(1);
        nrobo->holdProgram(0);

        nrobo->clearCurProgram(1);
        nrobo->clearCurProgram(0);
        for(int i = 0; i < listPrgName.size(); i++)
        {

            if(ckFileName(listPrgName[i]) < 0) continue;

            QString strFullPath = strPath + listPrgName[i];
            QFile file(strFullPath);
            if(!file.open(QFile::ReadOnly | QFile::Text))
            {
                progressbar->close();
                progressbar->deleteLater();
                return;
            }

            QTextCodec *codec = QTextCodec::codecForName("UTF-8");
            QString strContents = codec->toUnicode(file.readAll());
            QStringList listSteps = strContents.split("\n", QString::SkipEmptyParts);


            if(nrobo->setProgramSteps(listPrgName[i], listSteps) == 0)
            {
                nrobo->saveProgram(listPrgName[i]);
            }
            else
            {
                file.close();
                msg.setText("Save Failed");
                msg.exec();

                ret = obj.resetBackground();
                if(ret!=0) strMsg.sprintf("Execute fail Background[%d]",ret);
                msg.setText(strMsg);
                msg.exec();

                progressbar->close();
                progressbar->deleteLater();

                return;
            }
            file.close();

            progressbar->setValue( i+1 );
            progressbar->setGeometry(300, 200, 400, 50);
            progressbar->show();
            QCoreApplication :: processEvents();

        }

        progressbar->close();
        progressbar->deleteLater();

        ret = obj.resetBackground();
        if(ret==0) strMsg.sprintf("Save Complete");
        else
            strMsg.sprintf("Execute fail Background[%d]",ret);

        msg.setText(strMsg);
        msg.exec();
    }
    else
    {
        QString strFullPath = strPath + programName;
        QFile file(strFullPath);
        if(!file.open(QFile::ReadOnly | QFile::Text))
        {
            return;
        }

        QTextCodec *codec = QTextCodec::codecForName("UTF-8");
        QString strContents = codec->toUnicode(file.readAll());

        QStringList listSteps = strContents.split("\n", QString::SkipEmptyParts);

        nrobo->holdProgram(1);
        nrobo->holdProgram(0);

        nrobo->clearCurProgram(1);
        nrobo->clearCurProgram(0);

        if(nrobo->setProgramSteps(programName, listSteps) == 0)
        {
            nrobo->saveProgram(programName);
            file.close();

            ret = obj.resetBackground();
            if(ret==0) strMsg.sprintf("Save Complete[%d]",ret);
            else
                strMsg.sprintf("Execute fail Background[%d]",ret);

            msg.setText(strMsg);
            msg.exec();

        }
        else
        {
             file.close();
             msg.setText("Save Failed");
             msg.exec();

             ret = obj.resetBackground();
             if(ret!=0) strMsg.sprintf("Execute fail Background[%d]",ret);
             msg.setText(strMsg);
             msg.exec();
        }
    }

}

int Mediator :: ckFileName(const QString &file)
{
#if 0
    int length = file.length();
    int i=0;
    char c;

    qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>>> file name : " << file;

    for(i=0; i < length; i++)
    {
       c = file[i].toLatin1();
       if( c < 0x61 || c >0x7A) //a ~ z
       {
           if( c < 0x41 || c > 0x5A  ) //A ~ Z
           {
               if(c < 0x30 || c > 0x39) //0 ~ 9
               {
                   if(c != 0x5F)//under bar : _
                       return -1;
               }
           }
       }
    }
    return 0;
#else
    static const QRegExp regex("^[a-zA-Z0-9_]+$");// 정규 표현식: 허용된 문자(a~z, A~Z, 0~9, _)만 포함해야 함
    qDebug() << Q_FUNC_INFO << ">>>>>>>>>>>>>>>> file name : " << file;
    if(regex.exactMatch(file))
    {
        return 0;
    }
    return -1;

#endif
}

int Mediator :: resetBackground(void)
{
    int ret = 0, retry=0;

    cn_variant value;
    value.type = CNVAR_FLOAT;
    value.val.f32 = 1.0f;
    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, DEF_VAL_INITVALUE, value, false);

    for(retry=0; retry<3; retry++)
    {
        usleep(100*1000);//100ms
        CNR_TASK_STATUS eTaskStatus = nrobo->getTaskStatus(1);
        if(eTaskStatus != CNR_TASK_RUNNING)
        {
            ret = nrobo->loadCurProgram(1, DEF_MACRO_BACKGROUND, -1);
            qDebug("%s >>>>>>>>>>>> load ret %d", Q_FUNC_INFO, ret);
            usleep(1000);
            ret = nrobo->executeProgram(1, DEF_MACRO_BACKGROUND, -1);
            qDebug("%s >>>>>>>>>>>> execute ret %d", Q_FUNC_INFO, ret);
            if(ret==0)break;
        }
        else
            break;
    }

    if(ret!=0) return -1;
    else return 0;
}







