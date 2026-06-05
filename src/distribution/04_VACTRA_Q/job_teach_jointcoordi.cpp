#include "job_teach_jointcoordi.h"
#include "ui_job_teach_jointcoordi.h"

job_teach_jointcoordi* job_teach_jointcoordi::m_pInstance = NULL;

job_teach_jointcoordi* job_teach_jointcoordi::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_teach_jointcoordi();
    }
    return m_pInstance;
}

job_teach_jointcoordi::job_teach_jointcoordi(QWidget *parent) : QWidget(parent),
        ui(new Ui::job_teach_jointcoordi),
        system(SystemStatus::getInstance()),
        axis(SetupJogAxis::getInstance()){
    ui->setupUi(this);

    connect(axis, SIGNAL(axisUpdate()), this, SLOT(initAxis()));

    ui->pushButton_job_jointcoordi_inch_jog_mode->setText("INCH JOG OFF");

    connect(ui->pushButton_job_jointcoordi_low, SIGNAL(clicked()),
            this, SLOT(speed()));
    connect(ui->pushButton_job_jointcoordi_mid, SIGNAL(clicked()),
            this, SLOT(speed()));
    connect(ui->pushButton_job_jointcoordi_high, SIGNAL(clicked()),
            this, SLOT(speed()));

    connect(ui->btn_inching_edit_angle, SIGNAL(clicked()),
            this, SLOT(inchingEdit()));
    connect(ui->btn_inching_linear, SIGNAL(clicked()),
            this, SLOT(inchingEdit()));    

    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateStatus()));
}

job_teach_jointcoordi::~job_teach_jointcoordi(){
    delete ui;
}

void job_teach_jointcoordi::showEvent(QShowEvent *){
    m_timer->start(200);
}

void job_teach_jointcoordi::hideEvent(QHideEvent *){
    m_timer->stop();
}

void job_teach_jointcoordi::initAxis(){
    updateAxis();
}

void job_teach_jointcoordi::updateAxis(){

    foreach(JOGWIDGET_SET jogSet, jogSetMapJoint.values()){
        jogSet.name->close();
        jogSet.edit->close();
        jogSet.unit->close();
    }

    jogSetMapJoint.clear();

    QList<AXIS_INFO> infosJoint;
    int gap = 3;
    int numSet = 0;
    int setHeight = 0;

    infosJoint = axis->getAxisList(0);

    numSet = infosJoint.size();
    setHeight = (ui->frame_axislab_joint->height() - (gap * (numSet - 1))) / numSet;

    foreach(AXIS_INFO info, infosJoint){

        JOGWIDGET_SET jogSet;

        jogSet.name = new QLabel(info.name, ui->frame_axislab_joint);
        jogSet.name->setAlignment(Qt::AlignCenter);

        jogSet.edit = new QLineEdit(ui->frame_lcd_joint);
        jogSet.edit->setAlignment(Qt::AlignRight);
        jogSet.edit->setFocusPolicy(Qt::NoFocus);

        jogSet.unit = new QLabel(info.unit, ui->frame_lab_unit_joint);

        int yPos = (setHeight + gap) * (info.pos - 1);

        jogSet.name->setGeometry(0, yPos, ui->frame_axislab_joint->width(), setHeight);
        jogSet.edit->setGeometry(0, yPos, ui->frame_lcd_joint->width(), setHeight);
        jogSet.unit->setGeometry(0, yPos, ui->frame_lab_unit_joint->width(), setHeight);

        jogSet.name->show();
        jogSet.edit->show();
        jogSet.unit->show();

        jogSetMapJoint.insert(info.id, jogSet);
    }
}

void job_teach_jointcoordi::updateStatus(){

    int speed = nrobo->getTeachSpeed();
    float angleStep;
    float LinearStep;
    QString str = "";

    nrobo->getInchingStepAngular(speed, angleStep);
    nrobo->getInchingStep(speed, LinearStep);
    ui->lin_inchjoint->setText(QString::number(angleStep));
    ui->lin_inchtrans->setText(QString::number(LinearStep));

    //inching button activation
    if(nrobo->isTPInching()){
        ui->pushButton_job_jointcoordi_inch_jog_mode->setChecked(true);
        ui->pushButton_job_jointcoordi_inch_jog_mode->setText("INCHING\nJOG ON");
    }
    else{
        ui->pushButton_job_jointcoordi_inch_jog_mode->setChecked(false);
        ui->pushButton_job_jointcoordi_inch_jog_mode->setText("INCHING\nJOG OFF");
    }

    //speed status
    switch (speed) {
        case 0:
            ui->pushButton_job_jointcoordi_low->setChecked(true);
            ui->pushButton_job_jointcoordi_mid->setChecked(false);
            ui->pushButton_job_jointcoordi_high->setChecked(false);
            break;

        case 1:
            ui->pushButton_job_jointcoordi_low->setChecked(false);
            ui->pushButton_job_jointcoordi_mid->setChecked(true);
            ui->pushButton_job_jointcoordi_high->setChecked(false);
            break;

        case 2:
            ui->pushButton_job_jointcoordi_low->setChecked(false);
            ui->pushButton_job_jointcoordi_mid->setChecked(false);
            ui->pushButton_job_jointcoordi_high->setChecked(true);
            break;

        default:
            ui->pushButton_job_jointcoordi_low->setChecked(true);
            ui->pushButton_job_jointcoordi_mid->setChecked(false);
            ui->pushButton_job_jointcoordi_high->setChecked(false);
            break;
    }

    // show current position

    float* location;

    location = nrobo->getCurJoint();

    foreach(JOGWIDGET_SET jogSet, jogSetMapJoint.values()){

        int i = jogSetMapJoint.key(jogSet) - 1;

        str.sprintf("%.3f", location[i]);
        jogSet.edit->setText(str);
    }
}

void job_teach_jointcoordi::speed(){
    int speed;

    if(sender() == ui->pushButton_job_jointcoordi_low){
        speed = 0;
    }
    else if(sender() == ui->pushButton_job_jointcoordi_mid){
        speed = 1;
    }
    else if(sender() == ui->pushButton_job_jointcoordi_high){
        speed = 2;
    }
    else{
        return;
    }

    nrobo->setTeachSpeed(speed);
}

void job_teach_jointcoordi::on_pushButton_job_jointcoordi_inch_jog_mode_clicked(){

    dlg_messagebox msg;

    if(!system->isServo()){
        msg.msgInfo(MSG_FORBID,"critical","Servo is turned off..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Manual Mode!");
        msg.exec();
        return;
    }

    if(ui->pushButton_job_jointcoordi_inch_jog_mode->isChecked())
        nrobo->setInchingOn(true);
    else
        nrobo->setInchingOn(false);

}

void job_teach_jointcoordi::inchingEdit(){

    dlg_messagebox msg;
    dlg_number dlg;
    float inchingStep;
    int speed = nrobo->getTeachSpeed();

    dlg.move(MainWindow::getInstance()->
                 mapToGlobal(QPoint(110,115)));

    if(dlg.exec() == dlg_messagebox::Accepted){
        inchingStep = dlg.getFValue();

        if(sender() == ui->btn_inching_edit_angle){
            if((-INCHING_DEG_LIMIT <= inchingStep) && (inchingStep <= INCHING_DEG_LIMIT))
            {
                nrobo->setInchingStepAngular(speed,inchingStep);
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Out of inching deg range :\n-%1~%1").arg(INCHING_DEG_LIMIT));
                msg.exec();
                return;
            }
        }
        else{
            if((-INCHING_MM_LIMIT <= inchingStep)&&(inchingStep <= INCHING_MM_LIMIT))
            {
                nrobo->setInchingStep(speed,inchingStep);
            }
            else
            {
                msg.msgInfo(MSG_FORBID,"critical",tr("Out of inching mm range :\n-%1~%1").arg(INCHING_MM_LIMIT));
                msg.exec();
                return;
            }
        }
    }
    else return;
}
