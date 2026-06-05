#include "CManagerINI.h"

#include <QSettings>
#include <QDebug>
#include <QDir>
#include <QMetaObject>
#include <QTime>
#include <QFile>
#include <QDirIterator>
#include <QDateTime>
#include <QCoreApplication>

#include "CManagerPath.h"
#include "../Include/CTackTimeClock.h"

#ifdef PROTECT_SINGULAR //2024_02_14_shha PROTECT_SINGULAR
#include "CManagerRobot.h"
CINI_PROTECT_SINGULAR gINIProtectSingular;
#endif

CINI_MAIN_SPEED_TABLE gINIMainSpeedTable;  //2025_01_23_shha SpeedTable


CManagerINI         gManagerINI;
CINI_MaxRPM         gINIMaxRpm;
CINI_DevTotalOpTime gINIDevActTime;

CINI_TORQUE_LIMIT gINITorqueLimit;

CManagerINI::CManagerINI()
{
    qDebug()<<Q_FUNC_INFO<<"Open";
}
void CManagerINI::Init(void)
{
    //gINIMaxRpm.LoadIniFile(gPath.GetIniMaxRpmFilePath(),gPath.GetIniMaxRpmFileName());
    gINIDevActTime.LoadIniFile(gPath.GetIniDevTotalOpTimeFilePath(),gPath.GetIniDevTotalOpTimeFileName());

#ifdef PROTECT_SINGULAR //2024_02_14_shha PROTECT_SINGULAR
    gINIProtectSingular.LoadIniFile(gPath.GetIniProtectSingularFilePath(),gPath.GetIniProtectSingularFileName());
#endif

    //2025_01_23_shha SpeedTable
    gINIMainSpeedTable.LoadIniFile(gPath.GetIniMainSpeedTableFilePath(),gPath.GetIniMainSpeedTableFileName());

    qDebug()<<Q_FUNC_INFO<<"Init End";
}

bool CManagerINI::FileCopy(QString strPath, QString strName, QString strBackupPath)
{
    try
    {
        QDateTime qDateTime = QDateTime::currentDateTime();
        QString strFilePath = strPath + strName;
        QString strTime = qDateTime.toString("[yyMMdd_hhmmss_zzz]");
        QString strFileBaseName = gPath.ExtractFileBaseName(strName);
        QString strExtension = gPath.ExtractFileCompleteSuffix(strName);
        QString strBackupFilePath = strBackupPath + "/" + strFileBaseName + strTime + "." + strExtension;

        qDebug()<<Q_FUNC_INFO << strFilePath;
        qDebug()<<Q_FUNC_INFO << strBackupFilePath;

        QDir qDir(strBackupPath);

        if (!qDir.exists())
        {
            if(!qDir.mkpath("."))
            {
                qDebug()<<Q_FUNC_INFO<<"BackupFolder Create Fail"<<strBackupPath;
            }
            else
            {
                qDebug()<<Q_FUNC_INFO<<"BackupFolder Create Ok"<<strBackupPath;
            }
        }

        if(!QFile::copy(strFilePath,strBackupFilePath))
        {
             qDebug()<<Q_FUNC_INFO<<"File Copy Error";
             return false;
        }

        qDebug()<<Q_FUNC_INFO<<"Auto Delete Start";
        if(!AutoDelete(strBackupPath))
        {
            qDebug()<<Q_FUNC_INFO<<"Auto Delete Error";
            return false;
        }


    }
    catch(...)
    {
        qDebug()<<Q_FUNC_INFO<<"Exception Error";
        return false;
    }

    return true;
}

bool CompCondition(const st_File_Info &stData1, const st_File_Info &stData2)
{
    return stData1.nLastModfiyDay > stData2.nLastModfiyDay;
}

bool CManagerINI::AutoDelete(QString strBackupPath)
{

    qDebug()<<Q_FUNC_INFO<<"AutoDelete File Path" << strBackupPath;
    try
    {
        int nCount = 0;
        QDirIterator qFileList(strBackupPath,QDir::Files);
        QList<st_File_Info> qListFileInfo;

        while(qFileList.hasNext())
        {
            QString strFilePath = qFileList.next();
            QDateTime qDateLastModfiyTime = qFileList.fileInfo().lastModified();
            QDateTime qDateCurentTime = QDateTime::currentDateTime();
            int nValue;

            nValue = abs(qDateLastModfiyTime.daysTo(qDateCurentTime));
            //qDebug() << nCount << "DataFilePath : " << strFilePath << qDateLastModfiyTime.toString() << nValue;

            st_File_Info stFileInfo(strFilePath,nValue);
            qListFileInfo.append(stFileInfo);

            nCount++;
        }

        int nFileCnt = qListFileInfo.count();

        std::sort(qListFileInfo.begin(),qListFileInfo.end(),CompCondition);

        int nDelCnt = nFileCnt - INT_MAX_COUNT;
        if(nDelCnt<0) nDelCnt = 0;

        QString qStrPath;
        int nDays;

        for(int i=0 ; i<nDelCnt ; i++)
        {
            qStrPath = qListFileInfo[i].strPath;
            nDays = qListFileInfo[i].nLastModfiyDay;

            QFile qFile(qStrPath);

            if(!qFile.remove())
            {
                qDebug()<<Q_FUNC_INFO<<qStrPath;
                qDebug()<<"Error Removing Fail : "<<qFile.errorString();
                return false;
            }
            else
            {
                qDebug()<<"File Removed Successfully"<<qStrPath;
            }
        }
    }
    catch(...)
    {

    }

    return true;
}


//=========================================================================
//  CINI_MaxRPM
//=========================================================================
CINI_MaxRPM::CINI_MaxRPM()
{
    qDebug()<<Q_FUNC_INFO<<"Open";
}

CINI_MaxRPM::~CINI_MaxRPM()
{
    qDebug()<<Q_FUNC_INFO<<"Close";
}

bool CINI_MaxRPM::LoadIniFile(QString strPath, QString strName)
{
    try
    {
        QSettings *iniFile;

        QString strFullPath = strPath + strName;
        qDebug()<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDebug()<<Q_FUNC_INFO<<"INI FILE OPEN ERROR!";
            return false;
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_MAX_RPM);

        QString strText;
        for(int i=0 ; i<DEF_MAX_NUM_AXIS ; i++)
        {

            strText.sprintf("Axis_%d",i);
            nMaxRpm[i] = iniFile->value(strText).toInt();

            qDebug()<<strText<<nMaxRpm[i];
        }
    }
    catch (...)
    {
        qDebug()<<Q_FUNC_INFO<<"Exception Error";
        return false;
    }

    return true;
}




bool CINI_MaxRPM::SaveIniFile(QString strPath, QString strName, bool bMakeBackup)
{
    CTackTimeClock clkClock;

    clkClock.StartClock();

    try
    {
        QSettings   *iniFile;
        QString     strText;

        QString strFullPath = strPath + strName;
        qDebug()<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDir.mkpath(".");
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_MAX_RPM);

        for(int i=0 ; i<DEF_MAX_NUM_AXIS ; i++)
        {

            strText.sprintf("Axis_%d",i);
            iniFile->setValue(strText,nMaxRpm[i]);
            qDebug()<<"MaxRpmAxis_"<<i<<nMaxRpm[i];
        }

        if(bMakeBackup)
        {
            gManagerINI.FileCopy(strPath, strName, gPath.GetIniMaxRpmBackupFilePath());
        }

    }
    catch (...)
    {
        qDebug()<<"Exception Error"<<Q_FUNC_INFO;
        return false;
    }

    //qDebug()<<Q_FUNC_INFO<<"ProcessTime" << clkClock.GetCurrentTack()<<"msec";
    return true;
}


//=========================================================================
//  CINI_DevTotalOpTime
//=========================================================================
CINI_DevTotalOpTime::CINI_DevTotalOpTime()
{
    qDebug()<<Q_FUNC_INFO<<"Open";
}

CINI_DevTotalOpTime::~CINI_DevTotalOpTime()
{
    qDebug()<<Q_FUNC_INFO<<"Close";
}

bool CINI_DevTotalOpTime::LoadIniFile(QString strPath, QString strName)
{
    try
    {
        QSettings *iniFile;

        QString strFullPath = strPath + strName;
        qDebug()<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDebug()<<Q_FUNC_INFO<<"INI FILE OPEN ERROR!!";
            return false;
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_DEV_TOTAL_OP_TIME);

        stDevTotalOpTime.nMinute    = iniFile->value("TOTAL_MINUTE").toInt();
        stDevTotalOpTime.nHour      = iniFile->value("TOTAL_HOUR").toInt();
        stDevTotalOpTime.nDay       = iniFile->value("TOTAL_DAY").toInt();

        qDebug()<<Q_FUNC_INFO<<"TOTAL_OPERATION TIME "<<"DAY : "<<stDevTotalOpTime.nDay<<"HOUR : "<<stDevTotalOpTime.nHour<<"MINUTE : "<<stDevTotalOpTime.nMinute;

    }
    catch (...)
    {
        qDebug()<<Q_FUNC_INFO<<"Exception Error";
        return false;
    }

    return true;
}

bool CINI_DevTotalOpTime::SaveIniFile(QString strPath, QString strName, bool bMakeBackup)
{
    CTackTimeClock clkClock;

    clkClock.StartClock();

    try
    {
        QSettings   *iniFile;
        QString strFullPath = strPath + strName;
        qDebug()<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDir.mkpath(".");
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_DEV_TOTAL_OP_TIME);

        iniFile->setValue("TOTAL_MINUTE",   stDevTotalOpTime.nMinute);
        iniFile->setValue("TOTAL_HOUR",     stDevTotalOpTime.nHour);
        iniFile->setValue("TOTAL_DAY",      stDevTotalOpTime.nDay);

        qDebug()<<Q_FUNC_INFO<<"TOTAL_OPERATION TIME "<<"DAY : "<<stDevTotalOpTime.nDay<<"HOUR : "<<stDevTotalOpTime.nHour<<"MINUTE : "<<stDevTotalOpTime.nMinute;

        if(bMakeBackup)
        {
            gManagerINI.FileCopy(strPath, strName, gPath.GetIniDevTotalOpTimeBackupFilePath());
        }

    }
    catch (...)
    {
        qDebug()<<"Exception Error"<<Q_FUNC_INFO;
        return false;
    }

    //qDebug()<<Q_FUNC_INFO<<"ProcessTime" << clkClock.GetCurrentTack()<<"msec";

    return true;
}
//////////////////////////////////////////////
#ifdef PROTECT_SINGULAR //2024_02_14_shha PROTECT_SINGULAR
//=========================================================================
//  CINI_PROTECT_SINGULAR
//=========================================================================
CINI_PROTECT_SINGULAR::CINI_PROTECT_SINGULAR()
{
    qDebug()<<Q_FUNC_INFO<<"Open";
}

CINI_PROTECT_SINGULAR::~CINI_PROTECT_SINGULAR()
{
    qDebug()<<Q_FUNC_INFO<<"Close";
}

bool CINI_PROTECT_SINGULAR::LoadIniFile(QString strPath, QString strName)
{
    try
    {
        QSettings *iniFile;

        QString strFullPath = strPath + strName;
        qDebug()<<">>>>>>>>>>>>>>"<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDebug()<<Q_FUNC_INFO<<"INI FILE OPEN ERROR!!!";
            //robot_info.bProtectRLimitEnable = iniFile->value("RLimit_Enable").toBool();
            //robot_info.RLimit[0] = 30;
            //robot_info.RLimit[1] = 770;

            //robot_info.bProtectTLimitEnable = iniFile->value("TLimit_Enable").toBool();
            //robot_info.TLimit[0] = 30;
            //robot_info.TLimit[1] = 150;

            //SaveIniFile(gPath.GetIniProtectSingularFilePath(), gPath.GetIniProtectSingularFileName(), true);
            return false;
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_PROTECT_SINGULAR);

        robot_info.bProtectRLimitEnable = iniFile->value("RLimit_Enable").toBool();
        robot_info.RLimit[0] = iniFile->value("RLimit_min").toFloat();
        robot_info.RLimit[1] = iniFile->value("RLimit_Max").toFloat();

        robot_info.bProtectTLimitEnable = iniFile->value("TLimit_Enable").toBool();
        robot_info.TLimit[0] = iniFile->value("TLimit_min").toFloat();
        robot_info.TLimit[1] = iniFile->value("TLimit_Max").toFloat();

        qDebug(">>>>>>>>>>>> singular %d, %f, %f, %d, %f, %f", robot_info.bProtectRLimitEnable, robot_info.RLimit[0], robot_info.RLimit[1],
                robot_info.bProtectTLimitEnable, robot_info.TLimit[0], robot_info.TLimit[1]);

    }
    catch (...)
    {
        qDebug()<<Q_FUNC_INFO<<"Exception Error";
        return false;
    }

    return true;
}


bool CINI_PROTECT_SINGULAR::SaveIniFile(QString strPath, QString strName, bool bMakeBackup)
{
    CTackTimeClock clkClock;

    clkClock.StartClock();

    try
    {
        QSettings   *iniFile;
        QString     strText;

        QString strFullPath = strPath + strName;
        qDebug()<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDir.mkpath(".");
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_PROTECT_SINGULAR);

        strText.sprintf("RLimit_Enable");
        iniFile->setValue(strText, robot_info.bProtectRLimitEnable);

        strText.sprintf("RLimit_min");
        iniFile->setValue(strText, (double)robot_info.RLimit[0]);
        qDebug()<<"RLimit_min"<<(double)robot_info.RLimit[0];

        strText.sprintf("RLimit_Max");
        iniFile->setValue(strText, (double)robot_info.RLimit[1]);
        qDebug()<<"RLimit_Max"<<(double)robot_info.RLimit[1];
        ////////////////////////////////////////////////////////////

        strText.sprintf("TLimit_min");
        iniFile->setValue(strText, (double)robot_info.TLimit[0]);
        qDebug()<<"TLimit_min"<<(double)robot_info.RLimit[0];

        strText.sprintf("TLimit_Max");
        iniFile->setValue(strText, (double)robot_info.TLimit[1]);
        qDebug()<<"TLimit_Max"<<(double)robot_info.RLimit[1];

        strText.sprintf("TLimit_Enable");
        iniFile->setValue(strText, robot_info.bProtectTLimitEnable);

        if(bMakeBackup)
        {
            gManagerINI.FileCopy(strPath, strName, gPath.GetIniProtectSingularBackupFilePath());
        }

    }
    catch (...)
    {
        qDebug()<<"Exception Error"<<Q_FUNC_INFO;
        return false;
    }

    //qDebug()<<Q_FUNC_INFO<<"ProcessTime" << clkClock.GetCurrentTack()<<"msec";
    return true;
}
#endif

//2025_01_23_shha SpeedTable
//=========================================================================
//  CINI_SPEED_MAP
//=========================================================================
CINI_MAIN_SPEED_TABLE::CINI_MAIN_SPEED_TABLE()
{
    qDebug()<<Q_FUNC_INFO<<"Open";
}

CINI_MAIN_SPEED_TABLE::~CINI_MAIN_SPEED_TABLE()
{
    qDebug()<<Q_FUNC_INFO<<"Close";
}

bool CINI_MAIN_SPEED_TABLE::LoadIniFile(QString strPath, QString strName)
{
    try
    {
        QSettings *iniFile;
        QString strFullPath = strPath + strName;

        qDebug()<< Q_FUNC_INFO << ">>>>>>>>>>>>>> : "<< strFullPath;

        QDir qDir(strPath);
        if (!qDir.exists())
        {
            qDebug()<<Q_FUNC_INFO<<"Directory OPEN ERROR!!!";
            robot_info.MainSpeedTable[LOW_SPEED] = 10;
            robot_info.MainSpeedTable[MID_SPEED] = 50;
            robot_info.MainSpeedTable[HIGH_SPEED] = 100;
            return false;
        }

        QFile file;
        file.setFileName(strFullPath);
        if(!file.exists())
        {
            qDebug()<<Q_FUNC_INFO<<"File not exist!!!";
            robot_info.MainSpeedTable[LOW_SPEED] = 10;
            robot_info.MainSpeedTable[MID_SPEED] = 50;
            robot_info.MainSpeedTable[HIGH_SPEED] = 100;
            return false;
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_MAIN_SPEED_TABLE);

        robot_info.MainSpeedTable[LOW_SPEED] = (int)iniFile->value("LOW_SPEED").toFloat();
        robot_info.MainSpeedTable[MID_SPEED] = (int)iniFile->value("MID_SPEED").toFloat();
        robot_info.MainSpeedTable[HIGH_SPEED] = (int)iniFile->value("HIGH_SPEED").toFloat();

        //qDebug(">>>>>>>>>>>> MainSpeed Low %f, Mid %f, High %f", iniFile->value("LOW_SPEED").toFloat(), iniFile->value("MID_SPEED").toFloat(), iniFile->value("HIGH_SPEED").toFloat());
        qDebug(">>>>>>>>>>>> MainSpeed Low %d, Mid %d, High %d", robot_info.MainSpeedTable.value(LOW_SPEED), robot_info.MainSpeedTable.value(MID_SPEED), robot_info.MainSpeedTable.value(HIGH_SPEED));

    }
    catch (...)
    {
        qDebug()<<Q_FUNC_INFO<<"Exception Error";
        return false;
    }

    return true;
}


bool CINI_MAIN_SPEED_TABLE::SaveIniFile(QString strPath, QString strName, bool bMakeBackup)
{
    CTackTimeClock clkClock;

    clkClock.StartClock();

    try
    {
        QSettings   *iniFile;
        QString     strText;

        QString strFullPath = strPath + strName;
        qDebug()<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDir.mkpath(".");
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_MAIN_SPEED_TABLE);

        strText.sprintf("LOW_SPEED");
        iniFile->setValue(strText, robot_info.MainSpeedTable.value(LOW_SPEED));

        strText.sprintf("MID_SPEED");
        iniFile->setValue(strText, robot_info.MainSpeedTable.value(MID_SPEED));

        strText.sprintf("HIGH_SPEED");
        iniFile->setValue(strText, robot_info.MainSpeedTable.value(HIGH_SPEED));

        if(bMakeBackup)
        {
            gManagerINI.FileCopy(strPath, strName, gPath.GetIniMainSpeedTableBackupFilePath());
        }

    }
    catch (...)
    {
        qDebug()<<"Exception Error"<<Q_FUNC_INFO;
        return false;
    }

    //qDebug()<<Q_FUNC_INFO<<"ProcessTime" << clkClock.GetCurrentTack()<<"msec";
    return true;
}
//end 2025_01_23_shha SpeedTable

//===============================================
//Torque Limit
//===============================================
CINI_TORQUE_LIMIT :: CINI_TORQUE_LIMIT()
{
    qDebug()<<Q_FUNC_INFO<<"Open";



}
CINI_TORQUE_LIMIT :: ~CINI_TORQUE_LIMIT()
{
    qDebug()<<Q_FUNC_INFO<<"Close";
}

int CINI_TORQUE_LIMIT :: SetNumOfAxis(int axisCount)
{
    if(axisCount < 1)
    {
        return -1;
    }

    m_nAxisCount = axisCount;
}

bool CINI_TORQUE_LIMIT :: LoadIniFile(QString strPath, QString strName)
{
    bool ret=false;
    CTackTimeClock clkClock;
    clkClock.StartClock();




    clkClock.EndClock();
}

bool CINI_TORQUE_LIMIT :: SaveIniFile(QString strPath, QString strName, bool bMakeBackup)
{
    bool ret=false;
    CTackTimeClock clkClock;
    clkClock.StartClock();


    try
    {
        QSettings   *iniFile;
        QString     strText;
        QString     strValue;

        QString strFullPath = strPath + strName;
        qDebug()<<Q_FUNC_INFO<<strFullPath;

        QDir qDir(strPath);

        if (!qDir.exists())
        {
            qDir.mkpath(".");
        }

        iniFile = new QSettings(strFullPath, QSettings::IniFormat);
        iniFile->beginGroup(DEF_INI_SECTION_TITLE_TORQUE_MINUS_LIMIT_);

        for(int i=0; i<m_nAxisCount; i++)
        {
            for(int j=0; j < 10; j++)
            {
                if(j < 8)
                {
                    strValue.append(QString("%1,").arg(m_TorqueLimit));
                }
                else
                {
                    strValue.append(QString("%1").arg());
                }

            }
        }


        strText.sprintf("LOW_SPEED");
        iniFile->setValue(strText, robot_info.MainSpeedTable.value(LOW_SPEED));

        strText.sprintf("MID_SPEED");
        iniFile->setValue(strText, robot_info.MainSpeedTable.value(MID_SPEED));

        strText.sprintf("HIGH_SPEED");
        iniFile->setValue(strText, robot_info.MainSpeedTable.value(HIGH_SPEED));

        if(bMakeBackup)
        {
            gManagerINI.FileCopy(strPath, strName, gPath.GetIniMainSpeedTableBackupFilePath());
        }

    }
    catch (...)
    {
        qDebug()<<"Exception Error"<<Q_FUNC_INFO;
        return false;
    }

    clkClock.EndClock();

    //qDebug()<<Q_FUNC_INFO<<"ProcessTime" << clkClock.GetCurrentTack()<<"msec";
    return true;


}
