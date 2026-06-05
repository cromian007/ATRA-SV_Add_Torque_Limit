#include <QMessageBox>
#include <QDebug>

#include "setup_interlock.h"

setup_interlock* setup_interlock::m_pInstance = NULL;

setup_interlock* setup_interlock::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new setup_interlock();
    }
    return m_pInstance;
}

setup_interlock::setup_interlock(QWidget *parent) : QWidget(parent),
        system(SystemStatus::getInstance()){
    setGeometry(0, 0, 793, 387);

    initSetting();
}

setup_interlock::~setup_interlock(){
}

void setup_interlock::showEvent(QShowEvent *){

    QString valName = DEF_VAL_INTERLOCK;
    cn_variant value;

    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)){
        flag = value.val.f32;
    }

    updateBtns(system->getInterLockFlag());
}

void setup_interlock::hideEvent(QHideEvent *){

}

void setup_interlock::initSetting(){

    QString valName = DEF_VAL_INTERLOCK;
    cn_variant value;
    QPushButton* btnSave = new QPushButton("SAVE", this);

    interlockSize = 0;

    btnSave->setGeometry(715,15,65,365);

    connect(btnSave, SIGNAL(clicked()), this, SLOT(onClickBtnSave()));

    flag = 0;

    add(DEF_INTLOCK_SLITVALVE, "SLIT VALVE");
    add(DEF_INTLOCK_LIFT, "LOADLOCK LIFT");
    add(DEF_INTLOCK_AWC, "AWC CORRECTION");
    add(DEF_INTLOCK_PRESENT_SENSOR, "PRESENT SENSOR");
    add(DEF_INTLOCK_AHS_FUNCTION, "AHS FUNCTION");
    add(DEF_INTLOCK_WAFER_CHECK, "WAFER CHECK");
    add(DEF_INTLOCK_WAFER_SLIDING, "WAFER SLIDING");
    add(DEF_INTLOCK_FAN, "FAN");

    align(50, 10);

    if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER,valName,&value)){
        flag = value.val.f32;
    }

    allFlag = flag;

    saveInterlock();

    connect(system, SIGNAL(interLockChanged(int)),
                    this, SLOT(updateBtns(int)));
    connect(system, SIGNAL(digitalInputChanged(const cn_ui32*)),
                    this, SLOT(ckInterlockPass(const cn_ui32*)));

    updateBtns(system->getInterLockFlag());
    ckInterlockPass(system->getDigitalInput());
}

void setup_interlock::add(int id, QString name){

    QLabel* label = new QLabel(name, this);
    QPushButton* btn = new QPushButton(name, this);

    btn->setCheckable(true);
    btn->setText("ENABLE");

    connect(btn, SIGNAL(clicked()), this, SLOT(onClickBtn()));

    labelMap.insert(id, label);
    btnMap.insert(id, btn);

    interlockSize++;

    flag |= id;
}

void setup_interlock::remove(int id){

    QLabel* label = labelMap[id];
    QPushButton* btn = btnMap[id];

    labelMap.remove(id);
    btnMap.remove(id);

    label->close();
    btn->close();

    flag &= ~id;
}

void setup_interlock::align(int gap){
    align(gap, gap);
}

void setup_interlock::align(int xGap, int yGap){
    int x = xGap;
    int y = yGap;
    int btnWidth = ((width() - (xGap * 2)) / 2) - 20;
    int btnHeight = ((height() - yGap) / btnMap.size()) - yGap;

    if(btnHeight > 40){
        btnHeight = 40;
    }

    foreach(QLabel* label, labelMap.values()){
        label->setGeometry(x, y, btnWidth, btnHeight);
        y += btnHeight + yGap;
    }

    y = yGap;

    foreach(QPushButton* btn, btnMap.values()){
        btn->setGeometry(x + btnWidth, y, btnWidth, btnHeight);
        y += btnHeight + yGap;
    }
}

//==============================================================


void setup_interlock::setCheckSt(int id){
    if((flag & id) > 0){
        btnMap[id]->setChecked(true);
        btnMap[id]->setText("ENABLE");
    }
    else{
        btnMap[id]->setChecked(false);
        btnMap[id]->setText("DISABLE");
    }
}

void setup_interlock::updateBtns(const int &interlockMode){
    if(interlockMode < 0){
        return;
    }

    flag = interlockMode;

    foreach(int id, btnMap.keys()){
        setCheckSt(id);
    }
}

void setup_interlock::onClickBtn(){

    if(QPushButton* btn = qobject_cast<QPushButton*>(sender())){
        int id = btnMap.key(btn);

        flag ^= id;

        saveInterlock();
    }
}

void setup_interlock::onClickBtnSave(){

    dlg_messagebox msg;

    nrobo->saveVariable();

    msg.msgInfo(MSG_INFORM, "variable save", "Save completed");
    msg.exec();
}

void setup_interlock::saveInterlock(){

    QString valName = DEF_VAL_INTERLOCK;
    cn_variant value;

    value.val.f32 = flag;

    nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);

    isModeChange = true;
    ckInterlockPass(system->getDigitalInput());
}

int setup_interlock::getNumberOfInterlock(){
    return interlockSize;
}

void setup_interlock::ckInterlockPass(const cn_ui32 *diFlag){

    if((diFlag[0] & (1 << ((system->systemIO[IN_REMOTE]) - 1))) > 0){
        if(flag == allFlag){
            system->setInterlockPass(true);
        }
        else if(isModeChange){
            int reply;

            system->setInterlockPass(false);

            reply = QMessageBox::warning(this, "Interlock warning",
                        "Some interlock is offed\nRealy want to continue?",
                        QMessageBox::Yes|QMessageBox::No);

            system->setInterlockPass(reply == QMessageBox::Yes);
        }

        isModeChange = false;
    }
    else{
        system->setInterlockPass(false);
        isModeChange = true;
    }
}
