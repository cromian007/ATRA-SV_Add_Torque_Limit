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
    STN_NUM_LOCA_LOW,
    STN_NUM_LOCA_UP,
    STN_NUM_JLOCA,
    STN_NUM_SLOT,
    STN_NUM_SPEED,
    STN_NUM_PITCH,
    STN_NUM_UPSTR,
    STN_NUM_DOWNSTR,
    STN_NUM_DOORIN,
    STN_NUM_DOOROUT,
    STN_NUM_UPSPD,
    STN_NUM_DOWNSPD,
    STN_NUM_AWCONOFF,
    STN_NUM_AWCCHANNEL,
    STN_NUM_AWCLIMMINX,
    STN_NUM_AWCLIMMINY,
    STN_NUM_AWCLIMMAXX,
    STN_NUM_AWCLIMMAXY,
    STN_NUM_STNTYPE,
    STN_NUM_RTCDTC,
    STN_NUM_RTCDEGREE,
    STN_NUM_MOTION,
    STN_NUM_ELBOW,
    STN_NUM_WRIST,
    STN_NUM_WAITOFFSET,
    STN_NUM_ISREAR,
    STN_NUM_ISREAR_2,
    STN_NUM_WAITREAR_OFFSET,
    STN_NUM_WAITREAR_OFFSET_2,
    STN_NUM_INTERMEDIATE_OFFSET_X,
    STN_NUM_INTERMEDIATE_OFFSET_Y,
    STN_NUM_HINT,
    STN_NUM_INTERMEDIDATEONOFF,

    //240216 jylee DiagonalMotion add
    STN_NUM_DIAGONAL_MOTION_ON_OFF,

    //240529 jylee PitchSensorDelayTime
    STN_NUM_PITCH_SENSOR_DELAY_TIME,

    //240529 jylee PitchMotionEnable
    STN_NUM_PITCH_MOTION_ENABLE
};

struct STN_PARAMETER{
    cn_trans trans_low;
    cn_trans trans_up;
    cn_joint joint;
    int numSlot;
    int speed;
    int stntype;
    float pitch;
    float upStroke;
    float downStroke;
    int doorIn;
    int doorOut;
    float upSpeed;
    float downSpeed;
    bool isAwcEnable;
    int awcSenChannel;
    float awcLimMinX;
    float awcLimMinY;
    float awcLimMaxX;
    float awcLimMaxY;
    float rtcdtc;
    float rtcdegree;
    int motion;
    int elbow;
    int wrist;
    float waitoffset;
    bool isRear;
    bool isRear_2;
    float waitRearOffset;
    float waitRearOffset_2;
    float intermediateOffsetX;
    float intermediateOffsetY;
    int hint;
    bool isIntermediateEnable;

    //240216 jylee DiagonalMotion add
    bool bDiagonalMotionOnOff;

    //240529 jylee PitchSensorDelayTime
    float dPitchSensorDelayTime;

    // 240529 jylee PitchMotionEnable
    float bPitchMotionEnable;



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
    void setAwcEnable(bool isEnable);
    void setRearEnable(bool isEnable);
    void setRearEnable_2(bool isEnable);
    void setIntermediateEnable(bool isEnable);
    bool isChanged();
    void updateStnType(int stn_type);
    void updateElbowType(int elbowtype);
    void updateWristType(int wristtype);
    void updateMotionType(int motiontype);
    void updateHintType(int hinttype);

    //240216 jylee DiagonalMotion add
    void setDiagonalMotionEnable(bool isEnable);

    // 240529 jylee PitchMotionEnable
    void setPitchMotionEnable(bool isEnable);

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
};

#endif // JOB_TEST_STATION_H
