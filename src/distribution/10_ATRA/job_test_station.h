#ifndef JOB_TEST_STATION_H
#define JOB_TEST_STATION_H

#include <QWidget>
#include <QIcon>
#include <QTimer>
#include <QPushButton>
#include <QVector>
#include <QString>
#include <QLCDNumber>
#include <QLineEdit>
#include <QLabel>
#include <QTimer>

#include "define_default.h"
#include "systemstatus.h"
#include "clickablewidgets.h"
#include "setupjogaxis.h"

// 2024-12-03 psy
#include "datatabwidget_robo.h"

#define AWC_CORRECTION_LIMIT_MAX 5
#define SENSOR_CHANNEL_NO    8

enum STNTYPE{
    NONE_STAGE,
    ALIGNER_STAGE,
    CASSETE_STAGE,
    TRANSFER_STAGE
};

enum MOTION_METHOD{
    NONE_MOTION_TYPE,
    RAXIS_TYPE,
    LINEAR_TYPE
};

enum ELBOW_TYPE{
    NONE_ELBOW_TYPE,
    NEGATIVE_ELBOW_TYPE,
    POSITIVE_ELBOW_TYPE
};

enum WRIST_TYPE{
    NONE_WRIST_TYPE,
    NEGATIVE_WRIST_TYPE,
    POSITIVE_WRIST_TYPE
};

enum HINT_TYPE{
    NONE_HINT_TYPE,
    HINT_RELATIVE_TYPE,
    HINT_LINEAR_TYPE
};

enum STNPRAM_NUM{
    //teaching point
    STN_NUM_LOCA_LOW,
    STN_NUM_LOCA_UP,
    STN_NUM_JLOCA,

    //param1
    STN_NUM_STATION_USE,//2024_11_18_shha
    STN_NUM_SLOT,
    STN_NUM_SPEED,
    STN_NUM_PITCH,
    STN_NUM_DOORIN,

    //param2
    STN_NUM_UPSTR,
    STN_NUM_DOWNSTR,
    STN_NUM_UPSPD,
    STN_NUM_DOWNSPD,
    STN_NUM_DOOROUT,

    //param3
    STN_NUM_GRIPOFF,
    STN_NUM_ELEVATOROFF,
    STN_NUM_PLACEOFF,
    STN_NUM_GRIP_DETECT_CHECK_TIME,
    STN_NUM_WAFER_DETECT_CHECK_TIME,
    STN_NUM_PITCH_MOTION_ENABLE,
    STN_NUM_PITCH_SENSOR_DELAY_TIME,

    //param4
    STN_NUM_RTCDTC,
    STN_NUM_RTCDEGREE,
    STN_NUM_INTERMEDIDATEONOFF,
    STN_NUM_INTERMEDIATE_OFFSET_X,
    STN_NUM_INTERMEDIATE_OFFSET_Y,

    //param5
    STN_NUM_MOTION,
    STN_NUM_ELBOW,
    STN_NUM_WRIST,
    STN_NUM_HINT,
    STN_NUM_WAITOFFSET,

    //param6
    STN_NUM_COL_FREE_1ST_ENABLE,
    STN_NUM_COL_FREE_1ST_OFFSET,
    STN_NUM_COL_FREE_2ND_ENABLE,
    STN_NUM_COL_FREE_2ND_OFFSET,
    STN_NUM_AWC_ENABLE,

    //param7
    STN_NUM_WAFER_SELECT_MODE,
    STN_NUM_AWCCHANNEL,
    STN_NUM_AWCLIMMINX,
    STN_NUM_AWCLIMMINY,
    STN_NUM_AWCLIMMAXX,
    STN_NUM_AWCLIMMAXY,

    //param8
    STN_NUM_MAP_USE,
    STN_NUM_MAP_ALARM_USE,
    STN_NUM_MAPPING_SPEED,
    STN_NUM_THICKNESS_OFFSET1,
    STN_NUM_THICKNESS_OFFSET2,
    STN_NUM_WAFER_AREA_OFFSET_DN,
    STN_NUM_WAFER_AREA_OFFSET_UP,
    STN_NUM_MAP_OFFSET_Z_DN,
    STN_NUM_MAP_OFFSET_Z_UP,

    //param9
    STN_NUM_MAP_DIST_DETECT,
    STN_NUM_MAP_SAFE_COUNT,
    STN_NUM_MAP_SAFE1_DIST,
    STN_NUM_MAP_SAFE2_DIST,
    STN_NUM_MAP_WTOW_MIN,
    STN_NUM_MAP_WTOW_MAX

};

//PARAM 7 2024_09_05_shha awc_sensor_select
enum SEL_AWC_SEN
{
    SEL_NONE =  0,
    SEL_BOTH =  1,
    SEL_LEFT =  2,
    SEL_RIGHT = 3
};

struct STN_PARAMETER{
    //teaching point
    cn_trans trans_low;
    cn_trans trans_up;
    cn_joint joint;

    //param1
    int numSlot;
    int speed;
    float pitch;
    int doorIn;

    //2024_11_18_shha
    bool bUsed;

    //param2
    float upStroke;
    float downStroke;
    float upSpeed;
    float downSpeed;
    int doorOut;

    //param3
    float EdgeIdt;
    float ElevatorOffset;
    float PlaceOffset;
    float GripDetectChkTime;
    float WaferDetectChkTime;
    bool bPitchMotionEnable;
    float dPitchSensorDelayTime;

    //param4
    float rtcDtc;
    float rtcDegree;
    bool isIntermediateEnable;
    float intermediateOffsetX;
    float intermediateOffsetY;

    //param5
    int motion;
    int elbow;
    int wrist;
    int hint;
    float waitoffset;

    //param6
    bool collisionFree1stEnbale;
    float collisionFree1stOffset;
    bool collisionFree2ndEnbale;
    float collisionFree2ndOffset;
    bool isAwcEnable;

    //param7
    SEL_AWC_SEN sel_awc_sen;
    int awcSenChannel;
    float awcLimMinX;
    float awcLimMinY;
    float awcLimMaxX;
    float awcLimMaxY;

    //param8
    bool  bMappingUsed;
    bool  bMappingAlarmUsed;
    float fMappingSpeed;
    float fThicknessOffset_1;
    float fThicknessOffset_2;
    float fAreaOffsetDn;
    float fAreaOffsetUp;
    float fMapOffsetZDn;
    float fMapOffsetZUp;

    //param9
    float fMapSafeCount;
    float fMapDistDetect;
    float fMapSafe1_Dist;
    float fMapSafe2_Dist;
    float fMapWtoW_Min;
    float fMapWtoW_Max;

};

struct STN_AXISVIEW{
    QLabel* label;
    ClickableLineEdit* edit;
    int posIndex;

    bool operator<(const STN_AXISVIEW o) const{
        return posIndex < o.posIndex;
    }
};

struct CURLOCA_OPTION{
    CNR_TEACH_COORDINATE coord;
    int index;
};


namespace Ui {
class job_test_station;
}

class job_test_station : public QWidget{
    Q_OBJECT
private:
    static job_test_station* m_pInstance;
    Ui::job_test_station *ui;
    SystemStatus* system;
    SetupJogAxis* axis;
    STN_PARAMETER stnprm;
    STN_PARAMETER oldParam[DEF_MAX_NUM_STATION];
    STN_PARAMETER loadedParam;
    int curStationNo;
    QList<STN_AXISVIEW> axisList[2];
    static CURLOCA_OPTION option;

    // 2024-12-03 psy
    DataTabWidget_Robo* m_pTabWidget;
    bool m_bShowPageBtn;
    bool m_bError;

    int iWaferHandlingCount, iOldWaferHandlingCount;
    int functionPage=0;

private:
    explicit job_test_station(QWidget *parent = 0);
    void addEdit(QLineEdit** body);
    void initDisplays();
    void initBtns();
    void allDataRead();
    void setStnNo(int stnNo);
    void updateView();
    QString paramToString(int num);
    QString paramToString(float num);

    void setcolliFree1stEnable(bool isEnable);
    void setcolliFree2ndEnable(bool isEnable);
    void setIntermediateEnable(bool isEnable);
    bool isChanged();

    void updateElbowType(int elbowtype);
    //void updateWristType(int wristtype);
    void updateMotionType(int motiontype);
    void updateHintType(int hinttype);

    // 240529 jylee PitchMotionEnable
    void setPitchMotionEnable(bool isEnable);

    //2024_06_13_shha ATRA-SV param9
    void setMapSafeCount(int count);

    //2024_08_20_shha param8
    void setAwcSensorLocation(int location);
    void setMappingUse(bool isEnable);//2024_11_18_shha

    void setStationUse(bool isEnable);

    //2024_11_22_shha
    void setMappingAlarmUse(bool isEnable);

    //2024_12_03 psy
    void showPageBtn(bool bShow);
    void showTab(bool bShow);
    void setErrorLabel(QString strError);

public:
    static job_test_station* getInstance();
    ~job_test_station();
    void align(int gap);
    void add(QString name, int pos = 0);
    void readStnParam(int stnNo);
    static QString getCurLocation();
    void getLoadedParam();
    int parameterSave(int stnNum);
    void RefreshData();

    //240502 jylee Add rTheta
    cn_trans dxdyRthetaconvert(const cn_trans inputTrans, bool &isErr);
    float xyToDegreeT(float x, float y);

    //241206 PSY
    DataTabWidget_Robo* getTabWidget() { return m_pTabWidget; }

signals:
    void stnNoChanged();

private slots:
    void on_pushButton_job_station_save_clicked();
    void stationChange();
    void onToggle();
    void initParams();
    void onAxisEdit();
    void loadData();
    void onEditParam();
    void onClearStn();
    void handdlebutton();
    void updateTeachModeState(const TEACH_MODE &mode);
    //2024_12_03 psy
    void updatePageBtn(bool bShow);
};

extern STN_PARAMETER g_stLoadedParam[DEF_MAX_NUM_STATION];

#endif // JOB_TEST_STATION_H
