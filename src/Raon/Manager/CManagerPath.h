#ifndef CMANAGERPATH_H
#define CMANAGERPATH_H

#include <QWidget>
#include "define_default.h" //2024_02_14_shha PROTECT_SINGULAR
class CManagerPath
{
public:
    CManagerPath();
    ~CManagerPath();

public: //VARIABLE
    QString AppPath;

public: //FUNCTION
    void Init();
    QString ExtractFilePath(QString strFilePath);
    QString ExtractFileName(QString strFileName);
    QString ExtractFileBaseName(QString strFileName);
    QString ExtractFileCompleteSuffix(QString strFileName);

    //MAX RPM
    QString GetIniMaxRpmFilePath()                  {return AppPath + "/RaonTec/Config";}
    QString GetIniMaxRpmBackupFilePath()            {return AppPath + "/RaonTec/Config/Backup/MaxRpm";}
    QString GetIniMaxRpmFileName()                  {return "/MaxRpm.ini";}

    //DEVICE TOTAL OPERATION TIME
    QString GetIniDevTotalOpTimeFilePath()          {return AppPath + "/RaonTec/Config";}
    QString GetIniDevTotalOpTimeBackupFilePath()    {return AppPath + "/RaonTec/Config/Backup/DevTotalOpTime";  }
    QString GetIniDevTotalOpTimeFileName()          {return "/DevTotalOpTime.ini";}

#ifdef PROTECT_SINGULAR            //2024_02_14_shha PROTECT_SINGULAR
    //PROTECT_SINGULAR
    QString GetIniProtectSingularFilePath()                  {return AppPath + "/RaonTec/Config";}
    QString GetIniProtectSingularBackupFilePath()            {return AppPath + "/RaonTec/Config/Backup/ProtectSingular";          }
    QString GetIniProtectSingularFileName()                  {return "/ProtectSingular.ini";                                      }
#endif
    //2025_01_23_shha SpeedTable
    QString GetIniMainSpeedTableFilePath()                  {return AppPath + "/RaonTec/Config";}
    QString GetIniMainSpeedTableBackupFilePath()            {return AppPath + "/RaonTec/Config/Backup/MainSpeedTable";          }
    QString GetIniMainSpeedTableFileName()                  {return "/MainSpeedTable.ini";                                      }
//end 2025_01_23_shha SpeedTable

    //=============================
    //Torque Limit Table
    //=============================

    QString GetIniTorqueLimitFilePath()                  {return AppPath + "/RaonTec/Config";}
    QString GetIniTorqueLimitBackupFilePath()            {return AppPath + "/RaonTec/Config/Backup/TorqueLimit";}
    QString GetIniTorqueLimitFileName()                  {return "/TorqueLimit.ini";}


};

extern CManagerPath gPath;

#endif // CMANAGERPATH_H
