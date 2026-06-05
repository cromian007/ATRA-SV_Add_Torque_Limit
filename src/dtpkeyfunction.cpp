#include <math.h>
#include <QDebug>

#include "dtpkeyfunction.h"
#include "corerobotdefine.h"
#include "job_teach_jointcoordi.h"
#include "setupjogaxis.h"
#include "dlg_messagebox.h"
#include "define_default.h"


DTPKeyFunction* DTPKeyFunction::instance = NULL;

DTPKeyFunction* DTPKeyFunction::getInstance(){
    if(instance == NULL){
        instance = new DTPKeyFunction();
    }

    return instance;
}

DTPKeyFunction::DTPKeyFunction(QObject *parent) : QObject(parent),
        system(SystemStatus::getInstance()),
        axis(SetupJogAxis::getInstance()){
    initFunction();
    initFuncList();

    curCoord = system->getCoordinate();

    connect(system, SIGNAL(coordinateChanged(CNR_TEACH_COORDINATE)),
            this, SLOT(onCoordChanged(CNR_TEACH_COORDINATE)));
    connect(axis, SIGNAL(axisUpdate()), this, SLOT(updateJog()));
    connect(this, SIGNAL(pageRequest(bool)), this, SLOT(onPageRequest(bool)));
    connect(this, SIGNAL(pageChanged(int)), this, SLOT(onPageChanged(int)));
}

void DTPKeyFunction::initFunction(){
    functionMap.insert(KEYPAD_NONE, nullFunction);
    functionMap.insert(KEYPAD_UP, nullFunction);
    functionMap.insert(KEYPAD_DOWN, nullFunction);
    functionMap.insert(KEYPAD_LEFT, nullFunction);
    functionMap.insert(KEYPAD_RIGHT, nullFunction);
    functionMap.insert(KEYPAD_F6, coordiShift);
    functionMap.insert(KEYPAD_F7, errorReset);
    functionMap.insert(KEYPAD_F8, servoControl);
    functionMap.insert(KEYPAD_A, nullFunction);
    functionMap.insert(KEYPAD_B, nullFunction);
    functionMap.insert(KEYPAD_C, nullFunction);
    functionMap.insert(KEYPAD_D, nullFunction);
    functionMap.insert(KEYPAD_E, nullFunction);
    functionMap.insert(KEYPAD_F, nullFunction);
    functionMap.insert(KEYPAD_G, nullFunction);
    functionMap.insert(KEYPAD_H, nullFunction);
    functionMap.insert(KEYPAD_I, nullFunction);
    functionMap.insert(KEYPAD_J, nullFunction);
    functionMap.insert(KEYPAD_K, speedControl);
    functionMap.insert(KEYPAD_L, speedControl);
    functionMap.insert(KEYPAD_UNKOWN, nullFunction);
}

void DTPKeyFunction::initFuncList(){
    jogFuncList.append(nullFunction);
    jogFuncList.append(jogAxis1);
    jogFuncList.append(jogAxis2);
    jogFuncList.append(jogAxis3);
    jogFuncList.append(jogAxis4);
    jogFuncList.append(jogAxis5);
    jogFuncList.append(jogAxis6);
    jogFuncList.append(jogAxis7);
    jogFuncList.append(jogAxis8);
    jogFuncList.append(jogAxis9);
    jogFuncList.append(jogAxis10);
    jogFuncList.append(jogAxis11);
    jogFuncList.append(jogAxis12);
    jogFuncList.append(jogAxis13);
    jogFuncList.append(jogAxis14);
    jogFuncList.append(jogAxis15);
    jogFuncList.append(jogAxis16);
}

void DTPKeyFunction::updateJog(){
    curPage = 1;

    for(int i=0; i<2; i++){
        int axisNum = axis->getNumAxis(i);
        int numAxisUse;

        if(axisNum > DEF_DTP7_NUM_AXISKEY){
            numAxisUse = DEF_DTP7_NUM_AXISKEY - 1;
        }
        else{
            numAxisUse = axisNum;
        }

        numPage[i] = ceil((double)axisNum / (double)numAxisUse);
        functionPage[i].clear();

        QMap<int, int> funcMap;

        foreach(AXIS_INFO info, axis->getAxisList(i)){
            funcMap.insert(info.pos, info.id);
        }

        for(int j=0; j<numPage[i]; j++){
            QMap<int, int> funcNo;

            for(int k=1; k<=numAxisUse; k++){
                if(funcMap.contains(k + (numAxisUse * j))){
                    funcNo.insert(k, funcMap[k + (numAxisUse * j)]);
                }
            }

            functionPage[i].append(funcNo);
        }
    }

    onCoordChanged(curCoord);
}

void DTPKeyFunction::start(){
    connect(Dtp7Hardware::getInstance(), SIGNAL(keyEvent(ENUM_KEYPAD,int)),
            this, SLOT(onKeyEvent(ENUM_KEYPAD,int)));
}

void DTPKeyFunction::stop(){
    disconnect(Dtp7Hardware::getInstance(), SIGNAL(keyEvent(ENUM_KEYPAD,int)),
            this, SLOT(onKeyEvent(ENUM_KEYPAD,int)));
}

void DTPKeyFunction::setKeyLineJog(int lineNo, unsigned int axisNo){
    if((int)(axisNo + 1) < jogFuncList.size()){
        switch(lineNo){
            case 1:
                functionMap.insert(KEYPAD_A, jogFuncList[axisNo]);
                functionMap.insert(KEYPAD_B, jogFuncList[axisNo]);
                break;

            case 2:
                functionMap.insert(KEYPAD_C, jogFuncList[axisNo]);
                functionMap.insert(KEYPAD_D, jogFuncList[axisNo]);
                break;

            case 3:
                functionMap.insert(KEYPAD_E, jogFuncList[axisNo]);
                functionMap.insert(KEYPAD_F, jogFuncList[axisNo]);
                break;

            case 4:
                functionMap.insert(KEYPAD_G, jogFuncList[axisNo]);
                functionMap.insert(KEYPAD_H, jogFuncList[axisNo]);
                break;

            case 5:
                functionMap.insert(KEYPAD_I, jogFuncList[axisNo]);
                functionMap.insert(KEYPAD_J, jogFuncList[axisNo]);
                break;

            default:
                break;
        }
    }
}

void DTPKeyFunction::setPage(QList<QMap<int, int> > pageDatas, int coord){
    if((coord >= 0) && (coord < 2)){
        functionPage[coord] = pageDatas;

        numPage[coord] = pageDatas.size();

        onPageChanged(1);
    }
}

QList<QMap<int, int> > *DTPKeyFunction::getPageData(){
    return functionPage;
}

void DTPKeyFunction::onKeyEvent(const ENUM_KEYPAD &key, const int &mode){

//    qDebug() << "key : " << key;

    switch(key){
        case KEYPAD_UP:
        case KEYPAD_DOWN:
        case KEYPAD_LEFT:
        case KEYPAD_RIGHT:
        case KEYPAD_F6:
        case KEYPAD_F7:
        case KEYPAD_F8:
        case KEYPAD_A:
        case KEYPAD_C:
        case KEYPAD_E:
        case KEYPAD_G:
        case KEYPAD_I:
        case KEYPAD_K:
            functionMap[key](mode, false);
            break;

        case KEYPAD_B:
        case KEYPAD_D:
        case KEYPAD_F:
        case KEYPAD_H:
        case KEYPAD_J:
        case KEYPAD_L:
            functionMap[key](mode, true);
            break;

        default:
            break;
    }
}

void DTPKeyFunction::nullFunction(int, bool){

}

void DTPKeyFunction::coordiShift(int mode, bool){
    if(mode){
        int coord = nrobo->getCoordinate();

        bool useUserCoord = false;
        nrobo->getUseUserCoordFlag(&useUserCoord);

        if(useUserCoord){
            if(coord == 0){
                coord = 3;
            }
            else{
                coord = 0;
            }
        }
        else{
              // 19.06.26 Mun revision
//            if(++coord >= 3){
//                coord = 0;
//            }
            if(coord == 0) coord = 2;
            else coord = 0;
        }

        nrobo->setCoordinate(coord);
    }
}

void DTPKeyFunction::errorReset(int mode, bool){
    if(mode){
        SystemStatus::getInstance()->errorReset();
    }
}

void DTPKeyFunction::servoControl(int mode, bool){

    dlg_messagebox msg;

    if(mode){
        switch (SystemStatus::getInstance()->getMode()){
            case TEACH_REMOTE:
            case TEACH_DENIED:
                msg.msgInfo(MSG_FORBID, "Error", "Switch to other Mode");
                msg.exec();
                return;
            break;
        default:
            break;
        }

        nrobo->setServoOn((!SystemStatus::getInstance()->isServo())
                          & (SystemStatus::getInstance()->isServooff));
    }
}

void DTPKeyFunction::speedControl(int mode, bool isPlus){
    dlg_messagebox msg;

    if(SystemStatus::getInstance()->getMode() == TEACH_REMOTE){
        msg.msgInfo(MSG_FORBID,"Illegal mode","Switch to other mode");
        msg.exec();
        return;
    }
    if(mode){
        int speed;

        if(nrobo->getTeachMode()){
            speed = nrobo->getTeachSpeed();

            if(isPlus){
                if(++speed > 2){
                    speed = 2;
                }
            }
            else{
                if(--speed < 0){
                    speed = 0;
                }
            }

            nrobo->setTeachSpeed(speed);
        }
        else{
            speed = nrobo->getOverrideSpeed();

#if((CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) || \
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) || \
    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) ||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q))||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)

                if(isPlus){
                    switch(speed){
                    case DEF_ROBOT_SPEED_HIGH :
                        break;
                    case DEF_ROBOT_SPEED_MID :
                        speed = DEF_ROBOT_SPEED_HIGH;
                        break;
                    case DEF_ROBOT_SPEED_LOW :
                        speed = DEF_ROBOT_SPEED_MID;
                        break;
                    }
                coreSetSpeed(speed);
                }
                else{
                    switch(speed){
                    case DEF_ROBOT_SPEED_HIGH :
                         speed = DEF_ROBOT_SPEED_MID;
                        break;
                    case DEF_ROBOT_SPEED_MID :
                        speed = DEF_ROBOT_SPEED_LOW;
                        break;
                    case DEF_ROBOT_SPEED_LOW :
                        break;
                    }
                coreSetSpeed(speed);
                }
#else
                if(isPlus){
                    speed = speed + 5;
                    if(speed <= 100){
//                    nrobo->setSpeed(speed);
                    coreSetSpeed(speed);
                }
            }
                else{
                    speed = speed - 5;
                    if(speed >= 5){
//                    nrobo->setSpeed(speed);
                    coreSetSpeed(speed);
                }
            }
#endif
            }
        }
    }

void DTPKeyFunction::jogAxis1(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 0;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis2(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 1;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis3(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 2;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis4(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 3;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis5(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 4;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis6(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 5;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis7(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 6;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis8(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 7;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis9(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 8;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis10(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 9;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis11(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 10;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis12(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 11;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis13(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 12;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis14(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 13;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis15(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 14;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::jogAxis16(int mode, bool isPlus){
    unsigned int flag = 0x0001 << 15;
    unsigned int jogValue[2] = {0x0000, 0x0000};

    if(isPlus){
        jogValue[0] = flag;
    }
    else{
        jogValue[1] = flag;
    }

    if(mode){
        nrobo->setJogOn(jogValue[0], jogValue[1]);
    }
    else{
        nrobo->setJogOff(jogValue[0], jogValue[1]);
    }
}

void DTPKeyFunction::pageControl(int mode, bool isPlus){
    if(mode){
        emit DTPKeyFunction::getInstance()->pageRequest(isPlus);
    }
}

void DTPKeyFunction::onPageRequest(const bool &isPlus){
    int coord = 0;

    switch(curCoord){
        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            coord = 1;
            break;

        default :
            coord = 0;
            break;
    }

    if(isPlus){
        if(curPage < numPage[coord]){
            emit pageChanged(++curPage);
        }
    }
    else{
        if(curPage > 1){
            emit pageChanged(--curPage);
        }
    }
}

void DTPKeyFunction::updateKeyFunction(){
    int index = curPage - 1;
    int coord = 0;

    initFunction();

    switch(curCoord){
        case CNR_TC_BASE:
        case CNR_TC_TOOL:
            coord = 1;
            break;

        default :
            coord = 0;
            break;
    }

    if((functionPage[coord].size() > index) && (curPage > 0)){
        QList<int> keyList = functionPage[coord][index].keys();

        for(int i=1; i<=DEF_DTP7_NUM_AXISKEY; i++){
            if(keyList.contains(i)){
                setKeyLineJog(i, functionPage[coord][index][i]);
            }
        }
    }

    if(numPage[coord] > 1){
        functionMap.insert(KEYPAD_I, pageControl);
        functionMap.insert(KEYPAD_J, pageControl);
    }
}

void DTPKeyFunction::onPageChanged(const int &page){
    curPage = page;

    updateKeyFunction();
}

void DTPKeyFunction::onCoordChanged(const CNR_TEACH_COORDINATE &coord){
    curCoord = coord;

    emit pageChanged(1);
}

