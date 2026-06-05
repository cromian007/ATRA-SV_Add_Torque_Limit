#include "setup_sysio_manager.h"
#include "ui_setup_sysio_manager.h"

setup_sysio_manager* setup_sysio_manager::instance = NULL;

setup_sysio_manager* setup_sysio_manager::getInstance(){

    if(instance == NULL){
        instance = new setup_sysio_manager();
    }

    return instance;
}

setup_sysio_manager::setup_sysio_manager(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::setup_sysio_manager),
    system(SystemStatus::getInstance()){

    ui->setupUi(this);

    initTable();

    connect(ui->btn_init,SIGNAL(clicked()), this, SLOT(onHandleButton()));
    connect(ui->btn_edit,SIGNAL(clicked()), this, SLOT(onHandleButton()));
    connect(ui->btn_save,SIGNAL(clicked()), this, SLOT(onHandleButton()));

    connect(this,SIGNAL(systemIoChanged(QMap<SYSTEM_IO,IO_info>)),
            system,SLOT(resetSystemIo(QMap<SYSTEM_IO,IO_info>)));

    connect(system, SIGNAL(robotConfigLoaded(bool)),
            this, SLOT(readData(bool)));
    connect(this, SIGNAL(resetList(bool)),
                this, SLOT(readData(bool)));
}

setup_sysio_manager::~setup_sysio_manager()
{
    delete ui;
}

void setup_sysio_manager::initTable(){

    QTableWidget* table = ui->tableWidget;
    IO_info info;

    columnLabel.clear();
    columnLabel.append("IN/OUT");
    columnLabel.append("PORT");
    columnLabel.append("NAME");

    info.id = IN_EMS_STATUS;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_EMS_STATUS;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_EXT_EMS_STATUS;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_EXT_EMS_STATUS;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_DOOR_CLOSE;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_DOOR_CLOSE;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_MAUNAL;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_MANUAL;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_REMOTE;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_REMOTE;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_GRIP;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_GRIP;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_MC_STATUS;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_MC_STATUS;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_EMSMAIN;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_EMSMAIN;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = IN_EMSHOST;
    info.isInput = true;
    info.port = 0;
    info.name = SYSTEM_IO_INPUT_EMSHOST;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_SERVOON;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_SERVOON;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_HOME;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_HOME;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_RUN;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_RUN;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_ERROR;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_ERROR;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_AUTO;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_AUTO;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_EMERGENCY;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_EMERGENCY;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_RESET;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_RESET;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_LED_SERVOON;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_SERVOON_LED;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_LED_HOME;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_HOME_LED;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_LED_RUN;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_RUN_LED;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_LED_ERROR;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_ERROR_LED;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_LED_AUTO;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_AUTO_LED;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    info.id = OUT_LED_EMERGENCY;
    info.isInput = false;
    info.port = 0;
    info.name = SYSTEM_IO_OUTPUT_EMERGENCY_LED;
    systemIoExt.insert(info.id,info);
    itemLst.append(structToItemList(info));

    table->clear();
    table->verticalHeader()->setVisible(false);
    table->setColumnCount(columnLabel.size());
    table->setRowCount(itemLst.size());
    table->setHorizontalHeaderLabels(columnLabel);

#if (QT_VERSION < 0x050000)
        table->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setResizeMode(QHeaderView::ResizeToContents);
#else
        table->horizontalHeader()->
                    setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
#endif

    for(int i=0; i<itemLst.size(); i++){
        for(int j=0; j<columnLabel.size(); j++){
            table->setItem(i,j,itemLst[i][j+1]);
        }
    }
}

void setup_sysio_manager::readData(const bool &isLoad){

    if(isLoad){

        QStringList robotNames = system->getRobotConf()[DEF_CONF_ROBOTNAME];

        if(robotNames.size() > 0){
            robotName = robotNames[0];
        }
        else{
            return;
        }

        UserParamter param;
        ParamTree* viewMembers = param.getParamTree(tr(DEF_UP_PATH_SYS_IO).arg(robotName));

        IO_info info;

        if(viewMembers != NULL){
            itemLst.clear();
            systemIoExt.clear();

            foreach(ParamTree* viewMember, viewMembers->getChildren()){
                QMap<QString, QString> datas = viewMember->getDatas();

                info.id = (SYSTEM_IO)datas[DEF_VIEWDIO_STR_ID].toInt();
                info.isInput = (datas[DEF_VIEWDIO_STR_INOUT].toInt() == 1);
                info.port = datas[DEF_VIEWDIO_STR_PORT].toInt();
                info.name = datas[DEF_VIEWDIO_STR_NAME];

                itemLst.append(structToItemList(info));
                systemIoExt.insert(info.id,info);
            }
        }
        else{
            return;
        }

        drawTable();
        updateData();
    }
}

QList<QTableWidgetItem*> setup_sysio_manager::structToItemList(IO_info data){

    QList<QTableWidgetItem*> reData;

    reData.append(new QTableWidgetItem(QString::number((int)data.id)));
    reData.append(new QTableWidgetItem(data.isInput ? "IN" : "OUT"));
    reData.append(new QTableWidgetItem(QString::number(data.port)));
    reData.append(new QTableWidgetItem(data.name));

    foreach(QTableWidgetItem* item, reData) {
        item->setTextAlignment(Qt::AlignCenter);
    }

    return reData;
}

void setup_sysio_manager::drawTable(){

    QTableWidget* table = ui->tableWidget;

    //2024_10_17_shha
    //2025_03_31_shha 해당 구문 segmentation fault 발생으로 주석 처리함
    //table->setRowCount(0);//모든 행 삭제, 헤더 유지


    table->setColumnCount(columnLabel.size());
    table->setRowCount(itemLst.size());

    for(int i=0; i<itemLst.size(); i++)
    {
        for(int j=0; j<columnLabel.size(); j++)
        {
            table->setItem(i,j,itemLst[i][j+1]);
        }
    }

    table->show();
}

void setup_sysio_manager::updateData(){
    emit systemIoChanged(systemIoExt);
}

bool setup_sysio_manager::writeData(){

    UserParamter param;
    ParamTree* userTree = param.getParamTree(DEF_UP_USERPARAM);

    if(userTree != NULL){
        ParamTree* robotTree = param.getParamTree(tr(DEF_UP_PATH_ROBOTNAME)
                                                  .arg(robotName));
        if(robotTree == NULL){
            robotTree = userTree->appendChild(tr("RBT_%1").arg(robotName));
        }

        ParamTree* sysIoTree = param.getParamTree(tr(DEF_UP_PATH_SYS_IO)
                                                  .arg(robotName));

        if(sysIoTree == NULL){
            sysIoTree = robotTree->appendChild(DEF_UP_IO_SYSIO"s");
        }
        else{
            sysIoTree->clear();
        }

        for(int i=0; i<itemLst.size(); i++){
            ParamTree* sysioInfoParam = new ParamTree(DEF_UP_IO_SYSIO);
            QMap<QString, QString> sysIoInfoDatas;

            sysIoInfoDatas.insert(DEF_VIEWDIO_STR_ID,QString::number((int)(systemIoExt[(SYSTEM_IO)i].id)));
            sysIoInfoDatas.insert(DEF_VIEWDIO_STR_INOUT,systemIoExt[(SYSTEM_IO)i].isInput ? "1" : "0");
            sysIoInfoDatas.insert(DEF_VIEWDIO_STR_PORT,QString::number(systemIoExt[(SYSTEM_IO)i].port));
            sysIoInfoDatas.insert(DEF_VIEWDIO_STR_NAME,systemIoExt[(SYSTEM_IO)i].name);

            sysioInfoParam->setDatas(sysIoInfoDatas);
            sysIoTree->appendChild(sysioInfoParam);
        }
    }
    else{
        return false;
    }

    return param.writeUserParam();
}

void setup_sysio_manager::onHandleButton(){

    QTableWidget* table = ui->tableWidget;
    int index = table->currentRow();
    dlg_messagebox msg;

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == ui->btn_init){        
        msg.msgInfo(MSG_QUESTION,"initialization","Do you want to initializing?");

        if(msg.exec() == dlg_messagebox::Accepted){
            readData(true);
        }
        else{
            return;
        }
    }
    else if(btn == ui->btn_edit)
    {

        dlg_number keyPad;

        if(index > -1)
        {
            if(keyPad.exec() == QDialog::Accepted)
            {
                QTableWidgetItem* item = new QTableWidgetItem(QString::number((int)keyPad.getFValue()));
                item->setTextAlignment(Qt::AlignCenter);
                itemLst[index][2] = item;
                systemIoExt[(SYSTEM_IO)index].port = (int)keyPad.getFValue();                
                drawTable();
            }
        }
    }
    else if(btn == ui->btn_save){

        msg.msgInfo(MSG_QUESTION,"save","Do you want to save?");

        if(msg.exec() == dlg_messagebox::Accepted){
            emit resetList(writeData());

            msg.msgInfo(MSG_INFORM, "complete", "Save Complete!");
            msg.exec();
        }
        else{
            return;
        }
    }
}
