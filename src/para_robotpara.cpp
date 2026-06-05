#include <QDebug>

#include "para_robotpara.h"
#include "ui_para_robotpara.h"
#include "define_default.h"

para_robotpara* para_robotpara::m_pInstance = NULL;

para_robotpara* para_robotpara::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new para_robotpara();
    }

    return m_pInstance;
}

para_robotpara::para_robotpara(QWidget *parent) : QWidget(parent),
        ui(new Ui::para_robotpara),
        system(SystemStatus::getInstance()),
        axis(SetupJogAxis::getInstance()){
    ui->setupUi(this);

    isDataLoad = false;
    isVAxis = false;
    numberOfAxis = 0;

    itemList.clear();



    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(initAxis(bool)));
}

para_robotpara::~para_robotpara(){
    delete ui;
}

void para_robotpara::showEvent(QShowEvent *){
    if(isDataLoad){

    }
}

//=======================================================================

void para_robotpara::initAxis(const bool &isRobotConf){
    if(isRobotConf){
        isDataLoad = true;

        axisLabelSet();
        confListLabelSet();
        confAxisFrameSet();
        confContentsSet();
        updateContents();
    }
}

void para_robotpara::axisLabelSet(){

    QMap<QString, QStringList> robotConfig = system->getRobotConf();
    QStringList axisNames = robotConfig[DEF_CONF_AXISNAMES];
    int gap = 3;
    int numSet = 0;
    int setWidth = 0;
    int listIndex = 0;

    numberOfAxis = nrobo->getAxisCount();
    numSet = numberOfAxis;

    setWidth = (ui->frame_axisLabel->width() - (gap * (numSet - 1))) / numSet;

    for(int i=0; i<numberOfAxis; i++){

        QLabel* label;

        label = new QLabel((axisNames[i] + " Axis"), ui->frame_axisLabel);
        label->setAlignment(Qt::AlignCenter);

        int xPos = (setWidth + gap) * (listIndex);

        label->setGeometry(xPos, 0, setWidth, ui->frame_axisLabel->height());
        label->show();

        listIndex++;
    }
}

void para_robotpara::confListLabelSet(){

    int gap = 3;
    int numSet = 0;
    int setHeight = 0;
    int listIndex = 0;

    numSet = NUMBER_OF_CONF_LIST;
    setHeight = (ui->frame_confList->height() - (gap * (numSet - 1))) / numSet;

    confList.clear();

    confList.append("TYPE");
    confList.append("Gear\nRatio");
    confList.append("Min\nLimit");
    confList.append("Max\nLimit");
    confList.append("Speed");
    confList.append("Acc Time");
    confList.append("Manual\nSpeed");
    confList.append("Manual\nAcc Time");

    for(int i=0; i<NUMBER_OF_CONF_LIST; i++){
        QLabel* confLabel;

        confLabel = new QLabel(confList[i], ui->frame_confList);
        confLabel->setAlignment(Qt::AlignCenter);

        int yPos = (setHeight + gap) * (listIndex);

        confLabel->setGeometry(0,yPos,ui->frame_confList->width(),setHeight);
        confLabel->show();

        listIndex++;
    }
}

void para_robotpara::confAxisFrameSet(){

    int gap = 20;
    int numSet = 0;
    int setWidth = 0;
    int listIndex = 0;

    numSet = numberOfAxis;
    setWidth = (ui->frame_contents->width() - (gap * (numSet - 1))) / numSet;

    for(int i=0; i<numberOfAxis; i++){

        QFrame* frame = new QFrame(ui->frame_contents);

        frame->setFrameShape(QFrame::NoFrame);

        int xPos = (setWidth + gap) * (listIndex);

        frame->setGeometry(xPos, 0, setWidth, ui->frame_contents->height());
        frame->show();

        axisFrameList.append(frame);

        listIndex++;
    }
}

void para_robotpara::confContentsSet(){

    int gap = 10;
    int numSet = 0;
    int setHeight = 0;
    int listIndex = 0;

    numSet = NUMBER_OF_CONF_LIST;

    contentsLineEditList.clear();
    contentsLabelList.clear();

    for(int i=0; i<numberOfAxis; i++)
    {

        setHeight = (axisFrameList[i]->height() - (gap * (numSet - 1))) / numSet;
        listIndex = 0;

        contentsLineEdit.clear();
        contentsLabel.clear();

        for(int j=0; j<NUMBER_OF_CONF_LIST; j++)
        {

            if(j<4)
            {
                QLabel* label;

                label = new QLabel(axisFrameList[i]);
                label->setAlignment(Qt::AlignCenter);

                contentsLabel.append(label);

                int yPos = (setHeight + gap) * (listIndex);

                label->setGeometry(0,yPos,axisFrameList[i]->width(),setHeight);
                label->show();
            }
            else{
                ClickableLineEdit* lineEdit;

                lineEdit = new ClickableLineEdit(axisFrameList[i]);
                lineEdit->setFocusPolicy(Qt::NoFocus);
                lineEdit->setAlignment(Qt::AlignRight);

                connect(lineEdit, SIGNAL(clicked()), this, SLOT(onAxisEdit()));

                contentsLineEdit.append(lineEdit);

                int yPos = (setHeight + gap) * (listIndex);

                lineEdit->setGeometry(0,yPos,axisFrameList[i]->width(),setHeight);
                lineEdit->show();
            }

            listIndex++;
        }

        contentsLabelList.append(contentsLabel);
        contentsLineEditList.append(contentsLineEdit);
    }
}

void para_robotpara::updateContents(){

    QMap<QString, QStringList> robotConfig = system->getRobotConf();
    QStringList va_enable = robotConfig[DEF_CONF_VAXIS_ENABLE];

    AXIS_TYPE axisType;

    itemList.clear();

    if(!va_enable.isEmpty()){
        if(va_enable[0].toInt() > 0){
            isVAxis = true;
        }
        else{
            isVAxis = false;
        }
    }
    else{
        isVAxis = false;
    }

    if(isVAxis){
        itemList.append(robotConfig[DEF_CONF_VAXIS_TYPE]);
        itemList.append(robotConfig[DEF_CONF_AXIS_GEAR]);
        itemList.append(robotConfig[DEF_CONF_VAXIS_LIMIT_MINUS]);
        itemList.append(robotConfig[DEF_CONF_VAXIS_LIMIT_PLUS]);
        itemList.append(robotConfig[DEF_CONF_VAXIS_SPEED]);
        itemList.append(robotConfig[DEF_CONF_VAXIS_ACCTIME]);
        itemList.append(robotConfig[DEF_CONF_VAXIS_MSPEED]);
        itemList.append(robotConfig[DEF_CONF_VAXIS_MACCTIME]);
    }
    else{
        itemList.append(robotConfig[DEF_CONF_AXIS_TYPE]);
        itemList.append(robotConfig[DEF_CONF_AXIS_GEAR]);
        itemList.append(robotConfig[DEF_CONF_AXIS_LIMIT_MINUS]);
        itemList.append(robotConfig[DEF_CONF_AXIS_LIMIT_PLUS]);
        itemList.append(robotConfig[DEF_CONF_AXIS_RPM]);
        itemList.append(robotConfig[DEF_CONF_AXIS_ACCTIME]);
        itemList.append(robotConfig[DEF_CONF_AXIS_MSPEED]);
        itemList.append(robotConfig[DEF_CONF_AXIS_MACCTIME]);
    }

    for(int i=0; i<numberOfAxis; i++){

        if(itemList[0][i] == "T"){
            axisType = TRANSLATIONAL;
        }
        else{
            axisType = ROTATIONAL;
        }

        //Axis Type
        if(axisType == TRANSLATIONAL){
            contentsLabelList[i][0]->setText("Translational");
        }
        else{
            contentsLabelList[i][0]->setText("Rotational");
        }

        //Gear Ratio
        contentsLabelList[i][1]->setText(itemList[1][i]);

        //Axis Limit min & max
        if(axisType == TRANSLATIONAL){
            contentsLabelList[i][2]->setText(itemList[2][i] + " mm");
            contentsLabelList[i][3]->setText(itemList[3][i] + " mm");
        }
        else{
            contentsLabelList[i][2]->setText(itemList[2][i] + " deg");
            contentsLabelList[i][3]->setText(itemList[3][i] + " deg");
        }

        //Axis Speed
        if(axisType == TRANSLATIONAL){
            if(isVAxis){
                contentsLineEditList[i][0]->setText(itemList[4][i] + " mm/s");
            }
            else{
                contentsLineEditList[i][0]->setText(itemList[4][i] + " RPM");
            }
        }
        else{

            if(isVAxis){
                contentsLineEditList[i][0]->setText(itemList[4][i] + " deg/s");
            }
            else{
                contentsLineEditList[i][0]->setText(itemList[4][i] + " RPM");
            }
        }

        //Axis Accel Time
        contentsLineEditList[i][1]->setText(itemList[5][i] + " sec");

        //Axis Manual Speed
        if(axisType == TRANSLATIONAL){
            contentsLineEditList[i][2]->setText(itemList[6][i] + " mm/s");
        }
        else{
            contentsLineEditList[i][2]->setText(itemList[6][i] + " deg/s");
        }

        //Axis Manual Accel Time
        contentsLineEditList[i][3]->setText(itemList[7][i] + " sec");
    }
}

void para_robotpara::onAxisEdit(){

    ClickableLineEdit* edit = qobject_cast<ClickableLineEdit*>(sender());
    dlg_number numDlg;

    numDlg.setModal(true);
    numDlg.autoPosition(edit);

    for(int i=0; i<numberOfAxis; i++){

        for(int j=0; j<(NUMBER_OF_CONF_LIST/2); j++){

            if(contentsLineEditList[i][j] == edit){
                if(numDlg.execCurLoca() == dlg_number::Accepted){

                    switch (j) {
                        case 0: //Axis Speed
                        case 2: //Axis Manual Speed
                            if(itemList[0][i] == "T"){
                                contentsLineEditList[i][j]->setText(QString::number(numDlg.getFValue()) + " mm/s");
                            }
                            else{
                                contentsLineEditList[i][j]->setText(QString::number(numDlg.getFValue()) + " deg/s");
                            }
                            break;
                        case 1: //Axis Accel Time
                        case 3: //Axis Manual Accel Time
                            contentsLineEditList[i][j]->setText(QString::number(numDlg.getFValue()) + " sec");

                            break;
                        default:
                            break;
                    }
                }
            }
        }
    }
}

void para_robotpara::on_btn_initializing_clicked(){

    dlg_messagebox msg;

    msg.msgInfo(MSG_QUESTION, "Initializing",
                    "All Setting will be initialized..\nContinue?");

    if(msg.exec() == dlg_messagebox::Accepted){
        updateContents();
    }
    else{
        return;
    }
}

void para_robotpara::dataToList(){

    QStringList tempData;
    QList<QStringList> splitedData;
    QString data;
    QStringList dataList;

    splitedData.clear();
    saveData.clear();

    for(int i=0; i<numberOfAxis; i++){

        dataList.clear();

        for(int j=0; j<(NUMBER_OF_CONF_LIST/2); j++){
            tempData = contentsLineEditList[i][j]->text().split(" ");
            dataList.append(tempData[0]);
        }

        splitedData.append(dataList);
    }

    if(isVAxis){
        data = DEF_CONF_VAXIS_SPEED;
        data = data + " = ";
    }
    else{
        data = DEF_CONF_AXIS_RPM;
        data = data + " = ";
    }

    for(int i=0; i<numberOfAxis; i++){
        if(i == (numberOfAxis-1)){
            data.append(splitedData[i][0]);
        }
        else{
            data.append(splitedData[i][0] + ",");
        }
    }

    saveData.append(data);

    if(isVAxis){
        data = DEF_CONF_VAXIS_ACCTIME;
        data = data + " = ";
    }
    else{
        data = DEF_CONF_AXIS_ACCTIME;
        data = data + " = ";
    }

    for(int i=0; i<numberOfAxis; i++){
        if(i == (numberOfAxis-1)){
            data.append(splitedData[i][1]);
        }
        else{
            data.append(splitedData[i][1] + ",");
        }
    }

    saveData.append(data);


    if(isVAxis){
        data = DEF_CONF_VAXIS_MSPEED;
        data = data + " = ";
    }
    else{
        data = DEF_CONF_AXIS_MSPEED;
        data = data + " = ";
    }

    for(int i=0; i<numberOfAxis; i++){
        if(i == (numberOfAxis-1)){
            data.append(splitedData[i][2]);
        }
        else{
            data.append(splitedData[i][2] + ",");
        }
    }

    saveData.append(data);


    if(isVAxis){
        data = DEF_CONF_VAXIS_MACCTIME;
        data = data + " = ";
    }
    else{
        data = DEF_CONF_AXIS_MACCTIME;
        data = data + " = ";
    }

    for(int i=0; i<numberOfAxis; i++){
        if(i == (numberOfAxis-1)){
            data.append(splitedData[i][3]);
        }
        else{
            data.append(splitedData[i][3] + ",");
        }
    }

    saveData.append(data);
}

void para_robotpara::on_btn_save_clicked(){    

    QProcess bash;
    dlg_messagebox msg;
    QString confContent;
    QStringList confContentList;
    QString fileName = QApplication::instance()->applicationDirPath();

    fileName.append("/robots/");

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G)
    fileName.append(ROBOT_CONFFILE_WTR_SD_300_G);
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P)
    fileName.append(ROBOT_CONFFILE_WTR_SD_300_P);
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300)
    fileName.append(ROBOT_CONFFILE_VACTRA_SP_300);
#elif (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)
    fileName.append(ROBOT_CONFFILE_VACTRC_Q);
#elif (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P)
    fileName.append(ROBOT_CONFFILE_WTR_SD_300_G_3P);
#elif(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    fileName.append(ROBOT_CONFFILE_VACTRA_ORBIT);
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SV)   //2024_06_07_shha
    fileName.append(ROBOT_CONFFILE_ATRA_SV);
#elif (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)   //2024_06_07_shha
    fileName.append(ROBOT_CONFFILE_ATRA_SC);

#endif

    //if don't exist file.. add return

    QFile configFile(fileName);

    dataToList();

    if(configFile.open(QFile::ReadOnly)){

        confContent = configFile.readAll();
        confContentList = confContent.split("\n");

        for(int i=0; i<confContentList.size(); i++){

            if(isVAxis){
                if(confContentList[i].contains(DEF_CONF_VAXIS_SPEED)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[0]);
                    }
                }

                if(confContentList[i].contains(DEF_CONF_VAXIS_ACCTIME)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[1]);
                    }
                }

                if(confContentList[i].contains(DEF_CONF_VAXIS_MSPEED)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[2]);
                    }
                }

                if(confContentList[i].contains(DEF_CONF_VAXIS_MACCTIME)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[3]);
                    }
                }
            }
            else{
                if(confContentList[i].contains(DEF_CONF_AXIS_RPM)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[0]);
                    }
                }

                if(confContentList[i].contains(DEF_CONF_AXIS_ACCTIME)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[1]);
                    }
                }

                if(confContentList[i].contains(DEF_CONF_AXIS_MSPEED)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[2]);
                    }
                }

                if(confContentList[i].contains(DEF_CONF_AXIS_MACCTIME)){
                    if(!confContentList[i].contains("#")){
                        confContentList.removeAt(i);
                        confContentList.insert(i,saveData[3]);
                    }
                }
            }
        }

        configFile.flush();
        configFile.close();
        sync();
    }

    configFile.remove();

    if(configFile.open(QFile::WriteOnly | QFile::Append)){

        for(int i=0; i<confContentList.size(); i++){
            confContentList[i] = confContentList[i].append("\n");
            configFile.write(confContentList[i].toUtf8());
        }

        configFile.flush();
        configFile.close();
        sync();

        msg.msgInfo(MSG_INFORM, "Config Setting", "Save completed!");
        msg.exec();

        msg.msgInfo(MSG_QUESTION, "Config Setting", "You must System restart for apply to time!\nContinue?");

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






















//void para_robotpara::updateList(){

//    QStringList columnNames;
//    int axisNum = system->getNumAxis();

//    QMap<QString, QStringList> robotConfig = system->getRobotConf();

//    QString str;

//    QStringList axisNames = robotConfig[DEF_CONF_AXISNAMES];
//    QStringList va_enable = robotConfig[DEF_CONF_VAXIS_ENABLE];

//    bool isVa;

//    if(!va_enable.isEmpty()){
//        if(va_enable[0].toInt() > 0){
//            isVa = true;
//        }
//        else{
//            isVa = false;
//        }
//    }
//    else{
//        isVa = false;
//    }

//    for(int i=axisNames.size(); i<axisNum; i++){
//        axisNames.append(tr("A_%1").arg(i));
//    }

//    columnNames.append(tr("TYPE"));
//    columnNames.append(tr("GEAR\nRATIO"));
//    columnNames.append(tr("MIN\nLIMIT"));
//    columnNames.append(tr("MAX\nLIMIT"));

//    if(isVa){
//        columnNames.append(tr("SPEED"));
//    }

//    columnNames.append(tr("Manual\nSPEED"));
//    columnNames.append(tr("ACC TIME"));

//    //======== Table Draw ====================================
//    ui->tableWidget->clear();
//    ui->tableWidget->clearContents();

//    ui->tableWidget->setColumnCount(columnNames.size());
//    ui->tableWidget->setRowCount(axisNames.size());

//    ui->tableWidget->setHorizontalHeaderLabels(columnNames);
//    ui->tableWidget->setVerticalHeaderLabels(axisNames);

//    ui->tableWidget->setSortingEnabled(false);

//    ui->tableWidget->horizontalHeader()->setMinimumWidth(30);
//    ui->tableWidget->verticalHeader()->setMinimumWidth(25);

//#if (QT_VERSION < 0x050000)
//    ui->tableWidget->horizontalHeader()->setResizeMode(QHeaderView::ResizeToContents);
//    ui->tableWidget->verticalHeader()->setResizeMode(QHeaderView::Stretch);
//#else
//    ui->tableWidget->horizontalHeader()->
//                    setSectionResizeMode(QHeaderView::ResizeToContents);
//    ui->tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
//#endif

//    // set Item =============================================
//    QList<QStringList> itemList;
//    int itemListSize;

//    if(isVa){
//        itemList.append(robotConfig[DEF_CONF_VAXIS_TYPE]);
//        itemList.append(robotConfig[DEF_CONF_AXIS_GEAR]);
//        itemList.append(robotConfig[DEF_CONF_VAXIS_LIMIT_MINUS]);
//        itemList.append(robotConfig[DEF_CONF_VAXIS_LIMIT_PLUS]);
//        itemList.append(robotConfig[DEF_CONF_VAXIS_SPEED]);
//        itemList.append(robotConfig[DEF_CONF_VAXIS_MSPEED]);
//        itemList.append(robotConfig[DEF_CONF_VAXIS_ACCTIME]);
//    }
//    else{
//        itemList.append(robotConfig[DEF_CONF_AXISTYPE]);
//        itemList.append(robotConfig[DEF_CONF_AXIS_GEAR]);
//        itemList.append(robotConfig[DEF_CONF_AXIS_LIMIT_MINUS]);
//        itemList.append(robotConfig[DEF_CONF_AXIS_LIMIT_PLUS]);
//        itemList.append(robotConfig[DEF_CONF_AXIS_MSPEED]);
//        itemList.append(robotConfig[DEF_CONF_AXIS_ACCTIME]);
//    }

//    itemListSize = itemList.size();

//    for(int i=0; i<axisNum; i++){
//        for(int j=0; j<itemListSize; j++){
//            QTableWidgetItem* item;

//            if((itemList[0].size() > i) && (itemList[j].size() > i)){
//                switch(j){
//                    case 0:     // Axis type ------------------------------
//                        if(itemList[j][i] == "T"){
//                            item = new QTableWidgetItem("Translational");
//                        }
//                        else{
//                            item = new QTableWidgetItem("Rotational");
//                        }
//                        break;

//                    case 1:     // Axis Gear -------------------------
//                        str.sprintf("%8.3f", itemList[j][i].toFloat());
//                        item = new QTableWidgetItem(str);
//                        break;

//                    case 2:     // Axis Minus Limit -------------------------
//                    case 3:     // Axis Plus Limit -------------------------
//                        if(itemList[0][i] == "T"){
//                            item = new QTableWidgetItem(tr("%1 mm").arg(itemList[j][i]));
//                        }
//                        else{
//                            item = new QTableWidgetItem(tr("%1 deg").arg(itemList[j][i]));
//                        }
//                        break;

//                    case 4:

//                        if(isVa){
//                            // Axis Speed -------------------------
//                            if(itemList[0][i] == "T"){
//                                item = new QTableWidgetItem(tr("%1 mm/s").arg(itemList[j][i]));
//                            }
//                            else{
//                                item = new QTableWidgetItem(tr("%1 deg/s").arg(itemList[j][i]));
//                            }
//                            break;
//                        }
//                        else{
//                            // Axis Manual Speed -------------------------
//                            if(itemList[0][i] == "T"){
//                                item = new QTableWidgetItem(tr("%1 mm/s").arg(itemList[j][i]));
//                            }
//                            else{
//                                item = new QTableWidgetItem(tr("%1 deg/s").arg(itemList[j][i]));
//                            }
//                            break;
//                        }

//                    case 5:

//                        if(isVa){
//                            // Axis Manual Speed -------------------------
//                            if(itemList[0][i] == "T"){
//                                item = new QTableWidgetItem(tr("%1 mm/s").arg(itemList[j][i]));
//                            }
//                            else{
//                                item = new QTableWidgetItem(tr("%1 deg/s").arg(itemList[j][i]));
//                            }
//                            break;
//                        }
//                        else{
//                            // Axis Acc Time -------------------------
//                            item = new QTableWidgetItem(tr("%1 sec").arg(itemList[j][i]));
//                            break;
//                        }

//                    case 6:     // Axis Acc Time -------------------------
//                        item = new QTableWidgetItem(tr("%1 sec").arg(itemList[j][i]));
//                        break;

//                    default:
//                        item = new QTableWidgetItem();
//                        break;
//                }
//            }
//            else{
//                item = new QTableWidgetItem();
//            }

//            item->setTextAlignment(Qt::AlignCenter);

//            ui->tableWidget->setItem(i, j, item);
//        }
//    }

//    //=======================================================

//    ui->tableWidget->show();
//}



