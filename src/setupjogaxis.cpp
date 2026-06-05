#include <QDebug>
#include <QHeaderView>
#include <QMessageBox>

#include "setupjogaxis.h"
#include "userparamter.h"
#include "dlg_keyboard.h"
#include "dlg_number.h"

SetupJogAxis* SetupJogAxis::instance = NULL;

SetupJogAxis* SetupJogAxis::getInstance(){
    if(instance == NULL){
        instance = new SetupJogAxis();
    }

    return instance;
}

SetupJogAxis::SetupJogAxis(QWidget *parent) : QWidget(parent),
        system(SystemStatus::getInstance()){
    setGeometry(0, 0, 620, 315);

    initWindow();

    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(readParams(bool)));
}

void SetupJogAxis::initWindow(){
    int gap = 10;
    int editWidth = 100;
    int btnWidth = 60;
    int tabWidth = width() - (gap * 4) - editWidth - btnWidth;

    axisTab = new QTabWidget(this);

    axisTab->setGeometry(gap, gap, tabWidth, height() - (gap * 2));

    appendItems("ID", true);
    appendItems("NAME", false);
    appendItems("POSITION", true);
    appendItems("UNIT", false);

    appendTab(new QTableWidget(axisTab), "JOINT");
    appendTab(new QTableWidget(axisTab), "TRANS");

    appendPbt(new QPushButton("SET", this));
    appendPbt(new QPushButton("DELETE", this));

    int numPbt = pbtList.size();
    int btnHeight = ((height() - gap) / numPbt) - gap;

    for(int i=0; i<numPbt; i++){
        pbtList[i]->setGeometry(width() - gap - btnWidth,
                                gap + ((gap + btnHeight) * i),
                                btnWidth, btnHeight);
    }

    int numItems = items.size();
    int editHeight = ((height() - gap) / numItems) - gap;

    for(int i=0; i<numItems; i++){
        editSets[i].lable->setGeometry(tabWidth + (gap * 2),
                                gap + ((gap + editHeight) * i),
                                editWidth, editHeight / 2);
        editSets[i].edit->setGeometry(tabWidth + (gap * 2),
                                gap + (editHeight / 2) + ((gap + editHeight) * i),
                                editWidth, editHeight - (editHeight / 2));
    }
}

void SetupJogAxis::appendItems(QString itemName, bool isDataNum){
    JOGEDIT_SET editSet;

    editSet.lable = new QLabel(tr("%1 :").arg(itemName), this);
    editSet.edit = new ClickableLineEdit(this);
    editSet.edit->setFocusPolicy(Qt::NoFocus);
    editSet.edit->setAlignment(Qt::AlignCenter);
    editSet.edit->setText("-");

    connect(editSet.edit, SIGNAL(clicked()), this,
        isDataNum ? SLOT(onEditNumItem()) : SLOT(onEditTextItem()));

    editSets.append(editSet);

    items.append(itemName);
}

void SetupJogAxis::appendTab(QTableWidget *table, QString name){
    table->setColumnCount(items.size());
    table->setHorizontalHeaderLabels(items);
    table->verticalHeader()->setVisible(false);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);

    connect(table, SIGNAL(itemSelectionChanged()), this, SLOT(onItemSelect()));

    axisTab->addTab(table, name);

    tableList.append(table);
}

void SetupJogAxis::appendPbt(QPushButton *pbt){
    connect(pbt, SIGNAL(clicked(bool)), this, SLOT(onPushButton()));
    pbtList.append(pbt);
}

void SetupJogAxis::readParams(const bool &isLoad){

    if(isLoad){
        QStringList robotNames = system->getRobotConf()[DEF_CONF_ROBOTNAME];

        if(robotNames.size() > 0){
            robotName = robotNames[0];
        }
        else{
            return;
        }

        UserParamter param(this);
        ParamTree* userTree = param.getParamTree(DEF_UP_USERPARAM);
        char cartesian[6] = {'X', 'Y', 'Z', 'A', 'B', 'C'};

        numAxis[0] = system->getNumAxis();
        numAxis[1] = 0;

        if(userTree != NULL){

            ParamTree* robotTree = param.getParamTree(tr(DEF_UP_PATH_ROBOTNAME)
                                                                .arg(robotName));
            if(robotTree == NULL){
                robotTree = userTree->appendChild(robotName);
            }

            ParamTree* axisParams = param.getParamTree(tr(DEF_UP_PATH_AXISPARAM)
                                                       .arg(robotName));
            if(axisParams == NULL){
                axisParams = robotTree->appendChild(DEF_UP_AXISPARAM "s");
            }

            if(axisParams->getChildren().isEmpty())
            {

                QMap<QString, QString> datas;
                ParamTree* axisParam;

                if( (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)||
                    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P)||
                    (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)||
                    (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) ||
                    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT) ||
                    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)||(CURRENT_ROBOT == ROBOT_NO_ATRA_SC) )
                {

                    axisParam = new ParamTree(DEF_UP_AXISPARAM);
                    datas.clear();
                    datas.insert(DEF_AXIS_COORD, tr("%1").arg(CNR_TC_BASE));
                    datas.insert(DEF_AXIS_NAME, "X");
                    datas.insert(DEF_AXIS_ID, tr("%1").arg(1));
                    datas.insert(DEF_AXIS_POS, tr("%1").arg(2));
                    datas.insert(DEF_AXIS_UNIT, tr("%1").arg("mm"));
                    axisParam->setDatas(datas);
                    axisParams->appendChild(axisParam);

                    axisParam = new ParamTree(DEF_UP_AXISPARAM);
                    datas.clear();
                    datas.insert(DEF_AXIS_COORD, tr("%1").arg(CNR_TC_BASE));
                    datas.insert(DEF_AXIS_NAME, "Y");
                    datas.insert(DEF_AXIS_ID, tr("%1").arg(2));
                    datas.insert(DEF_AXIS_POS, tr("%1").arg(3));
                    datas.insert(DEF_AXIS_UNIT, tr("%1").arg("mm"));
                    axisParam->setDatas(datas);
                    axisParams->appendChild(axisParam);

                    axisParam = new ParamTree(DEF_UP_AXISPARAM);
                    datas.clear();
                    datas.insert(DEF_AXIS_COORD, tr("%1").arg(CNR_TC_BASE));
                    datas.insert(DEF_AXIS_NAME, "Z");
                    datas.insert(DEF_AXIS_ID, tr("%1").arg(3));
                    datas.insert(DEF_AXIS_POS, tr("%1").arg(1));
                    datas.insert(DEF_AXIS_UNIT, tr("%1").arg("mm"));
                    axisParam->setDatas(datas);
                    axisParams->appendChild(axisParam);

                    axisParam = new ParamTree(DEF_UP_AXISPARAM);
                    datas.clear();
                    datas.insert(DEF_AXIS_COORD, tr("%1").arg(CNR_TC_BASE));
                    datas.insert(DEF_AXIS_NAME, "T");
                    datas.insert(DEF_AXIS_ID, tr("%1").arg(6));
                    datas.insert(DEF_AXIS_POS, tr("%1").arg(4));
                    datas.insert(DEF_AXIS_UNIT, tr("%1").arg("deg"));
                    axisParam->setDatas(datas);
                    axisParams->appendChild(axisParam);
                }
                else
                {
                    for(int i=1; i<=6; i++)
                    {
                        axisParam = new ParamTree(DEF_UP_AXISPARAM);
                        datas.clear();
                        datas.insert(DEF_AXIS_COORD, tr("%1").arg(CNR_TC_BASE));
                        datas.insert(DEF_AXIS_NAME, tr("%1").arg(cartesian[i-1]));
                        datas.insert(DEF_AXIS_ID, tr("%1").arg(i));
                        datas.insert(DEF_AXIS_POS, tr("%1").arg(i));
                        datas.insert(DEF_AXIS_UNIT,
                                    tr("%1").arg((i <= 3) ? "mm" : "deg"));
                        axisParam->setDatas(datas);
                        axisParams->appendChild(axisParam);
                    }
                }
            }

            foreach(ParamTree* axisParam, axisParams->getChildren()){
                QMap<QString, QString> datas = axisParam->getDatas();
                AXIS_INFO axisInfo;

                axisInfo.coord = static_cast<CNR_TEACH_COORDINATE>(
                                        datas[DEF_AXIS_COORD].toInt());
                axisInfo.name = datas[DEF_AXIS_NAME];
                axisInfo.id = datas[DEF_AXIS_ID].toInt();
                axisInfo.pos = datas[DEF_AXIS_POS].toInt();
                axisInfo.unit = datas[DEF_AXIS_UNIT];

                if(axisInfo.coord == CNR_TC_JOINT){
                    axisMap[0].insert(axisInfo.id, axisInfo);
                }
                else{
                    numAxis[1]++;

                    axisMap[1].insert(axisInfo.id, axisInfo);
                }
            }

            for(int i=0; i<DEF_NUM_COORD; i++){
                if(axisMap[i].size() == 0){
                    QMap<QString, QStringList> robotConf = system->getRobotConf();
                    QStringList axisNames;
                    QStringList axisUnits;
                    QStringList vaEnable = robotConf[DEF_CONF_VAXIS_ENABLE];
                    QStringList axisTypes = robotConf[DEF_CONF_AXISTYPE];
                    QStringList virtualTypes = robotConf[DEF_CONF_VAXIS_TYPE];
                    int nameIndex = 0;

                    if(!vaEnable.isEmpty()){
                        if((vaEnable[0].toInt() > 0) || (i > 0)){
                            foreach(QString type, virtualTypes){
                                if(type == "T"){
                                    axisUnits.append("mm");
                                }
                                else{
                                    axisUnits.append("deg");
                                }
                            }
                        }
                        else{
                            foreach(QString type, axisTypes){
                                if(type == "T"){
                                    axisUnits.append("mm");
                                }
                                else{
                                    axisUnits.append("deg");
                                }
                            }
                        }
                    }

                    int unitSize = axisUnits.size();

                    switch(i){
                        case 0:
                            axisNames = robotConf[DEF_CONF_AXISNAMES];
                            break;

                        default:
                            axisNames = robotConf[DEF_CONF_TAXISNAMES];
                    }

                    for(int j=axisNames.size(); j<unitSize; j++){
                        axisUnits.append("deg");
                    }

                    foreach(QString name, axisNames){
                        AXIS_INFO axisInfo;

                        axisInfo.coord = (i == 0) ? CNR_TC_JOINT : CNR_TC_BASE;
                        axisInfo.name = name;
                        axisInfo.unit = axisUnits[nameIndex];
                        axisInfo.id = ++nameIndex;
                        axisInfo.pos = nameIndex;

                        axisMap[i].insert(axisInfo.id, axisInfo);
                    }
                }

                for(int j=axisMap[i].size()+1; j<=numAxis[i]; j++){
                    AXIS_INFO axisInfo;

                    axisInfo.coord = (i == 0) ? CNR_TC_JOINT : CNR_TC_BASE;
                    axisInfo.name = tr("A_%1").arg(j);
                    axisInfo.id = j;
                    axisInfo.pos = j;
                    axisInfo.unit = "deg";

                    axisMap[i].insert(axisInfo.id, axisInfo);
                }
            }

            updateDatas();
        }
    }
}

int SetupJogAxis::getNumAxis(int type){
    int retVal;

    switch(type){
        case 0:
        case 1:
            retVal = numAxis[type];
            break;

        default:
            retVal = 0;
    }

    return retVal;
}

QList<AXIS_INFO> SetupJogAxis::getAxisList(int type){
    QList<AXIS_INFO> retVal;

    switch(type){
        case 0:
        case 1:
            retVal = axisMap[type].values();
            break;

        default:    ;
    }

    return retVal;
}

void SetupJogAxis::updateDatas(){
    int tableIndex = 0;
    int rowIndex;
    QTableWidgetItem* item;

    foreach(QTableWidget* table, tableList){
        switch(tableIndex){
            case 0:
            case 1:
                table->setRowCount(axisMap[tableIndex].size());
                rowIndex = 0;

                foreach(AXIS_INFO info, axisMap[tableIndex].values()){
                    item = new QTableWidgetItem(QString::number(info.id));
                    item->setTextAlignment(Qt::AlignCenter);
                    table->setItem(rowIndex, 0, item);

                    item = new QTableWidgetItem(info.name);
                    item->setTextAlignment(Qt::AlignCenter);
                    table->setItem(rowIndex, 1, item);

                    item = new QTableWidgetItem(QString::number(info.pos));
                    item->setTextAlignment(Qt::AlignCenter);
                    table->setItem(rowIndex, 2, item);

                    item = new QTableWidgetItem(info.unit);
                    item->setTextAlignment(Qt::AlignCenter);
                    table->setItem(rowIndex++, 3, item);
                }

                tableIndex++;
                break;

            default:    ;
        }
    }

    emit axisUpdate();
}

void SetupJogAxis::onPushButton(){

    QPushButton* pbt = qobject_cast<QPushButton*>(sender());
    QList<QTableWidgetItem*> itemList;
    int coord = axisTab->currentIndex();
    AXIS_INFO axisInfo;

    if(pbt != 0){
        switch(pbtList.indexOf(pbt)){
            case 0:
                axisInfo.coord = static_cast<CNR_TEACH_COORDINATE>(coord);
                axisInfo.id = editSets[0].edit->text().toInt();
                axisInfo.name = editSets[1].edit->text();
                axisInfo.pos = editSets[2].edit->text().toInt();
                axisInfo.unit = editSets[3].edit->text();

                foreach(AXIS_INFO info, axisMap[coord].values()){
                    if(info.pos == axisInfo.pos){
                        info.pos = axisMap[coord].value(axisInfo.id).pos;

                        axisMap[coord].insert(info.id, info);
                        break;
                    }
                }

                if((axisInfo.id > 0) && (axisInfo.pos > 0)){
                    axisMap[coord].insert(axisInfo.id, axisInfo);
                }
                else{
                    QMessageBox::warning(this, tr("Illegal data"),
                                tr("Check your data"), QMessageBox::Ok);
                }
                break;

            case 1:
                itemList = tableList[coord]->selectedItems();

                if((itemList.size() == items.size()) && !itemList.isEmpty()){
                    axisMap[coord].remove(itemList[0]->text().toInt());
                }
                else{
                    QMessageBox::warning(this, tr("Item not selected"),
                                    tr("Select target item"), QMessageBox::Ok);
                }
                break;

            default:    ;
        }

        writeParams();
        updateDatas();
    }
}

void SetupJogAxis::onEditTextItem(){
    QLineEdit* edit = qobject_cast<QLineEdit*>(sender());

    if(edit != 0){
        dlg_keyboard keyboard(this);

        if(keyboard.exec() == QDialog::Accepted){
            edit->setText(keyboard.getSValue());
        }
    }
}

void SetupJogAxis::onEditNumItem(){
    QLineEdit* edit = qobject_cast<QLineEdit*>(sender());

    if(edit != 0){
        dlg_number keyboard(this);

        keyboard.autoPosition(edit);

        if(keyboard.exec() == QDialog::Accepted){
            int iValue = keyboard.getFValue();
            int min = 0;
            int max = axisMap[axisTab->currentIndex()].size();

            if(iValue < min){
                iValue = min;
            }

            if(iValue > max){
//                iValue = max;
            }

            edit->setText(QString::number(iValue));
        }
    }
}

void SetupJogAxis::onItemSelect(){
    QTableWidget* table = qobject_cast<QTableWidget*>(sender());

    if(table !=0){
        QList<QTableWidgetItem*> itemList = table->selectedItems();

        if(itemList.size() == items.size()){
            int i = 0;

            foreach(QTableWidgetItem* item, itemList){
                editSets[i++].edit->setText(item->text());
            }
        }
    }
}

void SetupJogAxis::writeParams(){

    UserParamter param(this);

    ParamTree* userTree = param.getParamTree(DEF_UP_USERPARAM);

    if(userTree == NULL){
        return;
    }

    ParamTree* robotTree = param.getParamTree(tr(DEF_UP_PATH_ROBOTNAME)
                                                        .arg(robotName));
    if(robotTree == NULL){
        robotTree = userTree->appendChild(robotName);
    }

    ParamTree* axisParams = param.getParamTree(tr(DEF_UP_PATH_AXISPARAM)
                                               .arg(robotName));

    if(axisParams == NULL){
        axisParams = robotTree->appendChild(DEF_UP_AXISPARAM "s");
    }
    else{
        axisParams->clear();
    }

    for(int i=0; i<DEF_NUM_COORD; i++){
        foreach(AXIS_INFO info, axisMap[i].values()){
            ParamTree* axisParam = new ParamTree(DEF_UP_AXISPARAM);
            QMap<QString, QString> axisDatas;

            axisDatas.insert(DEF_AXIS_COORD, tr("%1").arg(info.coord));
            axisDatas.insert(DEF_AXIS_NAME, info.name);
            axisDatas.insert(DEF_AXIS_ID, tr("%1").arg(info.id));
            axisDatas.insert(DEF_AXIS_POS, tr("%1").arg(info.pos));
            axisDatas.insert(DEF_AXIS_UNIT, info.unit);

            axisParam->setDatas(axisDatas);
            axisParams->appendChild(axisParam);
        }
    }

    param.writeUserParam();

    QMessageBox::information(this, "Save infomation", "Saved", QMessageBox::Ok);
}


