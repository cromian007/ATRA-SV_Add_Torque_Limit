#include <math.h>
#include <QDebug>

#include "setup_device_client.h"
#include "ui_setup_device_client.h"
#include "define_default.h"
#include "passwordedit.h"
#include "dlg_login.h"
#include "dlg_messagebox.h"
#include "userparamter.h"

#define DEF_PWD_DEVELOPER       "000313"

#if CURRENT_ROBOT == ROBOT_NO_VACTRA_SP2
    #define DEF_AUTHORITY_NONE      SECU_MONITOR_COMMLOG | SECU_MONITOR_SYSTEMLOG \
                                    | SECU_MONITOR_ERRORLOG \
                                    | SECU_JOB_STATION | SECU_JOB_DATA | SECU_SETUP_ACTUALTIME

    #define DEF_AUTHORITY_LEV1      DEF_AUTHORITY_NONE \
                                    | SECU_MONITOR_TORQUE | SECU_MONITOR_SPEED \
                                    | SECU_MONITOR_OVERLOAD | SECU_MONITOR_COUNT \
                                    | SECU_MONITOR_DRIVER | SECU_MONITOR_AWC |SECU_MONITOR_DRIVER_ERROR \
                                    | SECU_PARAM_ROBOTPARAM \


    #define DEF_AUTHORITY_LEV2      DEF_AUTHORITY_LEV1 \
                                    | SECU_MONITOR_IO | SECU_JOB_JOG | SECU_JOB_AWCTEACH \
                                    | SECU_JOB_PICKPLACE \

    #define DEF_AUTHORITY_LEV3      DEF_AUTHORITY_LEV2 \
                                    | SECU_JOB_MACROEDIT | SECU_JOB_GENERALMOTION \
                                    | SECU_JOB_PTOP | SECU_JOB_CYCLERUN \
                                    | SECU_SETUP_SECULEVEL | SECU_SETUP_TIMESETUP \
                                    | SECU_SETUP_IOMANAGER | SECU_SETUP_ZEROING \
                                    | SECU_SETUP_MULTITURN | SECU_SETUP_TORQUELIMIT \
                                    | SECU_SETUP_INTERLOCK
#else
    #define DEF_AUTHORITY_NONE      SECU_MONITOR_COMMLOG | SECU_MONITOR_SYSTEMLOG \
                                    | SECU_MONITOR_ERRORLOG \
                                    | SECU_JOB_STATION | SECU_JOB_DATA | SECU_SETUP_ACTUALTIME

    #define DEF_AUTHORITY_LEV1      DEF_AUTHORITY_NONE \
                                    | SECU_MONITOR_TORQUE | SECU_MONITOR_SPEED \
                                    | SECU_PARAM_ROBOTPARAM \
                                    | SECU_MONITOR_DRIVER | SECU_MONITOR_AWC

    #define DEF_AUTHORITY_LEV2      DEF_AUTHORITY_LEV1 \
                                    | SECU_JOB_JOG | SECU_JOB_AWCTEACH \
                                    | SECU_JOB_PICKPLACE | SECU_JOB_GENERALMOTION \
                                    | SECU_JOB_PTOP| SECU_MONITOR_IO

    #define DEF_AUTHORITY_LEV3      DEF_AUTHORITY_LEV2 \
                                    | SECU_JOB_MACROEDIT | SECU_JOB_CYCLERUN \
                                    | SECU_SETUP_SECULEVEL \
                                    | SECU_SETUP_TIMESETUP | SECU_SETUP_IOMANAGER \
                                    | SECU_SETUP_ZEROING | SECU_SETUP_INTERLOCK \
                                    | SECU_SETUP_TORQUELIMIT
#endif

#define DEF_AUTHORITY_ALL       0xFFFFFFFF


CLIENT_INFO defaultClientInfo[] = {
    {LOG_OUT,   "",         DEF_AUTHORITY_NONE},
    {LEVEL_1,   "000",      DEF_AUTHORITY_LEV1},
    {LEVEL_2,   "0000",     DEF_AUTHORITY_LEV2},
    {LEVEL_3,   "00000",    DEF_AUTHORITY_LEV3}
};

static const int KEY = 75;

setup_device_client* setup_device_client::m_pInstance = NULL;

setup_device_client* setup_device_client::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new setup_device_client();
    }
    return m_pInstance;
}

setup_device_client::setup_device_client(QWidget *parent) : QWidget(parent),
        ui(new Ui::setup_device_client),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    initBtns();
    initCheckBox();

    showLevel = LOG_OUT;
    curLevel = LOG_OUT;

    int numClientInfo = sizeof(defaultClientInfo) / sizeof(CLIENT_INFO);

    for(int i=0; i<numClientInfo; i++){
        defaultMap.insert(defaultClientInfo[i].level, defaultClientInfo[i]);
    }

    connect(system, SIGNAL(loginChanged(bool)), this, SLOT(readFromServer(bool)));
    connect(dlg_login::getInstance(), SIGNAL(levelChange(LOGIN_LEVEL)),
                this, SLOT(onLevelChange(LOGIN_LEVEL)));

    connect(ui->btn_up, SIGNAL(clicked()), this, SLOT(levelChange()));
    connect(ui->btn_down, SIGNAL(clicked()), this, SLOT(levelChange()));
}

setup_device_client::~setup_device_client(){
    delete ui;
}

void setup_device_client::initBtns(){
    ui->pushButton_modify->setText("Information\nModification");
    ui->pushButton_changePassword->setText("Change\nPassword");
    ui->btn_passwordSet->setText("Password\nSetting");
    ui->btn_save->setText("Setting\nSave");

    ui->btn_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_up->setIconSize(QSize(25, 25));

    ui->btn_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_down->setIconSize(QSize(25, 25));
}

//============= SECURITY MANAGE =================================

void setup_device_client::initCheckBox(){
    //monitor
    addCheckBox("I/O", ui->frame_monitor, SECU_MONITOR_IO);
    addCheckBox("SYSTEM LOG", ui->frame_monitor, SECU_MONITOR_SYSTEMLOG);
    addCheckBox("ERROR LOG", ui->frame_monitor, SECU_MONITOR_ERRORLOG);
    addCheckBox("COMMAND LOG", ui->frame_monitor, SECU_MONITOR_COMMLOG);
    addCheckBox("TORQUE", ui->frame_monitor, SECU_MONITOR_TORQUE);
    addCheckBox("SPEED", ui->frame_monitor, SECU_MONITOR_SPEED);
    addCheckBox("OVERLOAD", ui->frame_monitor, SECU_MONITOR_OVERLOAD);
    addCheckBox("COUNT", ui->frame_monitor, SECU_MONITOR_COUNT);
    addCheckBox("DRIVER", ui->frame_monitor, SECU_MONITOR_DRIVER);
    addCheckBox("AWC MONITOR", ui->frame_monitor, SECU_MONITOR_AWC);
    addCheckBox("DRIVER ERROR", ui->frame_monitor, SECU_MONITOR_DRIVER_ERROR);

    //job
    addCheckBox("JOG", ui->frame_job, SECU_JOB_JOG);
    addCheckBox("STATION", ui->frame_job, SECU_JOB_STATION);
    addCheckBox("AWC TEACH", ui->frame_job, SECU_JOB_AWCTEACH);
    addCheckBox("MACRO EDIT", ui->frame_job, SECU_JOB_MACROEDIT);
    addCheckBox("DATA", ui->frame_job, SECU_JOB_DATA);
    addCheckBox("PICK PLACE", ui->frame_job, SECU_JOB_PICKPLACE);
    addCheckBox("GENERAL MOTION", ui->frame_job, SECU_JOB_GENERALMOTION);
    addCheckBox("P TO P", ui->frame_job, SECU_JOB_PTOP);
    addCheckBox("CYCLE RUN", ui->frame_job, SECU_JOB_CYCLERUN);

    //parameter
    addCheckBox("ROBOT\nPARAMETER", ui->frame_parameter, SECU_PARAM_ROBOTPARAM);

    //setup
    addCheckBox("SECURITY LEVEL\nSETUP", ui->frame_setup, SECU_SETUP_SECULEVEL);
    addCheckBox("TIME SETUP", ui->frame_setup, SECU_SETUP_TIMESETUP);
    addCheckBox("I/O MANAGER", ui->frame_setup, SECU_SETUP_IOMANAGER);
    addCheckBox("ZEROING", ui->frame_setup, SECU_SETUP_ZEROING);
    addCheckBox("ENCODER RESET", ui->frame_setup, SECU_SETUP_MULTITURN);
    addCheckBox("TORQUE\nLIMIT", ui->frame_setup, SECU_SETUP_TORQUELIMIT);
    addCheckBox("INTERLOCK", ui->frame_setup, SECU_SETUP_INTERLOCK);
    addCheckBox("OPERATING TIME", ui->frame_setup, SECU_SETUP_ACTUALTIME);

    alignCheckBox();
}

//============= draw checkBox =================================

void setup_device_client::addCheckBox(QString name, QFrame* catgry, unsigned int flag){
    checkBoxMap.insert(flag, new QCheckBox(name, catgry));
    categorySet.insert(catgry);
}

void setup_device_client::alignCheckBox(){
    int xGap = 15;
    int yGap = 3;
    int x = xGap;
    int y = yGap;
    int width = 170;
    int height = 40;
    int size = categorySet.size();
    int index[size];
    QList<QFrame*> categoryList = categorySet.toList();

    for(int i=0; i<size; i++){
        index[i] = 0;
    }

    foreach(QCheckBox* cb, checkBoxMap){
        if(!cb->isHidden()){
            int i = categoryList.indexOf(qobject_cast<QFrame*>(cb->parent()));

            cb->setGeometry(x + ((width + xGap) * (index[i] % 3)),
                            y + ((height + yGap) * floor(index[i] / 3.0)),
                            width, height);
            index[i]++;
        }
    }
}

//========================================================================

void setup_device_client::on_btn_save_clicked(){
    dlg_messagebox msg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID,"critical","Unauthorized..");
        msg.exec();
        return;
    }

    unsigned int showFlag = 0;
    CLIENT_INFO info = clientMap[showLevel];

    foreach(unsigned int key, checkBoxMap.keys()){
        if(checkBoxMap[key]->isChecked()){
            showFlag |= key;
        }
    }

    info.showContents = showFlag;

    clientMap.insert(showLevel, info);

    writeToServer();

    msg.msgInfo(MSG_INFORM,"SAVE","Save Complete!");
    msg.exec();
}

void setup_device_client::levelChange(){
    int lev = (int)showLevel;
    QPushButton* pbt = qobject_cast<QPushButton*>(sender());

    if(pbt == ui->btn_down){
        lev--;
    }
    else if(pbt == ui->btn_up){
        lev++;
    }

    if(lev < 0){
        lev = 0;
    }
    else if(lev > (int)curLevel){
        lev = (int)curLevel;
    }

    if(lev == (int)DEVELOPER){
        lev--;
    }

    showLevel = (LOGIN_LEVEL)lev;

    dataLoad();
}


void setup_device_client::dataLoad(){
    foreach(unsigned int key, checkBoxMap.keys()){
        if((key & clientMap[showLevel].showContents) > 0){
            checkBoxMap[key]->setChecked(true);
        }
        else{
            checkBoxMap[key]->setChecked(false);
        }
    }

    switch(showLevel){
        case LOG_OUT:
            ui->btn_passwordSet->setEnabled(false);
            break;
        default:
            ui->btn_passwordSet->setEnabled(true);
            break;
    }

    ui->line_lev->setText(QString::number((int)showLevel));
}

//=============== PASSWORD ====================================

void setup_device_client::Encrypt(QString origin, QString *enStr){
    int size = origin.size();
    char* source = origin.toUtf8().data();
    char destination[10];

    if((size <= 0) || !enStr){
        return;
    }

    for(int i=0; i<size; i++){
        destination[i] = source[i] ^ KEY;
    }

    enStr->clear();
    for(int k=0; k<size; k++){
        enStr->append(destination[k]);
    }

    return;
}


void setup_device_client::Decrypt(QString enStr, QString *deStr){
    int size = enStr.size();
    char* source = enStr.toUtf8().data();
    char destination[size];

    if((size <= 0) || !deStr){
        return;
    }

    for(int i=0; i<size; i++){
        destination[i] = source[i] ^ KEY;
    }

    deStr->clear();
    for(int k=0; k<size; k++){
        deStr->append(destination[k]);
    }

    return;
}


void setup_device_client::on_btn_passwordSet_clicked(){
    dlg_messagebox msg;
    PasswordEdit dlg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

    dlg.setLevel(showLevel);

    if(dlg.exec()){
        CLIENT_INFO info = clientMap[showLevel];

        info.password = dlg.pw_2nd;;

        clientMap.insert(showLevel, info);

        writeToServer();

        msg.msgInfo(MSG_INFORM, "SAVE", "Password setting complete!!");
        msg.exec();
    }
    else return;
}


void setup_device_client::readFromServer(const bool &isLogin){
    if(isLogin){
        UserParamter param;
        ParamTree* clients;
        bool isNum;

        if((clients = param.getParamTree(DEF_UP_PATH_CLIENT)) != NULL){
            foreach(ParamTree* client, clients->getChildren()){
                QMap<QString, QString> datas = client->getDatas();
                QString data;
                CLIENT_INFO info;
                QString pass[2];

                if((data = datas[DEF_INFO_STR_LEVEL]) == ""){
                    break;
                }
                else{
                    int levelData = data.toInt(&isNum, 16);

                    if(isNum){
                        info.level = (LOGIN_LEVEL)levelData;
                    }
                    else{
                        break;
                    }
                }

                if((pass[0] = datas[DEF_INFO_STR_PASS]) == ""){
                    info.password = defaultMap[info.level].password;
                }
                else{
                    Decrypt(pass[0], &pass[1]);
                    info.password = pass[1];
                }

                if((data = datas[DEF_INFO_STR_CONTENT]) == ""){
                    info.showContents = defaultMap[info.level].showContents;
                }
                else{
                    unsigned int flag = data.toUInt(&isNum, 16);

                    if(isNum){
                        info.showContents = flag;
                    }
                    else{
                        info.showContents = defaultMap[info.level].showContents;
                    }
                }

                clientMap.insert(info.level, info);
            }
        }

        foreach(LOGIN_LEVEL key, defaultMap.keys()){
            if(!clientMap.contains(key)){
                clientMap.insert(key, defaultMap[key]);
            }
        }

        onLevelChange(curLevel);

        dataLoad();
    }
}


bool setup_device_client::writeToServer(){

    UserParamter param;
    ParamTree* userTree;

    if((userTree = param.getParamTree(DEF_UP_USERPARAM)) != NULL){
        ParamTree* clientTree;

        if((clientTree = param.getParamTree(DEF_UP_PATH_CLIENT)) != NULL){
            clientTree->clear();
        }
        else{
            clientTree = userTree->appendChild(DEF_UP_CLIENT "s");
        }

        foreach(LOGIN_LEVEL level, clientMap.keys()){
            CLIENT_INFO info = clientMap[level];
            QMap<QString, QString> clientDatas;
            QString passWord;

            Encrypt(info.password, &passWord);

            clientDatas.insert(DEF_INFO_STR_LEVEL, QString::number((int)info.level));
            clientDatas.insert(DEF_INFO_STR_PASS, passWord);
            clientDatas.insert(DEF_INFO_STR_CONTENT,
                                        QString::number(info.showContents, 16));

            ParamTree* clientParam = new ParamTree(DEF_UP_CLIENT);
            clientParam->setDatas(clientDatas);

            clientTree->appendChild(clientParam);
        }
    }
    else{
        return false;
    }


    return param.writeUserParam();
}

bool setup_device_client::ckPassword(LOGIN_LEVEL level, QString pwd){
    switch(level){
        case DEVELOPER:
            return pwd == DEF_PWD_DEVELOPER;

        default:
            return pwd == clientMap[level].password;
    }
}

void setup_device_client::onLevelChange(const LOGIN_LEVEL &level){
    curLevel = level;

    switch(curLevel){
        case DEVELOPER:
            emit autorityChanged(DEF_AUTHORITY_ALL);
            break;

        default:
            emit autorityChanged(clientMap[curLevel].showContents);
            break;
    }
}

LOGIN_LEVEL setup_device_client::getCurLevel(){
    return curLevel;
}

