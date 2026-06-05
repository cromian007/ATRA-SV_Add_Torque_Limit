#include <stdio.h>
#include <QDebug>
#include <QHeaderView>

#include "servoparatable.h"
#include "motordriver.h"
#include "formsubmenu.h"
#include "dlg_number.h"

ServoParaTable::ServoParaTable(QWidget *parent) : QWidget(parent),
            system(SystemStatus::getInstance()),
            paramTab(new QTabWidget(this)){
    if(FormSubMenu* uperWidget = qobject_cast<FormSubMenu*>(parent)){
        setGeometry(0, 0, uperWidget->widgetFrame->width(),
                        uperWidget->widgetFrame->height());
    }
    else{
        setGeometry(0, 0, 620, 315);
    }

    initWidget();

    connect(system, SIGNAL(loginChanged(bool)), this, SLOT(updateTabs(bool)));
    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(getMotorId(bool)));
}

void ServoParaTable::appendPbt(QString name, const char* slot){
    QPushButton* pbt = new QPushButton(name, this);

    connect(pbt, SIGNAL(clicked()), this, slot);

    pbts.insert(name, pbt);
}

void ServoParaTable::initWidget(){
    int tabWidth = width() - 75;
    int gap = 15;
    int btnHeight = 80;

    appendPbt(DEF_BTN_READ, SLOT(updateParams()));
    appendPbt(DEF_BTN_SET, SLOT(setParams()));
    appendPbt(DEF_BTN_SAVE, SLOT(saveParams()));

#if 1
    tabWidth = width() - 20;
    gap = 10;
    btnHeight = 40;
    int numBtn = pbts.size();
    int btnWidth = (width() - (gap * (numBtn + 1))) / numBtn;
    int btnX = gap;
    int btnY = 390;

    paramTab->setGeometry(gap, gap, tabWidth, height() - 70);

    pbts[DEF_BTN_READ]->setGeometry(btnX, btnY, btnWidth, btnHeight);
    btnX = btnX + btnWidth + gap;
    pbts[DEF_BTN_SET]->setGeometry(btnX, btnY, btnWidth, btnHeight);
    btnX = btnX + btnWidth + gap;
    pbts[DEF_BTN_SAVE]->setGeometry(btnX, btnY, btnWidth, btnHeight);
#else
    paramTab->setGeometry(0, 0, tabWidth, height());

    pbts[DEF_BTN_READ]->setGeometry(tabWidth + gap,
                     height() - gap - btnHeight,
                     width() - (tabWidth + (2 * gap)),
                     btnHeight);
#endif
}

QTableWidget *ServoParaTable::genTable(){
    QTableWidget* table = new QTableWidget(this);
    QStringList columnNames;
    MotorDriver* driver = MotorDriver::getInstance();

    columnNames.append("Index");
    columnNames.append("Name");
    columnNames.append("Units");
    columnNames.append("Range");
    columnNames.append("Value");

    table->setGeometry(0, 0, paramTab->width(), paramTab->height());
    table->setColumnCount(columnNames.size());
    table->setHorizontalHeaderLabels(columnNames);


    QList<STRUCT_PANA> servoParams = driver->getServoParamList();

    table->setRowCount(servoParams.size());

    int row = 0;
    foreach(STRUCT_PANA pana, servoParams){
        QTableWidgetItem* item = new QTableWidgetItem(
                QString::number(pana.index, 16) +
                QString::number(pana.subIndex, 16).rightJustified(2, '0'));
        item->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 0, item);

        item = new QTableWidgetItem(pana.name);
        item->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 1, item);

        item = new QTableWidgetItem(driver->unitToString(pana.unit));
        item->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 2, item);

        item = new QTableWidgetItem(tr("%1 ~ %2").arg(pana.lRange)
                                    .arg(pana.uRange));
        item->setTextAlignment(Qt::AlignCenter);
        table->setItem(row, 3, item);

        row++;
    }

    table->resizeColumnToContents(0);
    table->setColumnWidth(1, 175);
    table->resizeRowsToContents();

    connect(table, SIGNAL(itemChanged(QTableWidgetItem*)),
            this, SLOT(onItemChanged(QTableWidgetItem*)));
    connect(table, SIGNAL(itemDoubleClicked(QTableWidgetItem*)),
            this, SLOT(onItemDoubleClicked(QTableWidgetItem*)));

    return table;
}

void ServoParaTable::updateTabs(const bool &isLogin){
    if(isLogin){
        int axisNo = system->getNumAxis();

        for(int i=1; i<=axisNo; i++){
            paramTab->addTab(genTable(), tr("Motor_%1").arg(i));
        }
    }
}

void ServoParaTable::updateParams(){
    if(system->isLogin()){
        if(QTableWidget* table = qobject_cast<QTableWidget*>(
                                    paramTab->currentWidget())){
            int motorId = paramTab->currentIndex();
            MotorDriver* driver = MotorDriver::getInstance();
            QList<STRUCT_PANA> params = driver->getServoParamList();
            int numParams = params.size();
            int numDatas = 10;
            unsigned long datas[numDatas];
            QList<unsigned long> results;
            QList<int>failList;

            for(int i=0; i<numParams; i++){
                int arg = driver->getSdoFlag(params[i]);
                int crErr = nrobo->getSDO(motorId, &arg, 1, datas);

                if(crErr != CN_ERR_NONE){
                    //qDebug() << crErr << motorId << arg << datas[0];
                    failList.append(i);
                }
                else{
                    results.append(datas[0]);
                }
            }

            QStringList paramDatas;
            int row = 0;
            foreach(unsigned long result, results){
                QString data;

                while(failList.contains(row)){
                    row++;
                    paramDatas.append("None");
                }

                switch(params[row++].dataType){
                    case TYPE_I16:
                        data = tr("%1").arg((__int16_t)result);
                        break;

                    case TYPE_U16:
                        data = tr("%1").arg((__uint16_t)result);
                        break;

                    case TYPE_I32:
                        data = tr("%1").arg((__int32_t)result);
                        break;

                    default:
                        break;
                }

                paramDatas.append(data);
            }

            paramMap.insert(motorId, paramDatas);

            row = 0;
            foreach(QString data, paramDatas){
                QTableWidgetItem* item = new QTableWidgetItem(data);
                item->setTextAlignment(Qt::AlignCenter);
                table->setItem(row++, 4, item);
            }
        }
    }
}

void ServoParaTable::onItemChanged(QTableWidgetItem* item){
    QStringList paramDatas = paramMap[paramTab->currentIndex()];
    int dataSize = paramDatas.size();
    int rowNo = item->row();

    if(rowNo < dataSize){
        bool isNum;

        item->text().toInt(&isNum);

        if(!isNum){
            item->setText(paramDatas[rowNo]);
        }
    }
    else{
        item->setText("");
    }

    item->setText(item->text().trimmed());
}

QMap<int, QString> ServoParaTable::getChangedParams(){
    QMap<int, QString> changedParams;

    if(QTableWidget* table = qobject_cast<QTableWidget*>(
                                    paramTab->currentWidget())){
        int numRow = table->rowCount();
        int tabIndex = paramTab->currentIndex();
        QStringList paramDatas = paramMap[tabIndex];
        int dataSize = paramDatas.size();

        if(dataSize < numRow){
            numRow = dataSize;
        }

        for(int row=0; row<numRow; row++){
            QString itemText = table->item(row, 4)->text();

            if(itemText != paramDatas[row]){
                changedParams.insert(row, itemText);
            }
        }
    }

    return changedParams;
}

QString ServoParaTable::getIndexString(int rowNo){
    QString indexStr;

    if(QTableWidget* table = qobject_cast<QTableWidget*>(
                                            paramTab->currentWidget())){
        if(table->rowCount() > rowNo){
            indexStr = table->item(rowNo, 0)->text();
        }
    }

    return indexStr;
}

void ServoParaTable::setParams(){
    if(system->isLock()){
        if(paramTab->currentIndex() < motorIdList.size()){
            //int motorId = motorIdList[paramTab->currentIndex()];
            MotorDriver* driver = MotorDriver::getInstance();
            QList<STRUCT_PANA> servoParams = driver->getServoParamList();
            QMap<int, QString> changedParams = getChangedParams();
            int numChanged = changedParams.size();
            int args[numChanged];
            unsigned long datas[numChanged];
            int argIndex = 0;

            foreach(int row, changedParams.keys()){
                STRUCT_PANA paramStruct;

                if(driver->findByIndex(getIndexString(row), servoParams, paramStruct)){
                    args[argIndex] = driver->getSdoFlag(paramStruct);
                    datas[argIndex++] = driver->StringDataToULong(changedParams[row],
                                                                paramStruct);
                }
            }

            //qDebug() << nrobo->setSDO(motorId, args, argIndex, datas);
        }
    }
}

void ServoParaTable::saveParams(){
    if(system->isLock()){
        if(paramTab->currentIndex() < motorIdList.size()){
            //int motorId = motorIdList[paramTab->currentIndex()];
            //int arg = 0x10100120;
            //unsigned long data = 0x65766173;

            //qDebug() << nrobo->setSDO(motorId, &arg, 1, &data);
        }
    }
}

void ServoParaTable::onItemDoubleClicked(QTableWidgetItem *item){
    if(item->column() == 4){
        dlg_number numInput;

        if(numInput.exec() == dlg_number::Accepted){
            item->setText(QString::number((int)numInput.getFValue()));
        }
    }
}

void ServoParaTable::getMotorId(const bool &isConf){
    if(isConf){
        QStringList devices = system->getRobotConf()["ECAT_DEVICE"];
        int deviceSize = devices.size();

        motorIdList.clear();

        for(int i=0; i<deviceSize; i++){
            if(devices[i].startsWith("PANASONIC_")){
                motorIdList.append(i);
            }
        }
    }
}

