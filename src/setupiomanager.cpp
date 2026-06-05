#include <QTableWidget>
#include <QPushButton>
#include <QTableView>
#include <QDebug>

#include "setupiomanager.h"
#include "ui_setupiomanager.h"
#include "userparamter.h"
#include "dlg_keyboard.h"
#include "dlg_number.h"
#include "mainwindow.h"
#include "dlg_messagebox.h"
#include "dlg_iomanager.h"


SetupIOManager* SetupIOManager::instance = NULL;

SetupIOManager* SetupIOManager::getInstance(){
    if(instance == NULL){
        instance = new SetupIOManager();
    }
    return instance;
}

SetupIOManager::SetupIOManager(QWidget *parent) : QWidget(parent),
        ui(new Ui::SetupIOManager),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    initTable();

    connect(this, SIGNAL(resetList(bool)),
                this, SLOT(updateList(bool)));

    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(updateList(bool)));

    foreach(QObject* element, this->children()){
        if(QPushButton* btn = qobject_cast<QPushButton*>(element)){
            connect(btn, SIGNAL(clicked()), this, SLOT(handleButton()));
        }
    }
}

SetupIOManager::~SetupIOManager(){
    delete ui;
}

void SetupIOManager::initTable(){
        QTableWidget* table = ui->tableWidget;
        QStringList columnNames;

        columnNames.append(tr("I/O"));
        columnNames.append(tr("Port"));
        columnNames.append(tr("Name"));
        columnNames.append(tr("Contact"));
        columnNames.append(tr("Category"));
        columnNames.append(tr("Main Name"));
        columnNames.append(tr("Main View"));

        table->clear();
        table->verticalHeader()->setVisible(false);
        table->setColumnCount(columnNames.size());
        table->setRowCount(0);
        table->setHorizontalHeaderLabels(columnNames);

#if (QT_VERSION < 0x050000)
        table->horizontalHeader()->setResizeMode(QHeaderView::Interactive);
        table->verticalHeader()->setResizeMode(QHeaderView::ResizeToContents);
#else
        table->horizontalHeader()->
                    setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
#endif
}


QList<QTableWidgetItem*> SetupIOManager::structToItemList(DIO viewIO){
    QList<QTableWidgetItem*> retVal;
    QString cate;

    switch (viewIO.ctgry) {
        case ROBOT:
            cate = "ROBOT";
            break;

        case SYSTEM:
            cate = "SYSTEM";
            break;

        case EXTERNAL:
            cate = "EXT";
            break;

        default:
            cate = "ROBOT";
    }

    retVal.append(new QTableWidgetItem(viewIO.isInput ? "IN" : "OUT"));
    retVal.append(new QTableWidgetItem(QString::number(viewIO.port)));
    retVal.append(new QTableWidgetItem(viewIO.name));
    retVal.append(new QTableWidgetItem(viewIO.isAcon ? "A" : "B"));
    retVal.append(new QTableWidgetItem(cate));
    retVal.append(new QTableWidgetItem(viewIO.mainName));
    retVal.append(new QTableWidgetItem(viewIO.isView ? "ON" : "OFF"));

    foreach(QTableWidgetItem* item, retVal) {
        item->setTextAlignment(Qt::AlignCenter);
    }

    return retVal;
}

void SetupIOManager::updateList(const bool &isLoad){
    if(isLoad){
        QStringList robotNames = system->getRobotConf()[DEF_CONF_ROBOTNAME];

        if(robotNames.size() > 0){
            robotName = robotNames[0];
        }
        else{
            return;
        }

        UserParamter param;
        ParamTree* viewMembers = param.getParamTree(tr(DEF_UP_PATH_IO_INFO)
                                                            .arg(robotName));
        if(viewMembers != NULL){
            dioItems.clear();

            foreach(ParamTree* viewMember, viewMembers->getChildren()){
                QMap<QString, QString> datas = viewMember->getDatas();
                DIO viewIO;

                viewIO.isInput = (datas[DEF_VIEWDIO_STR_INOUT].toInt() == 1);
                viewIO.port = datas[DEF_VIEWDIO_STR_PORT].toInt();
                viewIO.name = datas[DEF_VIEWDIO_STR_NAME];
                viewIO.isAcon = (datas[DEF_VIEWDIO_STR_CONTACT].toInt() == 1);
                viewIO.ctgry = (IO_CATEGORY)(datas[DEF_VIEWDIO_STR_CATEGORY].toInt());
                viewIO.mainName = datas[DEF_VIEWDIO_STR_MAINNAME];
                viewIO.isView = (datas[DEF_VIEWDIO_STR_MAINVEIW].toInt() == 1);

                dioItems.insert(viewIO, structToItemList(viewIO));
            }
        }
        else{
            return;
        }

        QTableWidget* table = ui->tableWidget;

        //2024_10_17_shha
        table->setRowCount(0);

        table->setRowCount(dioItems.size());
        int columnSize = table->columnCount();

        QList<DIO> dIOList = dioItems.keys();

        foreach(DIO viewDIO, dIOList){
            int i = dIOList.indexOf(viewDIO);

            for(int j=0; j<columnSize; j++)
            {
                table->setItem(i, j, dioItems[viewDIO][j]);
            }
        }

        table->show();
    }
}

void SetupIOManager::handleButton(){
    dlg_messagebox msg;
    QTableWidget* table = ui->tableWidget;
    int index = table->currentRow();
    DIO viewIO;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

    if(QPushButton *btn = qobject_cast<QPushButton *>(sender())){
        if(btn == ui->btn_add){
            dlg_iomanager dlg;
            dlg.move(MainWindow::getInstance()->
                     mapToGlobal(QPoint(380,35)));

            if(index > -1){
                viewIO = dioItems.keys().at(index);
                dlg.setting(viewIO);
            }

            if(dlg.exec() == QDialog::Accepted){
                DIO io = dlg.getSetIO();

                dioItems.remove(io);
                dioItems.insert(io, structToItemList(io));

                emit resetList(writeToUserParam());

                msg.msgInfo(MSG_INFORM, "SAVE", "Add Complete!");
                msg.exec();
            }
        }

        if(btn == ui->btn_delete){
            if(index > -1){
                ioDelete(dioItems.keys().at(index));
            }
            else{
                msg.msgInfo(MSG_FORBID, "critical", "Item is not Selected..");
                msg.exec();
                return;
            }
        }
    }
}

bool SetupIOManager::ioDelete(DIO curInfo){
    dlg_messagebox msg;

    if(dioItems.remove(curInfo) != 1){
        msg.msgInfo(MSG_FORBID, "Error", "This information not exist!!");
        msg.exec();
        return false;
    }

    emit resetList(writeToUserParam());

    msg.msgInfo(MSG_INFORM, "complete", "Delete Complete!");
    msg.exec();
    return true;
}

bool SetupIOManager::writeToUserParam(){
    UserParamter param;
    ParamTree* userTree = param.getParamTree(DEF_UP_USERPARAM);

    if(userTree != NULL){
        ParamTree* robotTree = param.getParamTree(tr(DEF_UP_PATH_ROBOTNAME)
                                                            .arg(robotName));

        if(robotTree == NULL){
            robotTree = userTree->appendChild(robotName);
        }

        ParamTree* ioInfoTree = param.getParamTree(tr(DEF_UP_PATH_IO_INFO)
                                                            .arg(robotName));

        if(ioInfoTree == NULL){
            ioInfoTree = robotTree->appendChild(DEF_UP_IO_INFO"s");
        }
        else{
            ioInfoTree->clear();
        }

        foreach(DIO viewIO, dioItems.keys()) {
            ParamTree* ioInfoParam = new ParamTree(DEF_UP_IO_INFO);
            QMap<QString, QString> infoDIODatas;

            infoDIODatas.insert(DEF_VIEWDIO_STR_INOUT, viewIO.isInput ? "1" : "0");
            infoDIODatas.insert(DEF_VIEWDIO_STR_PORT, QString::number(viewIO.port));
            infoDIODatas.insert(DEF_VIEWDIO_STR_NAME, viewIO.name);
            infoDIODatas.insert(DEF_VIEWDIO_STR_CONTACT, viewIO.isAcon ? "1" : "0");
            infoDIODatas.insert(DEF_VIEWDIO_STR_CATEGORY,
                                                QString::number((int)viewIO.ctgry));
            infoDIODatas.insert(DEF_VIEWDIO_STR_MAINNAME, viewIO.mainName);
            infoDIODatas.insert(DEF_VIEWDIO_STR_MAINVEIW, viewIO.isView ? "1" : "0");

            ioInfoParam->setDatas(infoDIODatas);

            ioInfoTree->appendChild(ioInfoParam);
        }
    }
    else{
        return false;
    }

    return param.writeUserParam();
}


