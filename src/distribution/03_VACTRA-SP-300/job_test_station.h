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

enum MOTION_METHOD{
    NONE_MOTION_TYPE,
    RAXIS_TYPE,
    LINEAR_TYPE
};

enum HINT_TYPE{
    HINT_NONE_TYPE,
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
    STN_NUM_RTCDTC,
    STN_NUM_WAITOFFSET,
    STN_NUM_HINT,
    STN_NUM_TEACHEDARM
};

struct STN_PARAMETER{
    cn_trans trans_low;
    cn_trans trans_up;
    cn_joint joint;
    int numSlot;
    int speed;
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
    float waitoffset;
    int hint;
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
    void setHinttype(int hint);
    bool isChanged();
    void updateHintType(int hinttype);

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
    void updateTeachModeState(const TEACH_MODE &mode);
    void handdlebutton();
};

#endif // JOB_TEST_STATION_H
