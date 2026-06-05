#ifndef SETUP_ROBOTSPEED_H
#define SETUP_ROBOTSPEED_H

#include <QWidget>
#include "define_default.h"

#define SPEED_LOW   10
#define SPEED_MID   50
#define SPEED_HIGH  100
#define HOME_LOW    10
#define HOME_MID    20
#define HOME_HIGH    30

namespace Ui {
class setup_robotspeed;
}

struct MOTIONSPEED{
    int onWaferspd;
    int noneWaferspd;
    int homespd;
    int updownSpd;
};

class setup_robotspeed : public QWidget
{
    Q_OBJECT

public:
    explicit setup_robotspeed(QWidget *parent = 0);
    static setup_robotspeed* getInstance();
    ~setup_robotspeed();

private:
    Ui::setup_robotspeed *ui;
    static setup_robotspeed* m_pInstance;
    struct MOTIONSPEED speed;
    void loadData();

private slots :
    //void slotsetData();
    //void slotresetData();
};

#endif // SETUP_ROBOTSPEED_H
