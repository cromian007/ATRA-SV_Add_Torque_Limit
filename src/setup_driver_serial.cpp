#include "setup_driver_serial.h"
#include "ui_setup_driver_serial.h"

#include "dlg_messagebox.h"
#include "QDebug"

setup_driver_serial* setup_driver_serial::m_pInstance = NULL;

setup_driver_serial* setup_driver_serial::getInstance()
{
    if(m_pInstance == NULL){
        m_pInstance = new setup_driver_serial();
    }
    return m_pInstance;
}

setup_driver_serial::setup_driver_serial(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::setup_driver_serial),
    system(SystemStatus::getInstance()){

    ui->setupUi(this);

    connect(system,SIGNAL(robotConfigLoaded(bool)),
            this,SLOT(initAxis(bool)));

    connect(ui->btn_read,SIGNAL(clicked()),this,SLOT(readAllSerial()));
    connect(ui->btn_save,SIGNAL(clicked()),this,SLOT(saveAllSerial()));
}

void setup_driver_serial::showEvent(QShowEvent *){
    LoadSerialData();
}

setup_driver_serial::~setup_driver_serial(){
    delete ui;
}

void setup_driver_serial::initAxis(const bool &isloaded)
{
    if(isloaded){

        QMap<QString, QStringList> robotConfig = system->getRobotConf();
        axisCount = robotConfig[DEF_CONF_AXISCOUNT][0].toInt();
        QStringList axisNames;

        for(int i = 0; i<axisCount; i++){
            axisNames.append(tr("M_%1").arg(i+1));
        }

        for(int i=0; i<axisCount; i++){
            add(axisNames[i],tr("%1 Serial\nNumber").arg(axisNames[i]));
        }

        align(5);
    }
}

void setup_driver_serial::add(QString name,QString btnEditLabel)
{
    QLabel* axislabel = new QLabel(ui->frame_axisname);
    axislabel->setText(name);
    axislabel->setAlignment(Qt::AlignCenter);
    LstaxiLab.append(axislabel);

    QLineEdit* lcd1 = new QLineEdit(ui->frame_loadserial);
    QLineEdit* lcd2 = new QLineEdit(ui->frame_readserial);

    lcd1->setFocusPolicy(Qt::NoFocus);
    lcd1->setAlignment(Qt::AlignRight);

    lcd2->setFocusPolicy(Qt::NoFocus);
    lcd2->setAlignment(Qt::AlignRight);

    LstLcd1.append(lcd1);
    LstLcd2.append(lcd2);

    QPushButton* btn1 = new QPushButton(ui->frame_edit);

    btn1->setText(btnEditLabel);
    LstEditbtn.append(btn1);
    connect(btn1,SIGNAL(clicked()),this,SLOT(readserial()));
}

void setup_driver_serial::align(int gap){
    int size = LstaxiLab.size();

    if(size >0){
        int height = (ui->frame_axisname->geometry().height()
                      - (gap * (size -1))) / size;
        int axisLabelWidth = ui->frame_axisname->geometry().width()
                            -(gap *2);
        int lcdNumberWidth = ui->frame_loadserial->geometry().width()-gap;
        int pushButton1Width = ui->frame_edit->geometry().width();

        for(int i = 0; i<size; i++){
            LstaxiLab[i]->setGeometry(gap, (height + gap) *i,
                                      axisLabelWidth, height);
            LstLcd1[i]->setGeometry(0, (height + gap) * i,
                               lcdNumberWidth, height);
            LstLcd2[i]->setGeometry(0, (height + gap) * i,
                                lcdNumberWidth, height);
            LstEditbtn[i]->setGeometry(0, (height + gap) * i,
                                pushButton1Width, height);
        }
    }
}

void setup_driver_serial::readAllSerial()
{

    dlg_messagebox msg;
    int args[1] = {0x10180420};
    int iSlaveCnt = 0;
    int iDriveSlaveCnt = 0;
    QVector<CNR_SLAVE_TYPE> qvecValues;

    unsigned long dataList[3];
    QString hexadeciaml;
    memset(dataList, 0 , sizeof(dataList));

    nrobo->getSlaveCount(iSlaveCnt);
    nrobo->getSlaveType(qvecValues);

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical","Switch to Manual Mode");
        msg.exec();
        return;
    }

    for(int i = 0; i<iSlaveCnt; i++)
    {
        if(qvecValues[i] == CNR_SLAVE_DRIVER)
        {
            nrobo->getSDO(i,args,1,dataList);
            hexadeciaml = QString("%1").arg(dataList[0],8,16,QLatin1Char('0'));
            LstLcd2[iDriveSlaveCnt]->setText(hexadeciaml);
            iDriveSlaveCnt++;
        }
    }
}

void setup_driver_serial::readserial()
{
    dlg_messagebox msg;
    int getSerial;
    QString hexadeciaml;

    //if(system->getMode() != TEACH_MANUAL){
    //    msg.msgInfo(MSG_FORBID, "critical","Switch to Manual Mode");
    //    msg.exec();
    //    return;
    //}

    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn == LstEditbtn[0]){
        getSerial = readMotorSerial(DRIVER_1_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[0]->setText(hexadeciaml);
    }
    else if(btn == LstEditbtn[1]){
        getSerial = readMotorSerial(DRIVER_2_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[1]->setText(hexadeciaml);
    }
    else if(btn == LstEditbtn[2]){
        getSerial = readMotorSerial(DRIVER_3_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[2]->setText(hexadeciaml);
    }
    else if(btn == LstEditbtn[3]){
        getSerial = readMotorSerial(DRIVER_4_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[3]->setText(hexadeciaml);
    }
    else if(btn == LstEditbtn[4]){
        getSerial = readMotorSerial(DRIVER_5_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[4]->setText(hexadeciaml);
    }
    else if(btn == LstEditbtn[5]){
        getSerial = readMotorSerial(DRIVER_6_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[5]->setText(hexadeciaml);
    }
    else if(btn == LstEditbtn[6]){
        getSerial = readMotorSerial(DRIVER_7_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[6]->setText(hexadeciaml);
    }
    else if(btn == LstEditbtn[7]){
        getSerial = readMotorSerial(DRIVER_8_SERIAL);
        hexadeciaml = QString("%1").arg(getSerial,8,16,QLatin1Char('0'));
        LstLcd2[7]->setText(hexadeciaml);
    }
    else{
        return;
    }
}

int setup_driver_serial::readMotorSerial(int axisnum)
{
    int args[1] = {0x10180420};
    unsigned long dataList[1];
    int SerialNum;
    memset(dataList, 0, sizeof(dataList));

    switch(axisnum)
    {
        case DRIVER_1_SERIAL:
            nrobo->getSDO(DRIVER_1_SERIAL,args,1,dataList);
            break;
        case DRIVER_2_SERIAL:
            nrobo->getSDO(DRIVER_2_SERIAL,args,1,dataList);
            break;
        case DRIVER_3_SERIAL:
            nrobo->getSDO(DRIVER_3_SERIAL,args,1,dataList);
            break;
        case DRIVER_4_SERIAL:
            nrobo->getSDO(DRIVER_4_SERIAL,args,1,dataList);
            break;
        case DRIVER_5_SERIAL:
            nrobo->getSDO(DRIVER_5_SERIAL,args,1,dataList);
            break;
        case DRIVER_6_SERIAL:
            nrobo->getSDO(DRIVER_6_SERIAL,args,1,dataList);
            break;
        case DRIVER_7_SERIAL:
            nrobo->getSDO(DRIVER_7_SERIAL,args,1,dataList);
            break;
        case DRIVER_8_SERIAL:
            nrobo->getSDO(DRIVER_8_SERIAL,args,1,dataList);
            break;
    }

    SerialNum = dataList[0];
    return SerialNum;
}

void setup_driver_serial::LoadSerialData()
{
    dlg_messagebox msg;
    QStringList valNames;
    QList<cn_variant> values;

    for(int i = 0; i<axisCount; i++){
        QString loadSerial = (tr(DEF_VAL_DRIVERSERIAL).arg(i));
        loadSerial.insert(0,'$');
        valNames.append(loadSerial);
    }

    if(nrobo->getVariables(valNames,values) != 0){
        for(int i = 0; i<axisCount; i++){
            LstLcd1[i]->setText("NULL");
        }
        msg.msgInfo(MSG_FORBID, "critical","Save the Driver serial first!!");
        msg.exec();
        return;
    }

    for(int i = 0; i<axisCount; i++){
        QString dispSerial(values[i].val.str);
        LstLcd1[i]->setText(dispSerial);
    }
}


void setup_driver_serial::saveAllSerial()
{
    QStringList valNames;
    cn_variant value;
    QList<cn_variant> values;
    dlg_messagebox msg;

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical","Switch to Manual Mode");
        msg.exec();
        return;
    }

    for(int i =0; i<axisCount; i++){
        memset(value.val.str,0x00,25);
        QString Serialval = LstLcd2[i]->text();
        QByteArray ba = Serialval.toLocal8Bit();
        char *c_serialval = ba.data();

        QString Serialname= (tr(DEF_VAL_DRIVERSERIAL).arg(i));
        Serialname.insert(0,'$');

        valNames.append(Serialname);
        value.type = CNVAR_STRING;
        strcpy(value.val.str,c_serialval);
        values.append(value);
        //qDebug()<<"Serial"<<value.val.str;
    }

    if(nrobo->setVariables(valNames,values) == 0){
        //qDebug()<<"setVariables";
        nrobo->saveVariable();
        msg.msgInfo(MSG_INFORM, "critical","Serial Number Save Complete");
        msg.exec();
        system->isServooff = system->compareSerialNum();
        LoadSerialData();
        return;
    }
}
