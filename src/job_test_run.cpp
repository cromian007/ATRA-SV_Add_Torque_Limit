#include <unistd.h>
#include <QDebug>

#include "job_test_run.h"
#include "ui_job_test_run.h"
#include "dlg_program.h"
#include "dlg_number.h"
#include "mainwindow.h"
#include "dlg_messagebox.h"


static int cur_task = 0;

//-------------------------------------------------------------------------

RunStepModel::RunStepModel(QObject *parent) : QAbstractTableModel(parent){
    /* step list color */
    s_crStepFg = QColor(255, 255, 255);
    s_crStepBg = QColor(128, 128, 128);
    s_crStepPlanBg = QColor(255, 163, 26);

    /* step line number color */
    s_crStepLineNumberFg = QColor(255, 255, 255);
    s_crStepLineNumberBg = QColor(0, 34, 102);

    /* step moving icon */
    m_iconRobot.load(":/icon/resource/arrow_2.png");
    m_iconRobot = m_iconRobot.scaled(QSize(30,25), Qt::IgnoreAspectRatio);

    planStep = 0;
    moveStep = 0;
}

QModelIndex RunStepModel::planIndex(){
    if(planStep < 0){
        return QModelIndex();
    }

    return index(planStep, 0);
}

QString RunStepModel::getPrgName(){
    QStringList prgStacks;
    QString prgName;

    nrobo->getCurProgramStack(cur_task, prgStacks);

    if(prgStacks.isEmpty()){
        prgName = nrobo->getCurProgramName(cur_task);
    }
    else{
        prgName = prgStacks.last();
    }

    return prgName;
}

void RunStepModel::regen(){
    beginResetModel();

    QString prgName = getPrgName();

    if(prgName.toInt() >= 0){
        nrobo->getProgramSteps(prgName, steps[cur_task]);
    }

    endResetModel();
}

void RunStepModel::updateMarkedIndex(){
    int curStep = -1;
    int curStep_R = -1;

    emit dataChanged(index(planStep, 0), index(moveStep, 1));

    if(nrobo->getRunningStepIndex(cur_task, &curStep_R, &curStep) == CN_ERR_NONE){
        moveStep = curStep_R - 1;
        planStep = curStep - 1;

        emit dataChanged(index(planStep, 0), index(moveStep, 1));
    }
}

int RunStepModel::rowCount(const QModelIndex &) const{
     return steps[cur_task].size();
}

int RunStepModel::columnCount(const QModelIndex &) const{
    return 2;
}

QVariant RunStepModel::data(const QModelIndex &index, int role) const{
    QVariant retVal = QVariant();
    int row = index.row();
    int col = index.column();

    switch(role){
        case Qt::DisplayRole:
            if(col == 0){
                retVal = QString::number(row + 1);
            }
            else if(col == 1){
                retVal = steps[cur_task][row];
            }
            break;

        case Qt::DecorationRole:
            if((col == 0) && (row == moveStep) && (cur_task == 0)){
                retVal = m_iconRobot;
            }
            break;

        case Qt::BackgroundRole:
            if(col == 0){
                retVal = s_crStepLineNumberBg;
            }
            else if((col == 1) && (row == planStep)){
                retVal = s_crStepPlanBg;
            }
            else{
                retVal = s_crStepBg;
            }
            break;

        case Qt::TextColorRole:
            if(col == 0){
                retVal = s_crStepLineNumberFg;
            }
            else{
                retVal = s_crStepFg;
            }
            break;

        case Qt::TextAlignmentRole:
            if(col == 0){
                retVal = (unsigned int)(Qt::AlignRight | Qt::AlignVCenter);
            }
            break;

        default:
            break;
    }

    return retVal;
}

//=================================================================

job_test_run* job_test_run::m_pInstance = NULL;

job_test_run* job_test_run::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new job_test_run();
    }

    return m_pInstance;
}

job_test_run::job_test_run(QWidget *parent) :
        QWidget(parent),
        ui(new Ui::job_test_run),
        system(SystemStatus::getInstance()){
    ui->setupUi(this);

    initTable();
    initPbts();

    ui->lineEdit_job_test_run_cycle->setFocusPolicy(Qt::NoFocus);
    ui->lineEdit_job_test_run_prgname->setFocusPolicy(Qt::NoFocus);

//    onStateChange(system->getMacroSt());
//    connect(system, SIGNAL(macroStChanged(MACRO_STATUS)), this, SLOT(onStateChange(MACRO_STATUS)));

    //----------------timer ------------------------------------
    m_timer = new QTimer(this);

    connect(m_timer, SIGNAL(timeout()), this, SLOT(onTimer()));
}

job_test_run::~job_test_run(){
    delete ui;
}

void job_test_run::initTable(){
    model = new RunStepModel(this);

    ui->tableView_job_test_run->setModel(model);
    ui->tableView_job_test_run->setShowGrid(false);
    ui->tableView_job_test_run->horizontalHeader()->setVisible(false);
    ui->tableView_job_test_run->verticalHeader()->setVisible(false);
    ui->tableView_job_test_run->setColumnWidth(0, 40);
    ui->tableView_job_test_run->setColumnWidth(1, 500);
    ui->tableView_job_test_run->setSelectionMode(QTableView::SingleSelection);
}

void job_test_run::initPbts(){
    ui->pushButton_job_test_stepRun->setText("Next\nStep RUN");
    ui->pushButton_job_test_Bsteprun->setText("Prev\nStep RUN");
    ui->pushButton_job_test_run_stop->setIcon(
                                    QIcon(":/icon/resource/stop.png"));
    ui->pushButton_job_test_run_stop->setIconSize(QSize(25, 25));

    connect(ui->pushButton_job_test_stepRun, SIGNAL(clicked()),
            this, SLOT(stepRun()));
    connect(ui->pushButton_job_test_Bsteprun, SIGNAL(clicked()),
            this, SLOT(stepRun()));
    connect(ui->pbtAbort, SIGNAL(clicked(bool)), this, SLOT(onAbort()));
}

void job_test_run::regenProgramSteps(){
    model->regen();
    model->updateMarkedIndex();

    ui->lineEdit_job_test_run_prgname->setText(model->getPrgName());
}

void job_test_run::showEvent(QShowEvent *){
    regenProgramSteps();
    m_timer->start(100);
}

void job_test_run::hideEvent(QHideEvent *){
    m_timer->stop();
}

void job_test_run::onTimer(){
    switch(cur_task){
        case 0:
            ui->btn_tasktoggle->setText("MAIN");
            break;

        case 1:
            ui->btn_tasktoggle->setText("SUB");
            break;

        default:
            ui->btn_tasktoggle->setText("UNKNOWN");
    }

//    ui->tableView_job_test_run->scrollTo(model->planIndex());
    ui->lineEdit_job_test_run_CurCycle->setText(tr("%1")
                                    .arg(nrobo->getCurProgramCycle(cur_task)));

    int planedCycle = nrobo->getProgramRunCount(cur_task);

    if(planedCycle == 0){
        planedCycle = -1;
        nrobo->setProgramRunCount(cur_task, planedCycle);
    }

    if(planedCycle < 0){
        ui->lineEdit_job_test_run_cycle->setText("INF");
    }
    else{
        ui->lineEdit_job_test_run_cycle->setText(tr("%1").arg(planedCycle));
    }

    ui->lineEdit_job_test_run_status_speed->setText(tr("%1 %")
                             .arg(nrobo->getOverrideSpeed()));

    if(nrobo->getTaskStatus(cur_task) == CNR_TASK_RUNNING){
        regenProgramSteps();
    }

    onStateChange(system->getSystemStatus().running[cur_task]);
}

void job_test_run::on_pushButton_job_test_run_open_clicked(){
    dlg_messagebox msg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_AUTO){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
        msg.exec();
        return;
    }

    dlg_program dlg;

    dlg.move(MainWindow::getInstance()->mapToGlobal(QPoint(120,105)));

    if(dlg.exec() == dlg_program::Accepted){
        QString program = dlg.getSelectedProgram();
#ifdef DEF_TYPE_LIB
        nrobo->setCurProgram(cur_task, program, -1, false);
#else
    nrobo->setCurProgram(cur_task, program, -1);
#endif
        regenProgramSteps();
    }
}

void job_test_run::stepRun(){
    dlg_messagebox msg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

    if(system->getMode() != TEACH_AUTO){
        msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
        msg.exec();
        return;
    }

    if(!system->isServo()){
        msg.msgInfo(MSG_FORBID, "critical", "Servo is turned off..");
        msg.exec();
        return;
    }

    if(sender() == ui->pushButton_job_test_stepRun){
        nrobo->runNxtStep(cur_task);
    }
    else{
        nrobo->runBackStep(cur_task);
    }
}

void job_test_run::on_pushButton_job_test_run_runNpause_clicked(){
    QString progName;
    dlg_messagebox msg;

    //2024_10_31_shha
    if(!system->isHome())
    {
        msg.msgInfo(MSG_FORBID, "error", "Move to Home\nbefore run..");
        msg.exec();
        return;
    }

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

    if(cur_task == 0)
    {
        if(system->getMode() != TEACH_AUTO){
            msg.msgInfo(MSG_FORBID, "critical", "Switch to Auto Mode");
            msg.exec();
            return;
        }

        if(!system->isServo()){
            msg.msgInfo(MSG_FORBID, "critical", "Servo is turned off..");
            msg.exec();
            return;
        }
    }

    switch(system->getSystemStatus().running[cur_task])
    {
        case MACRO_READY:
            progName = nrobo->getCurProgramName(cur_task);

            if(progName.length() <= 0)
            {
                msg.msgInfo(MSG_FORBID, "critical", "Please select the program");
                msg.exec();

                return;
            }
            else
            {
                nrobo->executeProgram(cur_task, progName, nrobo->getProgramRunCount(cur_task));
            }
            break;

        case MACRO_RUNNING:
            nrobo->holdProgram(cur_task);
            break;

        case MACRO_PAUSE:
            nrobo->continueProgram(cur_task);
            break;

        default:
            msg.msgInfo(MSG_FORBID, "critical", "Check connection or login");
            msg.exec();
            return;
    }
}

void job_test_run::on_pushButton_job_test_run_stop_clicked(){
    coreProgStop(cur_task);
}


void job_test_run::on_pushButton_job_test_run_speed_clicked(){
    dlg_messagebox msg;
    dlg_number dlg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

//    dlg.move(MainWindow::getInstance()->
//             mapToGlobal(QPoint(110,115)));
    dlg.autoPosition(qobject_cast<QPushButton*>(sender()));
    dlg.setWindowTitle("SPEED");

    if(dlg.exec() == dlg_number::Accepted){
        float fVal = dlg.getFValue();
        unsigned int uiVal = fVal;

        if(fVal != uiVal){
            msg.msgInfo(MSG_FORBID, "critical", "Please input the Intager");
            msg.exec();
            return;
        }

        if(((uiVal < 5) || (uiVal > 100))){
            msg.msgInfo(MSG_FORBID, "critical",
                    "Override Speed Range :\n5% ~ 100%");
            msg.exec();
            return;
        }

//        nrobo->setSpeed(uiVal);
        coreSetSpeed(uiVal);
    }
}

void job_test_run::on_pushButton_job_test_run_cycle_clicked(){
    dlg_messagebox msg;
    dlg_number dlg;

    if(!system->isLock()){
        msg.msgInfo(MSG_FORBID, "critical", "Unauthorized..");
        msg.exec();
        return;
    }

//    dlg.move(MainWindow::getInstance()->
//             mapToGlobal(QPoint(110,115)));
    dlg.autoPosition(qobject_cast<QPushButton*>(sender()));
    dlg.setWindowTitle("CYCLE");

    if(dlg.exec() == dlg_number::Accepted){
        float fVal = dlg.getFValue();
        int iVal = fVal;

        if(fVal != iVal){
            msg.msgInfo(MSG_FORBID, "critical", "Please input the Intager");
            msg.exec();
            return;
        }

        if(iVal < 1){
            iVal = -1;
        }

        nrobo->setProgramRunCount(cur_task, iVal);
    }
}

void job_test_run::onStateChange(const MACRO_STATUS &macroStatus){
    switch(macroStatus){
        case MACRO_RUNNING:
            ui->pushButton_job_test_run_runNpause->setIcon(
                            QIcon(":/icon/resource/pause.png"));
            ui->pushButton_job_test_run_runNpause->
                                setIconSize(QSize(25, 25));

            ui->pushButton_job_test_run_open->setEnabled(false);
            ui->pushButton_job_test_run_cycle->setEnabled(false);
            ui->pushButton_job_test_stepRun->setEnabled(false);
            ui->pushButton_job_test_Bsteprun->setEnabled(false);
            ui->pbtAbort->setEnabled(true);
            break;

        default:
            ui->pushButton_job_test_run_runNpause->setIcon(
                            QIcon(":/icon/resource/play.png"));
            ui->pushButton_job_test_run_runNpause->
                                setIconSize(QSize(25, 25));

            ui->pushButton_job_test_run_open->setEnabled(true);
            ui->pushButton_job_test_run_cycle->setEnabled(true);
            ui->pushButton_job_test_stepRun->setEnabled(true);
            ui->pushButton_job_test_Bsteprun->setEnabled(true);
            ui->pbtAbort->setEnabled(false);
    }
}

void job_test_run::on_btn_tasktoggle_clicked(){
    if(++cur_task == DEF_NUM_MACRO_THREAD){
        cur_task = 0;
    }

    regenProgramSteps();
}

void job_test_run::onAbort(){
//    nrobo->abortProgram(cur_task);
    nrobo->setProgramRunCount(cur_task, 1);
}

