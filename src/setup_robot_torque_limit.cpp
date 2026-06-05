#include "setup_robot_torque_limit.h"
#include "ui_setup_robot_torque_limit.h"



Setup_Robot_Torque_Limit::Setup_Robot_Torque_Limit(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Setup_Robot_Torque_Limit)
{
    ui->setupUi(this);
    Initialize();
}

Setup_Robot_Torque_Limit::~Setup_Robot_Torque_Limit()
{
    delete ui;
}


void Setup_Robot_Torque_Limit :: InitDisplay()
{
    QRect rect, rectFrame, rectTab;

    //========================
    //QTable
    //========================
    //table header hide
    m_TableTrq->horizontalHeader()->hide();
    m_TableTrq->verticalHeader()->hide();

    //add table
    m_TableTrq->setRowCount(7);
    m_TableTrq->setColumnCount(5);
    m_TableTrq->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    m_TableTrq->setSpan(0, 3, 1, 2);
    m_TableTrq->setSpan(0, 1, 1, 2);

    //axis no.
    for(int i=2; i < m_TableTrq->rowCount(); i++)
    {
        m_TableTrq->setItem(i, 0, new QTableWidgetItem(QString("J%1").arg(i-1)));
    }

    m_TableTrq->setItem(1, 1, new QTableWidgetItem(QString("MIN") ) );
    m_TableTrq->setItem(1, 2, new QTableWidgetItem(QString("MAX") ) );
    m_TableTrq->setItem(1, 3, new QTableWidgetItem(QString("MIN") ) );
    m_TableTrq->setItem(1, 4, new QTableWidgetItem(QString("MAX") ) );

    m_Layout = new QVBoxLayout(ui->frame);

    m_Layout->setContentsMargins(0,0,0,0);

    m_Layout->addWidget(m_TableTrq);
    m_TableTrq->horizontalHeader()->setResizeMode(QHeaderView::Stretch);
    m_TableTrq->verticalHeader()->setResizeMode(QHeaderView::Stretch);

    //
    m_TableTrq->setItem(0,0, new QTableWidgetItem("STATION"));
    m_TableTrq->setCellWidget(1,0, m_ComboStation);

    RefrashData();

    //ui->pushButton_job_station_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_up->setIcon(QIcon(":/icon/resource/down.png"));

    qDebug("%s >>>>Frame Size %d, %d", Q_FUNC_INFO, rectFrame.width(), rectFrame.height());
    qDebug("%s >>>>Table Size %d, %d", Q_FUNC_INFO, m_TableTrq->rect().width(), m_TableTrq->rect().height());


}

void Setup_Robot_Torque_Limit :: OnBtnClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());

    if(btn)
    {
        if(btn == ui->btn_up)
        {
            if(m_nPage >= 4)
            {
                m_nPage=4;
            }
            else
                m_nPage++;
        }
        else if(btn == ui->btn_down)
        {
            if(m_nPage <= 0)
            {
                m_nPage=0;
            }
            else
                m_nPage--;
        }
        else if(btn == ui->btn_set)
        {
            Auto_Setting_Torque_Limit dlg_setting(m_nStation);

            int ret = dlg_setting.exec();

            qDebug("%s, %s, %d >> ret %d", __FILE__, Q_FUNC_INFO, __LINE__, ret);

        }
        else if(btn == ui->btn_save)
        {

        }
        else if(btn == ui->btn_start)
        {

        }
    }

    RefrashData();

}

void Setup_Robot_Torque_Limit :: InitConnect()
{
    connect(ui->btn_up, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_down, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_set, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_save, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));
    connect(ui->btn_start, SIGNAL(clicked()), this, SLOT(OnBtnClicked()));

    connect(SystemStatus::getInstance(), SIGNAL(robotConfigLoaded(bool)), this, SLOT(OnLoadTorque(bool)));
}

void Setup_Robot_Torque_Limit::Initialize()
{
    //add combo
    m_ComboStation = new QComboBox;

   for(int i=0; i<20; i++)
   {
       m_ComboStation->addItem(QString("%1").arg(i+1));
   }

   m_ComboStation->setEditText("BOLD");

    //add table
    m_TableTrq = new QTableWidget(ui->frame);

    InitConnect();
    InitDisplay();

}



void Setup_Robot_Torque_Limit :: RefrashData()
{
    //table refrash
    for(int i=0; i < 2; i++)
    {
        m_TableTrq->setItem(0, i+1, new QTableWidgetItem(QString("%1%").arg( (i+1*m_nPage)*10 ) ) );
    }

}
