#ifndef DTPKEYFUNCTION_H
#define DTPKEYFUNCTION_H

#include <QObject>
#include <QMap>

#include "dtp7hardware.h"
#include "systemstatus.h"
#include "setupjogaxis.h"


class DTPKeyFunction : public QObject{
    Q_OBJECT
private:
    static DTPKeyFunction* instance;
    QMap<ENUM_KEYPAD, void (*)(int, bool)> functionMap;
    QList<void (*)(int, bool)> jogFuncList;
    SystemStatus* system;
    SetupJogAxis* axis;
    int numPage[2];
    int curPage;
    QList<QMap<int, int> > functionPage[2];
    CNR_TEACH_COORDINATE curCoord;

private:
    explicit DTPKeyFunction(QObject *parent = 0);
    void initFunction();
    void initFuncList();
    void updateKeyFunction();

public:
    static DTPKeyFunction* getInstance();
    void start();
    void stop();
    void setKeyLineJog(int lineNo, unsigned int axisNo);
    void setPage(QList<QMap<int, int> > pageDatas, int coord);
    QList<QMap<int, int> >* getPageData();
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
    static void jogAxis9(int mode, bool isPlus);
    static void jogAxis10(int mode, bool isPlus);
    static void jogAxis11(int mode, bool isPlus);
    static void jogAxis12(int mode, bool isPlus);
    static void jogAxis13(int mode, bool isPlus);
    static void jogAxis14(int mode, bool isPlus);
    static void jogAxis15(int mode, bool isPlus);
    static void jogAxis16(int mode, bool isPlus);
    static void pageControl(int mode, bool isPlus);

signals:
    void pageChanged(const int &page);
    void pageRequest(const bool &isPlus);

private slots:
    void updateJog();
    void onKeyEvent(const ENUM_KEYPAD &key, const int &mode);
    void onPageRequest(const bool &isPlus);
    void onPageChanged(const int &page);
    void onCoordChanged(const CNR_TEACH_COORDINATE &coord);
};

#endif // DTPKEYFUNCTION_H
