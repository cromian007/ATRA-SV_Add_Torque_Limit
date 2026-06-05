#include "comm_host_tcpip.h"
#include "ui_comm_host_tcpip.h"

comm_host_tcpip* comm_host_tcpip::instance = NULL;

comm_host_tcpip* comm_host_tcpip::getInstance(){
    if(instance == NULL){
        instance = new comm_host_tcpip();
    }
    return instance;
}

comm_host_tcpip::comm_host_tcpip(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::comm_host_tcpip){

    ui->setupUi(this);

    curIP = "0.0.0.0";
    curMask = "0.0.0.0";
    curPort = 0;
    curType = COMM_NONE;
    watchdog = -1;
    server = NULL;

    initWidgets();
    getParams();

    setIp(curIP, curMask);
    getCurIp();

    updateView();

    switch(curType){
        case COMM_VER_01:
            server = new comm_version_01(this);

            break;
        default:
            break;
    }

    qRegisterMetaType<LOG_TYPE>("LOG_TYPE");

    if(server != NULL){
        server->setWatchdogTime(watchdog);
        server->startListen(curPort);
        connect(server, SIGNAL(writeLog(QString, LOG_TYPE)),comm_log::getInstance(), SLOT(onWriteLog(QString, LOG_TYPE)));
    }
}

comm_host_tcpip::~comm_host_tcpip(){
    delete ui;
}

void comm_host_tcpip::addEvent(QLineEdit** line){

    addClickable(line);
    (*line)->setAlignment(Qt::AlignCenter);

    connect(*line, SIGNAL(clicked()), this, SLOT(onLableClicked()));
}

void comm_host_tcpip::initWidgets(){

    addEvent(&ui->lineEdit_ip);
    addEvent(&ui->lineEdit_ip_2);
    addEvent(&ui->lineEdit_ip_3);
    addEvent(&ui->lineEdit_ip_4);

    addEvent(&ui->lineEdit_mask);
    addEvent(&ui->lineEdit_mask_2);
    addEvent(&ui->lineEdit_mask_3);
    addEvent(&ui->lineEdit_mask_4);

    addEvent(&ui->lineEdit_port);
    addEvent(&ui->lineEdit_watchdog);

    ui->comboBox->addItem("None");
    ui->comboBox->addItem("Version_01");
    //ui->comboBox->addItem("Version_02");

    connect(ui->pb_save, SIGNAL(clicked(bool)), this, SLOT(onSaveButton()));
}

void comm_host_tcpip::getParams(){

    UserParamter param;
    QProcess bash;
    ParamTree* userTree = param.getParamTree(DEF_UP_USERPARAM);

    if(userTree != NULL){
        ParamTree* commHost = param.getParamTree(DEF_UP_PATH_COMMHOST);

        if(commHost == NULL){
            commHost = userTree->appendChild(DEF_UP_COMM_HOST "s");
        }

        ParamTree* tcpTree = param.getParamTree(DEF_UP_PATH_TCP);

        if(tcpTree == NULL){
            tcpTree = commHost->appendChild("tcp");
        }

        QMap<QString, QString> tcpDatas = tcpTree->getDatas();
        bool isUpdate = false;

        if(tcpDatas[DEF_TCP_DATA_IP] == ""){
            tcpDatas.insert(DEF_TCP_DATA_IP, "192.168.1.207");
            isUpdate = true;
        }

        if(tcpDatas[DEF_TCP_DATA_PORT] == ""){
            tcpDatas.insert(DEF_TCP_DATA_PORT, "9000");
            isUpdate = true;
        }

        if(tcpDatas[DEF_TCP_DATA_MASK] == ""){
            tcpDatas.insert(DEF_TCP_DATA_MASK, "255.255.255.0");
            isUpdate = true;
        }

        if(tcpDatas[DEF_TCP_DATA_TYPE] == ""){
            tcpDatas.insert(DEF_TCP_DATA_TYPE, "0");
            isUpdate = true;
        }

        if(tcpDatas[DEF_TCP_DATA_WATCHDOG] == ""){
            tcpDatas.insert(DEF_TCP_DATA_WATCHDOG, "-1");
            isUpdate = true;
        }

        if(isUpdate){
            tcpTree->setDatas(tcpDatas);
            param.writeUserParam();
            bash.start("sync");
            bash.waitForFinished(-1);
        }

        curIP = tcpDatas[DEF_TCP_DATA_IP];
        curMask = tcpDatas[DEF_TCP_DATA_MASK];
        curPort = tcpDatas[DEF_TCP_DATA_PORT].toInt();

        int iType = tcpDatas[DEF_TCP_DATA_TYPE].toInt();

        switch(iType){
            case COMM_VER_01:
                curType = static_cast<COMM_TYPE>(iType);
                break;

            default:
                curType = COMM_NONE;
                break;
        }

        watchdog = tcpDatas[DEF_TCP_DATA_WATCHDOG].toInt();
    }
}

void comm_host_tcpip::updateView(){

    QStringList ipSplit = curIP.split(".");
    QStringList maskSplit = curMask.split(".");

    if(ipSplit.size() > 3){
        ui->lineEdit_ip->setText(ipSplit[0]);
        ui->lineEdit_ip_2->setText(ipSplit[1]);
        ui->lineEdit_ip_3->setText(ipSplit[2]);
        ui->lineEdit_ip_4->setText(ipSplit[3]);
    }
    else{
        ui->lineEdit_ip->setText("-");
        ui->lineEdit_ip_2->setText("-");
        ui->lineEdit_ip_3->setText("-");
        ui->lineEdit_ip_4->setText("-");
    }

    if(maskSplit.size() > 3){
        ui->lineEdit_mask->setText(maskSplit[0]);
        ui->lineEdit_mask_2->setText(maskSplit[1]);
        ui->lineEdit_mask_3->setText(maskSplit[2]);
        ui->lineEdit_mask_4->setText(maskSplit[3]);
    }
    else{
        ui->lineEdit_mask->setText("-");
        ui->lineEdit_mask_2->setText("-");
        ui->lineEdit_mask_3->setText("-");
        ui->lineEdit_mask_4->setText("-");
    }

    ui->lineEdit_port->setText(QString::number(curPort));
    ui->comboBox->setCurrentIndex(curType);
    ui->lineEdit_watchdog->setText(QString::number(watchdog));
}

void comm_host_tcpip::onLableClicked(){

    QLineEdit* lineEdit = qobject_cast<QLineEdit*>(sender());

    if(lineEdit != 0){
        dlg_number numDlg(this);

        numDlg.autoPosition(lineEdit);

        if(numDlg.exec() == dlg_number::Accepted){
            lineEdit->setText(QString::number((int)numDlg.getFValue()));
        }
    }
}

void comm_host_tcpip::setIp(QString ip, QString mask){

    QProcess bash;

    bash.start(tr("ifconfig eth0 %1 netmask %2 up").arg(ip).arg(mask));
    bash.waitForFinished(-1);
}

void comm_host_tcpip::getCurIp(){

    QNetworkInterface eth1Ip = QNetworkInterface::interfaceFromName("eth0"); //????
    QList<QNetworkAddressEntry> entries = eth1Ip.addressEntries();

    if(!entries.empty()){
        QString ipStr = entries.first().ip().toString();
        QStringList ipSplit = ipStr.split(".");

        if(ipSplit.size() > 3){
            curIP = ipStr;
        }
    }
}

void comm_host_tcpip::onSaveButton(){

    QPushButton* pbSave = qobject_cast<QPushButton*>(sender());
    UserParamter param;
    dlg_messagebox msg;
    QProcess bash;
    ParamTree* userTree = param.getParamTree(DEF_UP_USERPARAM);

    if(userTree != NULL){
        ParamTree* commHost = param.getParamTree(DEF_UP_PATH_COMMHOST);

        if(commHost == NULL){
            commHost = userTree->appendChild(DEF_UP_COMM_HOST "s");
        }

        ParamTree* tcpTree = param.getParamTree(DEF_UP_PATH_TCP);

        if(tcpTree == NULL){
            tcpTree = commHost->appendChild("tcp");
        }

        QMap<QString, QString> tcpDatas = tcpTree->getDatas();

        if(pbSave == ui->pb_save){

            tcpDatas.insert(DEF_TCP_DATA_IP, tr("%1.%2.%3.%4")
                                    .arg(ui->lineEdit_ip->text())
                                    .arg(ui->lineEdit_ip_2->text())
                                    .arg(ui->lineEdit_ip_3->text())
                                    .arg(ui->lineEdit_ip_4->text()));

            tcpDatas.insert(DEF_TCP_DATA_MASK, tr("%1.%2.%3.%4")
                                    .arg(ui->lineEdit_mask->text())
                                    .arg(ui->lineEdit_mask_2->text())
                                    .arg(ui->lineEdit_mask_3->text())
                                    .arg(ui->lineEdit_mask_4->text()));

            tcpDatas.insert(DEF_TCP_DATA_PORT, ui->lineEdit_port->text());

            tcpDatas.insert(DEF_TCP_DATA_TYPE,
                       QString::number(ui->comboBox->currentIndex()));

            tcpDatas.insert(DEF_TCP_DATA_WATCHDOG, ui->lineEdit_watchdog->text());

            tcpTree->setDatas(tcpDatas);
            param.writeUserParam();

            msg.msgInfo(MSG_INFORM, "Setting Save", "Save completed");
            msg.exec();
        }

        msg.msgInfo(MSG_QUESTION, "Communication Host Setting", "You must System restart for new setting!\nContinue?");

        if(msg.exec() == dlg_messagebox::Rejected){
            return;
        }
        else{
            bash.start("sync");
            bash.waitForFinished(-1);
            bash.start("reboot");
            bash.waitForFinished(-1);
        }
    }
}

