#include "axismonitor.h"
#include "ui_axismonitor.h"

AxisMonitor::AxisMonitor(QWidget *parent) : QWidget(parent),
        ui(new Ui::AxisMonitor),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(initAxis(bool)));
    connect(ui->pushButton_reset, SIGNAL(clicked()), this, SLOT(resetData()));
}


AxisMonitor::~AxisMonitor(){
    delete ui;
}

void AxisMonitor::initAxis(const bool &isRobotConf){
    if(isRobotConf){
        int axisNo = system->getNumAxis();
        QStringList axisNames;

        for(int i=1; i<=axisNo; i++){
            axisNames.append(tr("M_%1").arg(i));
        }

        foreach(QString name, axisNames){
            add(name, "");
        }

        align(3);

        resetData();
    }
}

void AxisMonitor::add(QString name, QString unit){
    QFrame* frame = ui->frame_data;
    MON_AXIS stAxis = {
                        new QLabel(name, frame),
                        {new QLineEdit(frame), new QLineEdit(frame), new QLineEdit(frame)},
                        {new QLabel(unit, frame), new QLabel(unit, frame), new QLabel(unit, frame)}
                       };

    stAxis.name->setAlignment(Qt::AlignCenter);

    for(int i=0; i<3; i++){
        stAxis.data[i]->setAlignment(Qt::AlignRight);
        stAxis.unit[i]->setAlignment(Qt::AlignCenter);
    }

    axisList.append(stAxis);
}

void AxisMonitor::align(int gap, int wName, float perData)
{
    int size = axisList.size();
    int axisHeight = (ui->frame_data->height() - (gap * (size - 1))) / size;
    int dataSetWidth = ((ui->frame_data->width() - wName) / 3) - gap;
    int dataWidth = (dataSetWidth - gap) * perData / 100;
    int unitWidth = dataSetWidth - gap - dataWidth;

    for(int i=0; i<size; i++){
        int yPos = (axisHeight + gap) * i;
        int xPos = wName + gap;

        axisList[i].name->setGeometry(0, yPos, wName, axisHeight);

        for(int j=0; j<3; j++)
        {
            axisList[i].data[j]->setGeometry(xPos, yPos, dataWidth, axisHeight);

            xPos += dataWidth + gap;

            axisList[i].unit[j]->setGeometry(xPos, yPos, unitWidth, axisHeight);

            xPos += unitWidth + gap;
        }
    }
}

void AxisMonitor::updateData(const float *data)
{
    int i = 0;
    QString str;

    foreach(MON_AXIS axis, axisList)
    {
        str.sprintf("%.3f", data[i]);

        axis.data[0]->setText(str);         // present

        if(axis.data[1]->text().toFloat() > data[i]){
            axis.data[1]->setText(str);     // min
        }

        if(axis.data[2]->text().toFloat() < data[i]){
            axis.data[2]->setText(str);     // max
        }

        i++;
    }
}

void AxisMonitor::resetData(){
    QString str;

    foreach(MON_AXIS axis, axisList){
        str.sprintf("%.3f", 0.0f);

        axis.data[0]->setText(str);     // present
        axis.data[1]->setText(str);     // min
        axis.data[2]->setText(str);     // max
    }
}

