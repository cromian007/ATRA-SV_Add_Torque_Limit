#ifndef CMANAGERINI_H
#define CMANAGERINI_H

#include <QWidget>

#include "define_default.h"

#define INT_MAX_COUNT 50

typedef struct ST_FILE_INFO
{
    QString strPath;
    int nLastModfiyDay;
    ST_FILE_INFO(QString strText = "", int nValue = 0)
    {
        strPath = strText;
        nLastModfiyDay = nValue;
    }

}st_File_Info;

class CManagerINI
{
public:
    CManagerINI();    
    void Init();

    bool FileCopy(QString strPath, QString strBackupPath, QString strName);
    bool AutoDelete(QString strBackupPath);
};


//=========================================================================
//  CINI_MaxRPM
//=========================================================================

#define DEF_INI_SECTION_TITLE_MAX_RPM "MAX_RPM"
class CINI_MaxRPM
{
public:
    CINI_MaxRPM();
    ~CINI_MaxRPM();

public:
    int nMaxRpm[DEF_MAX_NUM_AXIS];

public:
    bool LoadIniFile(QString strPath, QString strName);
    bool SaveIniFile(QString strPath, QString strName, bool bMakeBackup = false);

};


//=========================================================================
//  CINI_DevActTime
//=========================================================================

#define DEF_INI_SECTION_TITLE_DEV_TOTAL_OP_TIME "DEVICE_TOTAL_OPERATION_TIME"
typedef struct ST_DEV_TOTAL_OP_TIME
{
    int nMinute;
    int nHour;
    int nDay;

    ST_DEV_TOTAL_OP_TIME()
    {
        nMinute = 0;
        nHour = 0;
        nDay = 0;
    }

}st_Dev_Total_Op_Time;

class CINI_DevTotalOpTime
{
public:
    CINI_DevTotalOpTime();
    ~CINI_DevTotalOpTime();

public:
    st_Dev_Total_Op_Time stDevTotalOpTime;

public:
    bool LoadIniFile(QString strPath, QString strName);
    bool SaveIniFile(QString strPath, QString strName, bool bMakeBackup = false);

};

#ifdef PROTECT_SINGULAR//2024_02_14_shha PROTECT_SINGULAR
//=========================================================================
//  CINI_ProtectSingular
//=========================================================================

#define DEF_INI_SECTION_TITLE_PROTECT_SINGULAR "PROTECT_SINGULAR"
class CINI_PROTECT_SINGULAR
{
public:
    CINI_PROTECT_SINGULAR();
    ~CINI_PROTECT_SINGULAR();

public:
    //float RLimit[2];
    //float TLimit[2];

public:
    bool LoadIniFile(QString strPath, QString strName);
    bool SaveIniFile(QString strPath, QString strName, bool bMakeBackup = false);

};
extern CINI_PROTECT_SINGULAR gINIProtectSingular;
#endif

//2025_01_23_shha SpeedTable
//=========================================================================
//  CINI_Speed Mapping
//=========================================================================

#define DEF_INI_SECTION_TITLE_MAIN_SPEED_TABLE "MAIN_SPEED_TABLE"
class CINI_MAIN_SPEED_TABLE
{
public:
    CINI_MAIN_SPEED_TABLE();
    ~CINI_MAIN_SPEED_TABLE();

public:


public:
    bool LoadIniFile(QString strPath, QString strName);
    bool SaveIniFile(QString strPath, QString strName, bool bMakeBackup = false);

};
extern CINI_MAIN_SPEED_TABLE gINIMainSpeedTable;
//end 2025_01_23_shha SpeedTable

//=================================
//Torque Limit
//=================================
#define DEF_INI_SECTION_TITLE_TORQUE_MINUS_LIMIT_ "LIMIT_NEG"
#define DEF_INI_SECTION_TITLE_TORQUE_PLUS_LIMIT_ "LIMIT_POS"
#define DEF_INI_SECTION_TITLE_TORQUE_LIMIT_ "TORQUE_LIMIT"
class CINI_TORQUE_LIMIT
{
public:
    CINI_TORQUE_LIMIT();
    ~CINI_TORQUE_LIMIT();

public:
    int m_nAxisCount;
    TorqueLimit m_TorqueLimit[DEF_MAX_NUM_AXIS];

public:
    int SetNumOfAxis(int axisCount=5);
    bool LoadIniFile(QString strPath, QString strName);
    bool SaveIniFile(QString strPath, QString strName, bool bMakeBackup = false);

};
extern CINI_TORQUE_LIMIT gINITorqueLimit;
//

extern CManagerINI          gManagerINI;
extern CINI_MaxRPM          gINIMaxRpm;
extern CINI_DevTotalOpTime  gINIDevActTime;

#endif // CMANAGERINI_H


