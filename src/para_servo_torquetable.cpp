#include <QDebug>

#include "para_servo_torquetable.h"
#include "ui_para_servo_torquetable.h"
#include "dlg_number.h"
#include "mainwindow.h"
#include "define_default.h"


para_servo_torquetable::para_servo_torquetable(QWidget *parent) : QWidget(parent),
        ui(new Ui::para_servo_torquetable),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    m_idx = 0;

    add("Z MAX","%","EDIT");
    add("Z MIN","%","EDIT");
    add("T","%","EDIT");
    add("U","%","EDIT");
    add("L","%","EDIT");

    align(5);

    setLabelAlign(this);

    connect(system, SIGNAL(loginChanged(bool)), this, SLOT(DataLoad()));
}

para_servo_torquetable::~para_servo_torquetable(){
    delete ui;
}

void para_servo_torquetable::add(QString name, QString unit,
                                                    QString btnLabel){
    QLabel* axisLabel = new QLabel(ui->frame_axislabel);
    axisLabel->setText(name);
    axisLabelList.append(axisLabel);


    QList<QLCDNumber*> lcdList;
    QLCDNumber* lcd1 = new QLCDNumber(ui->frame_lcd_1);
    QLCDNumber* lcd2 = new QLCDNumber(ui->frame_lcd_2);
    lcd1->setDigitCount(7);
    lcd2->setDigitCount(7);
    lcd1->setSegmentStyle(QLCDNumber::Flat);
    lcd2->setSegmentStyle(QLCDNumber::Flat);

    lcdList.append(lcd1);
    lcdList.append(lcd2);

    lcdNumberList.append(lcdList);    


    QList<QLabel*> unitList;
    QLabel* unitLabel1 = new QLabel(ui->frame_axislabel_percent_1);    
    QLabel* unitLabel2 = new QLabel(ui->frame_axislabel_percent_2);
    unitLabel1->setText(unit);
    unitLabel2->setText(unit);

    unitList.append(unitLabel1);
    unitList.append(unitLabel2);

    unitLabelList.append(unitList);


    QList<QPushButton*> pbtList;
    QPushButton* pbt1 = new QPushButton(ui->frame_btn_1);    
    QPushButton* pbt2 = new QPushButton(ui->frame_btn_2);
    pbt1->setText(btnLabel);
    pbt2->setText(btnLabel);

    pbtList.append(pbt1);
    pbtList.append(pbt2);

    pushButtonList.append(pbtList);

    connect(pbt1,SIGNAL(clicked()),this,SLOT(inputNumber()));
    connect(pbt2,SIGNAL(clicked()),this,SLOT(inputNumber()));
}


void para_servo_torquetable::align(int gap){
    int size = axisLabelList.size();
    int height = (ui->frame_axislabel->geometry().height()
                    - (gap * (size - 1))) / size;
    int axisLabelWidth = ui->frame_axislabel->geometry().width()
                    - (gap * 2);
    int lcdNumberWidth = ui->frame_lcd_1->geometry().width() - gap;
    int unitLabelWidth = ui->frame_axislabel_percent_1->geometry().width()
                    - gap;
    int pushButtonWidth = ui->frame_btn_1->geometry().width();

    for(int i=0; i<size; i++){
        axisLabelList[i]->setGeometry(gap, (height + gap) * i,
                            axisLabelWidth, height);

        for(int k=0; k<2; k++){
        lcdNumberList[i][k]->setGeometry(0, (height + gap) * i,
                            lcdNumberWidth, height);        
        unitLabelList[i][k]->setGeometry(0, (height + gap) * i,
                            unitLabelWidth, height);
        pushButtonList[i][k]->setGeometry(0, (height + gap) * i,
                            pushButtonWidth, height);
        }
    }
}


void para_servo_torquetable::setLabelAlign(QObject *parent)
{
    foreach (QObject* object, parent->children())
    {
        if(QLabel* label = qobject_cast<QLabel*>(object))
        {
            label->setAlignment(Qt::AlignCenter);
        }
        else
        {
            setLabelAlign(object);
        }
    }
}


void para_servo_torquetable::on_pushButton_previous_clicked()
{
    if(m_idx == 0)
        m_idx = 4;
    else
        m_idx--;

    if(m_idx == 0){
        ui->label_speed->setText("SPEED : 10%");
        ui->label_speed_2->setText("SPEED : 20%");
    }
    else if(m_idx == 1){
        ui->label_speed->setText("SPEED : 30%");
        ui->label_speed_2->setText("SPEED : 40%");
    }
    else if(m_idx == 2){
        ui->label_speed->setText("SPEED : 50%");
        ui->label_speed_2->setText("SPEED : 60%");
    }
    else if(m_idx == 3){
        ui->label_speed->setText("SPEED : 70%");
        ui->label_speed_2->setText("SPEED : 80%");
    }
    else if(m_idx == 4){
        ui->label_speed->setText("SPEED : 90%");
        ui->label_speed_2->setText("SPEED : 100%");
    }

    DataLoad();
}

void para_servo_torquetable::on_pushButton_next_clicked()
{
    if(m_idx == 4)
        m_idx = 0;
    else
        m_idx++;

    if(m_idx == 0){
        ui->label_speed->setText("SPEED : 10%");
        ui->label_speed_2->setText("SPEED : 20%");
    }
    else if(m_idx == 1){
        ui->label_speed->setText("SPEED : 30%");
        ui->label_speed_2->setText("SPEED : 40%");
    }
    else if(m_idx == 2){
        ui->label_speed->setText("SPEED : 50%");
        ui->label_speed_2->setText("SPEED : 60%");
    }
    else if(m_idx == 3){
        ui->label_speed->setText("SPEED : 70%");
        ui->label_speed_2->setText("SPEED : 80%");
    }
    else if(m_idx == 4){
        ui->label_speed->setText("SPEED : 90%");
        ui->label_speed_2->setText("SPEED : 100%");
    }

    DataLoad();
}

void para_servo_torquetable::inputNumber(){
    QPushButton* pbtn = (QPushButton *)sender();
    QString valName;
    cn_variant value;

    dlg_number dlg;

    dlg.move(MainWindow::getInstance()->mapToGlobal(QPoint(550,115)));

    if(dlg.exec()){
        for(int i=0; i<pushButtonList.size(); i++){
            for(int k=0; k<2; k++){
                if(pbtn == pushButtonList[i][k]){
                    int speed = (m_idx * 20) + (10 * k) + 10;

                    valName = tr("torque%1[%2]").arg(speed).arg(i);

                    break;
                }
            }
        }

        value.val.f32 = dlg.getFValue();

        nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, valName, value, true);
        nrobo->saveVariable();
    }
    else return;

    DataLoad();
}

void para_servo_torquetable::DataLoad(){
    QString tor;
    QString str;
    cn_variant value;
    int size = lcdNumberList.size();

    for(int i=0; i<size; i++){
        for(int k=0; k<2; k++){
            int speed = (m_idx*20) + (k * 10) + 10 ;
            tor = tr("torque%1[%2]").arg(speed).arg(i);

            if(!nrobo->getVariableData(CN_ROBOT_VARIABLE_NUMBER, tor, &value)){
                str.sprintf("%8.3f", value.val.f32);
                lcdNumberList[i][k]->display(str);
            }
            else{
               str.sprintf("%8.3f", 0.0);
               lcdNumberList[i][k]->display(str);
            }
        }
    }
}
