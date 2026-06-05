#include "CManagerINIWidget.h"
#include "ui_CManagerINIWidget.h"

CTableManager TableData;
TABLE_SINGULAR tblSingular;
TABLE_MAIN_SPEED_LEVEL tblMainSpeedLevel; //2025_01_23_shha SpeedTable


/****************************************************
 *CManagerINIWidget
 ****************************************************/
CManagerINIWidget::CManagerINIWidget(QWidget *parent) : QWidget(parent), ui(new Ui::CManagerINIWidget)
{
    qDebug()<<Q_FUNC_INFO<<"Start";

    ui->setupUi(this);
    InitMenu();
    InitConnect();

    qDebug()<<Q_FUNC_INFO<<"End";
}

void CManagerINIWidget :: InitMenu()
{
    //tab title
    ui->textEditTitle->setFrameStyle(QFrame::NoFrame);                                          //without outline
    ui->textEditTitle->setFontWeight(QFont::Bold);
    ui->textEditTitle->unsetCursor();
    ui->textEditTitle->setFontPointSize(20);
    ui->textEditTitle->setText("PROTECT SINGULAR");

    ui->ReturnBtn->setText("REFRASH");
    ui->EditBtn->setText("EDIT");
    ui->SaveBtn->setText("SAVE");

    InitTable();            // 파라미터 개수에 맞게 테이블(표) 생성
    InitData(0);            // 생성된 테이블에 데이터 입력
    InitData(1);            // 생성된 테이블에 데이터 입력
}

void CManagerINIWidget :: InitConnect()
{
    connect( ui->ReturnBtn, SIGNAL(clicked()),              this, SLOT( onHandleButtons()) );          //return data
    connect( ui->EditBtn,   SIGNAL(clicked()),              this, SLOT( onHandleButtons()) );
    connect( ui->SaveBtn,   SIGNAL(clicked()),              this, SLOT( onHandleButtons()) );
    connect( ui->tabWidget,  SIGNAL(currentChanged(int)),    this, SLOT( slDisplayTitle(int)));
}

void CManagerINIWidget::InitTable()
{

    //tab 0 : Singular
    MakeSingularTable();

    //tab 1 : MainSpeed Table
    MakeMainSpeedTable();

}

void CManagerINIWidget::EditIni()
{
    if( ui->tabWidget->currentIndex() == 0 )
        EditSingular();
    else if( ui->tabWidget->currentIndex() == 1 )
        EditMainSpeedTable();
}

void CManagerINIWidget::SaveIni()
{
    bool ret;
    int index;
    QMessageBox msg;

    index = ui->tabWidget->currentIndex();

    //
    if( index == 0 )        ret = saveSingular();
    else if( index == 1 )   ret = saveMainSpeedTable(); //2025_01_23_shha SpeedTable
    //

    InitData(index);
    if(ret==true)
    {
        //msg.setGeometry(200, 200, 300, 300);
        msg.setGeometry(width() / 2.0, height() / 2.0, msg.width(), msg.height());
        msg.setWindowTitle("Edit Para");
        msg.setText("     Save Complete!     ");
        msg.exec();
    }
}

void CManagerINIWidget::onHandleButtons()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());

    if(btn==ui->ReturnBtn)          InitData( ui->tabWidget->currentIndex() );
    else if(btn == ui->EditBtn)     EditIni();
    else if(btn == ui->SaveBtn)     SaveIni();
}

void CManagerINIWidget :: slDisplayTitle(int index)
{
    //index = ui->tabWidget->currentIndex();
    switch (index)
    {        
        case 0 : ui->textEditTitle->setText("PROTECT SINGULAR"); break;
        case 1 : ui->textEditTitle->setText("MAIN SPEED TABLE"); break; //2025_01_23_shha SpeedTable
    }

}

void CManagerINIWidget::InitData(int index)
{
    qDebug("%s >>>>>>>>>>>> index %d", Q_FUNC_INFO, index);
    switch(index)
    {
        case 0 : InitSingularTable();   break; //tab 0 : Singular
        case 1 : InitMainSpeedTable();  break; //2025_01_23_shha SpeedTable
    }

}


//====================Tab 0 : SINGULAR TABLE====================//
void CManagerINIWidget::MakeSingularTable()
{
    int count, i;

    count  = tblSingular.para_cnt;
    ui->ProtectTableWidget->setRowCount(count);
    ui->tabWidget->setTabText(0, "SINGULAR");//tab_index, String

    for(i=0; i < count ; i++)
    {
        ui->ProtectTableWidget->setItem(i,0, new QTableWidgetItem( " ") );  //para name
        ui->ProtectTableWidget->setItem(i,1, new QTableWidgetItem( " ") );  //para val
        ui->ProtectTableWidget->setItem(i,2, new QTableWidgetItem( " ") );  //para val
    }

    //ui->ProtectTableWidget->resizeColumnsToContents();                                        // 각 column 사이즈에 맞기 조절
    //ui->ProtectTableWidget->resizeColumnToContents(0);                                        // sellect column 사이즈에 맞기 조절
    //ui->ProtectTableWidget->frameWidth();
    ui->ProtectTableWidget->setColumnWidth(0, 150);   //0
    ui->ProtectTableWidget->setColumnWidth(1, 150);  //1
    ui->ProtectTableWidget->horizontalHeader()->setStretchLastSection(true);                    // 마지막 colums 사이즈를 table 프레임에 맞게 조절

    ui->ProtectTableWidget->horizontalHeader()->setSelectionMode(QAbstractItemView::NoSelection);
    ui->ProtectTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);                // Row 단위 선택
    ui->ProtectTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);               // 단일 선택
    ui->ProtectTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);                 // 셀 edit 금지
    ui->ProtectTableWidget->verticalHeader()->setHidden(true);

}

void CManagerINIWidget::InitSingularTable()
{

    //para init
    TableData.InitParaSingular();

    for(int i=0; i < tblSingular.para_cnt ; i++)
    {
        ui->ProtectTableWidget->item(i, 0)->setText( tblSingular.SubCategory[i] );   // para name
        ui->ProtectTableWidget->item(i, 1)->setText( tblSingular.Old_para_val[i] );   //para val : float
        ui->ProtectTableWidget->item(i, 2)->setText(tblSingular.Remarks[i]);          //remarks(비고)
    }

}

void CManagerINIWidget :: EditSingular()
{
    //QMessageBox Select;
    dlg_number dlg;
    QMessageBox msg;
    QStringList ArmLeng;

    float arm;
    float tmp, min, max;
    bool flag;
    int sel_row, ret;

    if( (sel_row = ui->ProtectTableWidget->currentRow()) < 0)   return;

    if(robot_info.robotConfig.contains(DEF_CONF_ARM_LENGTH))    //"CPARAM_L"
    {
        ArmLeng = robot_info.robotConfig[DEF_CONF_ARM_LENGTH];
        arm = ArmLeng.back().toFloat();
    }
    else if(robot_info.robotConfig.contains("CPARAM_L1"))       //"CPARAM_L1"
    {
        ArmLeng = robot_info.robotConfig["CPARAM_L1"];
        arm = ArmLeng.back().toFloat();
    }
    else
    {
        qDebug()<<Q_FUNC_INFO << "not data";
        arm = 300;
    }

    if( tblSingular.ValType[sel_row] == BOOL)
    {
        //msg.setGeometry(300, 300, 400, 300);
        msg.setGeometry(width() / 2.0, height() / 2.0, msg.width(), msg.height());
        msg.setWindowTitle("Edit Protect Singular");
        msg.setText("     Select True or False     ");
        msg.addButton(QMessageBox::Yes);
        msg.button(QMessageBox::Yes)->setText("true");
        //
        msg.addButton(QMessageBox::No);
        msg.button(QMessageBox::No)->setText("false");
        ret = msg.exec();

        if(ret == QMessageBox::Yes) //if(flag)
            tblSingular.Cur_para_val[sel_row] = "true";
        else
            tblSingular.Cur_para_val[sel_row] = "false";

        ui->ProtectTableWidget->item(sel_row, 1)->setText(tblSingular.Cur_para_val[sel_row]);
    }
    else
    {
        ret = dlg.exec();
        if(!ret) return;

        tmp = fabs( dlg.getFValue() );
        switch(sel_row)
        {
            //R Limit : min, max
            case 1: case 2:
            min = SINGULARITY;
            max = (arm*2)-5; //1050.0;;
            break;

            //T Limit : min, max
            case 4: case 5:
            min = 5.0;
            max = 175.0;
            break;
        }

        if( (tmp < min) || (tmp > max) )
        {
            msg.setText("Out of setting range");
            //msg.setGeometry(300, 100, 150, 50);
            msg.setGeometry(width() / 2.0, height() / 2.0, msg.width(), msg.height());
            msg.exec();
            return;
        }

        tblSingular.Cur_para_val[sel_row] = QString :: number( (double)tmp);
        ui->ProtectTableWidget->item(sel_row, 1)->setText(tblSingular.Cur_para_val[sel_row]);   //  (sel_row, sel_col, tmp);
    }

}

bool CManagerINIWidget :: saveSingular()
{
    robot_info.bProtectRLimitEnable = QVariant(tblSingular.Cur_para_val[0]).toBool();
    robot_info.RLimit[0] = tblSingular.Cur_para_val[1].toFloat();    //min
    robot_info.RLimit[1] = tblSingular.Cur_para_val[2].toFloat();    //max

    robot_info.bProtectTLimitEnable = QVariant(tblSingular.Cur_para_val[3]).toBool();
    robot_info.TLimit[0] = tblSingular.Cur_para_val[4].toFloat();    //min
    robot_info.TLimit[1] = tblSingular.Cur_para_val[5].toFloat();    //max

#ifdef PROTECT_SINGULAR
    gINIProtectSingular.SaveIniFile(gPath.GetIniProtectSingularFilePath(), gPath.GetIniProtectSingularFileName(), true);
#endif

    TableData.InitParaSingular();

    return true;
}

//====================Tab 1 : ====================//
//2025_01_23_shha SpeedTable
void CManagerINIWidget :: MakeMainSpeedTable()
{
    int count, i;

    count  = tblMainSpeedLevel.para_cnt;
    ui->tblMainSpeed->setRowCount(count);
    ui->tabWidget->setTabText(1, "MainSpeed");//tab_index, String

    for(i=0; i < count ; i++)
    {
        ui->tblMainSpeed->setItem(i,0, new QTableWidgetItem( " ") );  //para name
        ui->tblMainSpeed->setItem(i,1, new QTableWidgetItem( " ") );  //para val
        ui->tblMainSpeed->setItem(i,2, new QTableWidgetItem( " ") );  //para val
    }

    //ui->tblMainSpeed->resizeColumnsToContents();                                        // 각 column 사이즈에 맞기 조절
    //ui->tblMainSpeed->resizeColumnToContents(0);                                        // sellect column 사이즈에 맞기 조절
    //ui->tblMainSpeed->frameWidth();
    ui->tblMainSpeed->setColumnWidth(0, 150);   //0
    ui->tblMainSpeed->setColumnWidth(1, 150);  //1
    ui->tblMainSpeed->horizontalHeader()->setStretchLastSection(true);                    // 마지막 colums 사이즈를 table 프레임에 맞게 조절

    ui->tblMainSpeed->horizontalHeader()->setSelectionMode(QAbstractItemView::NoSelection);
    ui->tblMainSpeed->setSelectionBehavior(QAbstractItemView::SelectRows);                // Row 단위 선택
    ui->tblMainSpeed->setSelectionMode(QAbstractItemView::SingleSelection);               // 단일 선택
    ui->tblMainSpeed->setEditTriggers(QAbstractItemView::NoEditTriggers);                 // 셀 edit 금지
    ui->tblMainSpeed->verticalHeader()->setHidden(true);
}

void CManagerINIWidget :: InitMainSpeedTable()
{
    //para init
    TableData.InitMainSpeedTable();

    for(int i=0; i < tblMainSpeedLevel.para_cnt ; i++)
    {
        ui->tblMainSpeed->item(i, 0)->setText( tblMainSpeedLevel.SubCategory[i] );   // para name
        ui->tblMainSpeed->item(i, 1)->setText( tblMainSpeedLevel.Old_para_val[i] );   //para val : float
        ui->tblMainSpeed->item(i, 2)->setText( tblMainSpeedLevel.Remarks[i]);          //remarks(비고)
    }
}

void CManagerINIWidget :: EditMainSpeedTable()
{
    //QMessageBox Select;
    dlg_number dlg;
    QMessageBox msg;
    QStringList ArmLeng;

    float arm;
    float tmp, min, max;
    bool flag;
    int sel_row, ret;

    if( (sel_row = ui->tblMainSpeed->currentRow()) < 0)   return;

    ret = dlg.exec();
    if(!ret) return;

    tmp = fabs( dlg.getFValue() );
    tblMainSpeedLevel.Cur_para_val[sel_row] = QString :: number( (int)tmp);
    ui->tblMainSpeed->item(sel_row, 1)->setText(tblMainSpeedLevel.Cur_para_val[sel_row]);   //  (sel_row, sel_col, tmp);
}

bool CManagerINIWidget :: saveMainSpeedTable()
{
    robot_info.MainSpeedTable[LOW_SPEED] = (int)tblMainSpeedLevel.Cur_para_val[0].toFloat();    //Low Speed
    robot_info.MainSpeedTable[MID_SPEED] = (int)tblMainSpeedLevel.Cur_para_val[1].toFloat();     //Mid Speed
    robot_info.MainSpeedTable[HIGH_SPEED] = (int)tblMainSpeedLevel.Cur_para_val[2].toFloat();     //High Speed

#ifdef PROTECT_SINGULAR
    gINIMainSpeedTable.SaveIniFile(gPath.GetIniMainSpeedTableFilePath(), gPath.GetIniMainSpeedTableFileName(), true);
#endif

    TableData.InitMainSpeedTable();

    return true;
}
//end 2025_01_23_shha SpeedTable
//...

CManagerINIWidget::~CManagerINIWidget()
{
    delete ui;
}

/******************************************************************************
 ****************************** CTableManager *********************************
 *****************************************************************************/
CTableManager :: CTableManager()
{

}

void CTableManager::InitPara()
{
    InitParaSingular();
    InitMainSpeedTable(); //2025_01_23_shha SpeedTable
}

//tab 0
void CTableManager :: InitParaSingular()
{
    //R Limit
    QStringList ArmLeng;
    float arm;

    if(robot_info.robotConfig.contains(DEF_CONF_ARM_LENGTH))    //"CPARAM_L"
    {
        ArmLeng = robot_info.robotConfig[DEF_CONF_ARM_LENGTH];
        arm = ArmLeng.back().toFloat();
    }
    else if(robot_info.robotConfig.contains("CPARAM_L1"))       //"CPARAM_L1"
    {
        ArmLeng = robot_info.robotConfig["CPARAM_L1"];
        arm = ArmLeng.back().toFloat();
    }
    else
    {
        qDebug()<<Q_FUNC_INFO << ">>>>>>>>>>> not data";
        arm = 300;
    }

    tblSingular.Remarks[1] = "Minimum value that can be set : " + QString :: number(SINGULARITY);
    tblSingular.Remarks[2] = "Maximum value that can be set : " + QString :: number( (arm*2) - 5);

    tblSingular.Old_para_val[0] = tblSingular.Cur_para_val[0] = QVariant(robot_info.bProtectRLimitEnable).toString();    //"1";
    tblSingular.Old_para_val[1] = tblSingular.Cur_para_val[1] = QString::number((double) robot_info.RLimit[0]);        //double to string
    tblSingular.Old_para_val[2] = tblSingular.Cur_para_val[2] = QString::number((double) robot_info.RLimit[1]);        //double to string

    //Tool Limit
    tblSingular.Remarks[4] = "Minimum value that can be set : " + QString :: number(5) ;
    tblSingular.Remarks[5] = "Maximum value that can be set : " + QString :: number(175) ;

    tblSingular.Old_para_val[3] = tblSingular.Cur_para_val[3] = QVariant(robot_info.bProtectTLimitEnable).toString();
    tblSingular.Old_para_val[4] = tblSingular.Cur_para_val[4] = QString::number((double) robot_info.TLimit[0]);        //double to string
    tblSingular.Old_para_val[5] = tblSingular.Cur_para_val[5] = QString::number((double) robot_info.TLimit[1]);        //double to string
    qDebug()<<Q_FUNC_INFO<<"end >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>";
}

//tab 1
//2025_01_23_shha SpeedTable
void CTableManager :: InitMainSpeedTable()
{
    tblMainSpeedLevel.Remarks[0] = "Set the data to be used at Low Speed";
    tblMainSpeedLevel.Remarks[1] = "Set the data to be used at Middle Speed";
    tblMainSpeedLevel.Remarks[2] = "Set the data to be used at High Speed";


    tblMainSpeedLevel.Old_para_val[0] = tblMainSpeedLevel.Cur_para_val[0] = QString :: number(robot_info.MainSpeedTable.value(LOW_SPEED));   //low speed;
    tblMainSpeedLevel.Old_para_val[1] = tblMainSpeedLevel.Cur_para_val[1] = QString :: number(robot_info.MainSpeedTable.value(MID_SPEED));        //mid
    tblMainSpeedLevel.Old_para_val[2] = tblMainSpeedLevel.Cur_para_val[2] = QString :: number(robot_info.MainSpeedTable.value(HIGH_SPEED));        //high
}
//end 2025_01_23_shha SpeedTable
//

CTableManager :: ~CTableManager()
{

}
