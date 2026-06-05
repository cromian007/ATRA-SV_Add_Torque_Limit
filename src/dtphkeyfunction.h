#ifndef DTPHKEYFUNCTION_H
#define DTPHKEYFUNCTION_H

#include <QObject>
#include <QKeyEvent>
#include <QMap>
#include "systemstatus.h"
#include "setupjogaxis.h"

#ifdef PROTECT_SINGULAR
//2024_02_14_shha protect_singular
#include "./Raon/Manager/CManagerRobot.h"//shha
#include <QMessageBox>                  //shha
#endif

enum ENUM_DTPH_KEYPAD{
    DTPH_KEYPAD_NONE = 0,
//240502 jylee tp dryrun mode
#ifdef DEF_TP_DRYRUN_MODE
    DTPH_KEYPAD_LEFT = 16777234,    //16777234
    DTPH_KEYPAD_UP,                 //16777235
    DTPH_KEYPAD_RIGHT,              //16777236
    DTPH_KEYPAD_DOWN,               //16777237
#else
    DTPH_KEYPAD_LEFT = 18,
    DTPH_KEYPAD_UP,
    DTPH_KEYPAD_RIGHT,
    DTPH_KEYPAD_DOWN,
#endif
    DTPH_KEYPAD_F6 = 53,
    DTPH_KEYPAD_F7,
    DTPH_KEYPAD_F8,
    DTPH_KEYPAD_A = 65,
    DTPH_KEYPAD_B,
    DTPH_KEYPAD_C,
    DTPH_KEYPAD_D,
    DTPH_KEYPAD_E,
    DTPH_KEYPAD_F,
    DTPH_KEYPAD_G,
    DTPH_KEYPAD_H,
    DTPH_KEYPAD_I,
    DTPH_KEYPAD_J,
    DTPH_KEYPAD_K,
    DTPH_KEYPAD_L,
    DTPH_KEYPAD_UNKOWN
};

class DTPHkeyFunction : public QObject{
    Q_OBJECT

private:
    static DTPHkeyFunction* instance;
    SystemStatus* system;
    SetupJogAxis* axis;
    QApplication* app;
    int curPage;
    int numPage[2];
    QList<QMap<int, int> > functionPage[2];
//    QMap<ENUM_DTPH_KEYPAD, void (*)(int, bool)> functionMap;
//    QList<void (*)(int,bool)> jogFuncList;
    CNR_TEACH_COORDINATE curCoord;
public:
    QMap<ENUM_DTPH_KEYPAD, void (*)(int, bool)> functionMap;
    QList<void (*)(int,bool)> jogFuncList;

private:
    explicit DTPHkeyFunction(QObject *parent = 0);
    void initFunction();
    void initFuncList();
    void updateKeyFunction();

public:
    static DTPHkeyFunction* getInstance();
    bool eventFilter(QObject *obj, QEvent *event);
    void start();
    void stop();
    void setKeyLineJog(int lineNo, unsigned int axisNo);
    static void nullFunction(int, bool);
    static void coordiShift(int mode, bool);
    static void errorReset(int mode, bool);
    static void servoControl(int mode, bool);
    static void speedControl(int mode, bool isPlus);
    static void jogAxis1(int mode, bool isPlus);
    static void jogAxis2(int mode, bool isPlus);
    static void jogAxis3(int mode, bool isPlus);
    static void jogAxis4(int mode, bool isPlus);
    static void jogAxis5(int mode, bool isPlus);
    static void jogAxis6(int mode, bool isPlus);
    static void jogAxis7(int mode, bool isPlus);
    static void jogAxis8(int mode, bool isPlus);
    static void pageControl(int mode, bool isPlus);
//240502 jylee tp dryrun mode
#ifdef  DEF_TP_DRYRUN_MODE
    static void DryRunKeySwitch(int, bool);
#endif

#ifdef PROTECT_SINGULAR
    //2024_02_14_shha protect_singular
    void AxisJog(int coord, char axis, char dir); //shha dir 1:plus, -1:minus, 0:stop
    void CheckSingularity();					//shha
#endif

signals:
    void pageChanged(const int &page);
    void pageRequest(const bool &isPlus);

private slots:
    void onCoordChanged(const CNR_TEACH_COORDINATE &coord);
    void updateJogAxis();
    void onPageChanged(const int &page);
    void onPageRequest(const bool &isPlus);

#ifdef PROTECT_SINGULAR
    //2024_02_14_shha protect_singular
    void  onTimer();				//shha
    void setWarnning(QString title, QString msg);	//shha
#endif

};

#endif // DTPHKEYFUNCTION_H
