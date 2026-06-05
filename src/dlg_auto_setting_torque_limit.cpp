#include "dlg_auto_setting_torque_limit.h"
#include "ui_dlg_auto_setting_torque_limit.h"


Auto_Setting_Torque_Limit::Auto_Setting_Torque_Limit(int station, QWidget *parent) :
    QDialog(parent),
    m_nStation(station),
    m_strTolerance("1.5"),
    ui(new Ui::Auto_Setting_Torque_Limit)
{
    ui->setupUi(this);
    Initialize();
}

Auto_Setting_Torque_Limit::~Auto_Setting_Torque_Limit()
{
    delete ui;
}

void Auto_Setting_Torque_Limit :: InitDisp()
{
    //===============================
    //QLabel
    //===============================
    ui->label_Station->setText(QString("STATION : %1").arg(m_nStation));
    ui->label_Program->setText(QString("Program : -"));
    ui->label_Cycle->setText(QString("Cycle : -"));
    ui->label_Speed->setText(QString("Speed : %1").arg(nrobo->getOverrideSpeed()));

    //==========================
    //QLineEdit
    //==========================
    ui->line_Tolerance->setText(m_strTolerance);

    //==========================
    //QTableWidget
    //==========================
    m_TableTrq->setColumnCount(5);
    m_TableTrq->setRowCount(7);
    m_TableTrq->setSpan(0,3,1,2);
    m_TableTrq->setSpan(0,1,1,2);

    m_TableTrq->horizontalHeader()->hide();
    m_TableTrq->verticalHeader()->hide();

    m_TableTrq->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    m_TableTrq->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
    m_TableTrq->verticalHeader()->setResizeMode(QHeaderView::Stretch);

    //==========================
    //QLayout
    //==========================
    m_LayoutTable->setContentsMargins(0, 0, 0, 0);
    m_LayoutTable->setSpacing(0);
    m_LayoutTable->addWidget(m_TableTrq);

    qDebug("%s >>> m_LayoutTable Size >>> %d, %d", Q_FUNC_INFO, m_LayoutTable->sizeHint().width(), m_LayoutTable->sizeHint().height());
    qDebug("%s >>> m_TableTrq Size >>> %d, %d", Q_FUNC_INFO, m_TableTrq->size().width(), m_TableTrq->size().height());
}

void Auto_Setting_Torque_Limit :: InitConnect()
{

    connect(ui->btn_Select, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_Cancel, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_Confirm, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_Start, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_Up, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_Down, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(m_tmTimer, SIGNAL(timeout()), this, SLOT(OnTimeer()));

}

void Auto_Setting_Torque_Limit :: Initialize()
{
    m_TableTrq = new QTableWidget(ui->frame);
    m_tmTimer = new QTimer(this);
    m_LayoutTable = new QVBoxLayout(ui->frame);

    InitDisp();
    InitConnect();
}

void Auto_Setting_Torque_Limit :: Confirm()
{



}

void Auto_Setting_Torque_Limit :: OnBtnClicked()
{
    if( QPushButton* btn = qobject_cast<QPushButton*>(sender()) )
    {
        if(btn == ui->btn_Cancel)
        {
            reject();
            return;
        }
        else if(btn == ui->btn_Confirm)
        {
            accept();
            m_bSelFile=true;
            return;
        }
        else if(btn == ui->btn_Down)
        {
            if(m_nPage <=0)
            {
                m_nPage=0;
            }
            else
            {
                m_nPage--;
            }

        }
        else if(btn == ui->btn_Up)
        {
            if(m_nPage >= 4)
            {
                m_nPage=4;
            }
            else
            {
                m_nPage++;
            }
        }
        else if(btn == ui->btn_Start)
        {
            m_tmTimer->start(1000);
#if 0
            dlg_messagebox msg;

            if(SystemStatus :: getInstance()->getMode() != TEACH_AUTO)
            {
                msg.msgInfo(MSG_ERROR, "Error", "Fail Not AUTO MODE");
                msg.exec();
                return;
            }
            else if(SystemStatus :: getInstance()->isRunning() == MACRO_RUNNING)
            {
                int ret = nrobo->holdProgram(0);
                if(ret!=0)
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail Program Stop");
                    msg.exec();
                    return;
                }
            }
            else if(SystemStatus :: getInstance()->isRunning()==MACRO_READY)
            {
                if(m_bSelFile!=true)
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail, File not selected");
                    msg.exec();
                    return;
                }

                if(SystemStatus :: getInstance()->isError())
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail, Error State");
                    msg.exec();
                    return;
                }

                if(SystemStatus :: getInstance()->isEmergency())
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail, EMS State");
                    msg.exec();
                    return;
                }

                if(!SystemStatus :: getInstance()->isServo())
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail, Servo is off");
                    msg.exec();
                    return;
                }

                if(!SystemStatus :: getInstance()->isHome())
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail, HOME flag is off");
                    msg.exec();
                    return;
                }

                if(!SystemStatus :: getInstance()->isSafePose())
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail, SAFE POSE flag is off");
                    msg.exec();
                    return;
                }

                int ret = nrobo->executeProgram(0, m_strProgramName,1);
                if(ret!=0)
                {
                    msg.msgInfo(MSG_ERROR, "Error", "Fail Program Run");
                    msg.exec();
                    return;
                }
                else
                {
                    m_tmTimer->start(100);
                }
            }
#endif

        }
        else if(btn == ui->btn_Select)
        {
            dlg_program prog;

            if(prog.exec() == QDialog :: Accepted)
            {
               m_strProgramName = prog.getSelectedProgram();
            }
        }

        UpdateStatus();
    }

}

void Auto_Setting_Torque_Limit :: UpdateTrqTable()
{




}

void Auto_Setting_Torque_Limit :: UpdateStatus()
{
    ui->label_Station->setText(QString("STATION : %1").arg(m_nStation));
    ui->label_Program->setText(QString("Program : %1").arg(m_strProgramName));

    if(SystemStatus :: getInstance()->isRunning())
    {
        ui->btn_Start->setText("STOP");
    }
    else
    {
        ui->btn_Start->setText("START");
    }

    //table
    UpdateTrqTable();

    qDebug() << Q_FUNC_INFO << ">>>" << ui->frame->layout() << ", " << m_LayoutTable;
    qDebug("%s >>> m_LayoutTable Size >>> %d, %d", Q_FUNC_INFO, m_LayoutTable->sizeHint().width(), m_LayoutTable->sizeHint().height());
    qDebug("%s >>> m_TableTrq Size >>> %d, %d", Q_FUNC_INFO, m_TableTrq->size().width(), m_TableTrq->size().height());

}
void Auto_Setting_Torque_Limit :: OnTimeer()
{
    UpdateStatus();
}
