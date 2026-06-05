#ifndef SETUP_INTERLOCK_H
#define SETUP_INTERLOCK_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QList>

#include "define_default.h"
#include "systemstatus.h"

#define DEF_INTLOCK_BIT1_STNDOOR        0x01
#define DEF_INTLOCK_BIT2_FAN            0x02
#define DEF_INTLOCK_BIT3_AWC            0x04
#define DEF_INTLOCK_BIT4_GRIP           0x08
#define DEF_INTLOCK_BIT5_IS_WAFER       0x10
#define DEF_INTLOCK_BIT6_AHS            0x20
#define DEF_INTLOCK_BIT7_PITCH_SENSOR   0x40

class setup_interlock : public QWidget{
    Q_OBJECT
private:
    static setup_interlock* m_pInstance;
    QMap<int, QLabel*> labelMap;
    QMap<int, QPushButton*> btnMap;
    int flag;
    SystemStatus* system;
    QMap<QString, QStringList> robotConfig;
    int allFlag;
    bool isModeChange;
    int interlockSize;

private:
    explicit setup_interlock(QWidget *parent = 0);
    void add(int id, QString name);
    void remove(int id);
    void align(int gap);
    void align(int xGap, int yGap);
    void setCheckSt(int id);
    void saveInterlock();
    void initSetting();

public:
    static setup_interlock* getInstance();
    ~setup_interlock();
    int getNumberOfInterlock();

private slots:
    void updateBtns(const int &interlockMode);
    void onClickBtn();
    void onClickBtnSave();
    void ckInterlockPass(const cn_ui32 *diFlag);

protected:
    virtual void showEvent(QShowEvent *);
    virtual void hideEvent(QHideEvent *);
};

#endif // SETUP_INTERLOCK_H
