#ifndef CMANAGERINIWIDGET_H
#define CMANAGERINIWIDGET_H

#include <QWidget>
#include "CManagerRobot.h"
#include "CManagerINI.h"
#include "CManagerPath.h"
#include <QVariant>

#include <QDebug>
#include <QString>

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>
#include "../../define_default.h"
#include "../../define_robotconfig.h"
#include "../../dlg_number.h"

enum VAL_TYPE
{
    INVALID = 0,
    BOOL,       //1
    CHAR,       //2
    UCHAR,      //3 unsigned char
    INT,        //4
    UINT,       //5 unsigned int
    LONGLONG,   //6
    ULONGLONG,  //7 unsigned long
    FLOAT,      //8
    DOUBLE,     //9
    STRING      //10
};

namespace Ui {
class CManagerINIWidget;
}

/****************************************************
 *CManagerINIWidget
 ****************************************************/
#define TAB_COUNT 1
class CManagerINIWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CManagerINIWidget(QWidget *parent = 0);
    ~CManagerINIWidget();

    int CurTab;

private:
    Ui::CManagerINIWidget *ui;
    void InitMenu();
    void InitTable();
    void InitData(int index=0);
    void InitConnect();
    QMessageBox SaveCheck, SaveComplete;


    //tab 0
    void MakeSingularTable();
    void InitSingularTable();
    bool saveSingular();
    void EditSingular();

    //tab 1
   //2025_01_23_shha SpeedTable
    void MakeMainSpeedTable();
    void InitMainSpeedTable();
    bool saveMainSpeedTable();
    void EditMainSpeedTable();
    //end 2025_01_23_shha SpeedTable

    void EditIni();
    void SaveIni();

private slots:
    void onHandleButtons();
    void slDisplayTitle(int index=0);

};

/****************************************************
 *CTABManager
 ****************************************************/
class CTABManager
{

};




/****************************************************
 *Struct TABLE_SINGULAR
 ****************************************************/
#define SINGULAR_TABLE_CNT  6
#define MIDDLE_CATEGORY_CNT 1
typedef struct TABLE_SINGULAR
{
    int para_cnt = SINGULAR_TABLE_CNT;

    //ini file name
    QString MainCategory = "ProtectSingular.ini";

    //ini title
    QString MidCategory[MIDDLE_CATEGORY_CNT] = { "PROTECT_SINGULAR" } ;

    //ini para name
    QString SubCategory[SINGULAR_TABLE_CNT] =
                                                {
                                                    "RLimit_Enable",
                                                    "RLimit_min",
                                                    "RLimit_Max",
                                                    "TLimit_Enable",
                                                    "TLimit_min",
                                                    "TLimit_Max"
                                                };

    //ini para val type
    VAL_TYPE ValType[SINGULAR_TABLE_CNT] = {BOOL, FLOAT, FLOAT, BOOL, FLOAT, FLOAT};//

    bool SameFlag[SINGULAR_TABLE_CNT] = {true, };

    //ini para value
    QString Cur_para_val[SINGULAR_TABLE_CNT];
    QString Old_para_val[SINGULAR_TABLE_CNT];

    QString Remarks[SINGULAR_TABLE_CNT];
} ;
////2025_01_23_shha SpeedTable
/****************************************************
 *Struct TABLE_MainSpeedLevel
 ****************************************************/
#define MAIN_SPEED_LEVEL_TABLE_CNT  3
#define MIDDLE_CATEGORY_CNT 1
typedef struct TABLE_MAIN_SPEED_LEVEL
{
    int para_cnt = MAIN_SPEED_LEVEL_TABLE_CNT;

    //ini file name
    QString MainCategory = "MainSpeedLevel.ini";

    //ini title
    QString MidCategory[MIDDLE_CATEGORY_CNT] = { "MAIN SPEED LEVEL" } ;

    //ini para name
    QString SubCategory[MAIN_SPEED_LEVEL_TABLE_CNT] =
                                                {
                                                    "LOW SPEED",
                                                    "MID SPEED",
                                                    "HIGH SPEED"
                                                };

    //ini para val type
    VAL_TYPE ValType[MAIN_SPEED_LEVEL_TABLE_CNT] = {INT, INT, INT};//

    bool SameFlag[MAIN_SPEED_LEVEL_TABLE_CNT] = {true, };

    //ini para value
    QString Cur_para_val[MAIN_SPEED_LEVEL_TABLE_CNT];
    QString Old_para_val[MAIN_SPEED_LEVEL_TABLE_CNT];

    QString Remarks[MAIN_SPEED_LEVEL_TABLE_CNT];
} ;
//end 2025_01_23_shha SpeedTable

/****************************************************
 *CTable Manager
 ****************************************************/
class CTableManager
{
public:
    CTableManager();
    ~CTableManager();

    void Init();
    void InitPara();

    void InitParaSingular();
    void InitMainSpeedTable(); //2025_01_23_shha SpeedTable
};

#endif // CMANAGERINIWIDGET_H
