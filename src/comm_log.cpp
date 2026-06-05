#include "comm_log.h"
#include "ui_comm_log.h"

//2024_11_12_Shha
#include "clickablewidgets.h"
#include "dlg_number.h"
#define DEF_LISTCTRL_LINE_CNT 12
//end 2024_11_12_Shha

FileManageThread* FileManageThread::instance = NULL;
FileManageThread* FileManageThread::getInstance(){
    if(instance == NULL){
        instance = new FileManageThread();
    }
    return instance;
}

comm_log* comm_log::instance = NULL;
comm_log* comm_log::getInstance(){
    if(instance == NULL){
        instance = new comm_log();
    }

    return instance;
}

comm_log::comm_log(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::comm_log){

    ui->setupUi(this);

    pFileThread = FileManageThread::getInstance();

    isSDcard[0] = false;
    isSDcard[1] = true;

    pFileThread->logIndex[0] = 0;
    pFileThread->logIndex[1] = 0;

#ifndef DEF_LOG_SDCARD
    dirName = QApplication::instance()->applicationDirPath() + "/CommLog/";

    QDir dir(dirName);

    if(!dir.exists()){
        dir.mkpath(dirName);
    }
#else
    dirName = "/sdcard/logs/CommLog/";
    gqsSdName = "/dev";

    ckIsSDCard();
    ui->pbSendSD->hide();
#endif

    pFileThread->initLink(dirName);
    pFileThread->moveToThread(&thFileThread);

    connect(&thFileThread, SIGNAL(started()),pFileThread,SLOT(FileThreadStart()));
    connect(ui->comboBox, SIGNAL(currentIndexChanged(int)),this, SLOT(updateLog()));
    connect(ui->pbSendSD, SIGNAL(clicked(bool)), this, SLOT(sendToSD()));

    //241111 jylee
    SetEventEditLine(&ui->lineEdit_page_current);

    fnThreadManageStart();

    //241111 jylee
    m_nCurPage = 1;
}

comm_log::~comm_log(){
    delete ui;
}

//241111 jylee
void comm_log::SetEventEditLine(QLineEdit **body)
{
    addClickable(body);

    connect((*body), SIGNAL(clicked()), this, SLOT(on_Click_EditLine_CurPage()));
}

void comm_log::fnThreadManageStart(){
    thFileThread.start();
}

void comm_log::showEvent(QShowEvent *){
    updateCombo();
}

void comm_log::updateCombo(){
    QDir commDir(dirName);

    ui->comboBox->clear();
    ui->comboBox->addItem("     "); //2024_11_12_Shha
    ui->comboBox->addItems(commDir.entryList(QDir::Files, QDir::Name | QDir::Reversed));
}

bool comm_log::ckIsSDCard(){

    QDir dir(gqsSdName);
    dir.setPath(gqsSdName);

    if(dir.exists("mmcblk2p1")){
        isSDcard[0] = true;
    }
    else{
        isSDcard[0] = false;
    }

    if(isSDcard[0] != false){
        QDir dir("sdcard");
        dir.setPath("sdcard");

        if(!dir.exists(dirName)){
            dir.mkpath(dirName);
        }
    }

    if(isSDcard[0] != isSDcard[1]){
        emit sdStateChanged(isSDcard[0]);
    }

    isSDcard[1] = isSDcard[0];

    return isSDcard[0];
}

void comm_log::updateLog()
{
    //2024_11_07_shha
    if(nrobo->getServoOn()==true || nrobo->isMoving()==true)
    {
        ui->comboBox->setCurrentIndex(0);
        ui->listwidget->clear();
        ui->listwidget->addItem("Turn off the servo");
        return;
    }
    //end 2024_11_07_shha

    //ui->listwidget->clear();


    QFile logFile(dirName + ui->comboBox->currentText());

    int nPageCnt;
    int nPageMod;

    if(logFile.open(QFile::ReadOnly))
    {
        QStringList logList;
        QString lineStr = "";
        int startIndex = 0;

        ui->listwidget->clear();
#if 1
        //2024_11_12_shha
        QString strFileData;
        QTextStream in(&logFile);
        strFileData = in.readAll();
        //m_StrListLog = strFileData.split("\n", Qt::SkipEmptyParts); //개행으로 나누고, 빈줄은 삭제
        m_StrListLog = strFileData.split("\n"); //개행으로 나누고,
        m_StrListLog.removeAll("");             //빈줄은 삭제

        //241111 jylee
        nPageMod = m_StrListLog.size() % DEF_LISTCTRL_LINE_CNT;
        if(nPageMod == 0)   {   nPageCnt = (m_StrListLog.size() / DEF_LISTCTRL_LINE_CNT);       }
        else                {   nPageCnt = (m_StrListLog.size() / DEF_LISTCTRL_LINE_CNT) + 1;   }

        m_nCurPage = 1;
        m_nMaxPage = nPageCnt;

        ui->lineEdit_page_current->setText(QString::number(m_nCurPage));
        ui->lineEdit_page_max_count->setText(QString::number(m_nMaxPage));

        UpdateListData();
        //241111 End

#else
        while(!logFile.atEnd())
        {
            lineStr = logFile.readLine();

            if(lineStr.trimmed().size() > 0){
                logList.append(lineStr.trimmed());
            }

           //2024_11_07_shha
           //usleep(1000);
        }

        startIndex = logList.size() - DEF_MAX_LOG_SIZE;

        if(startIndex < 0){
            startIndex = 0;
        }

        for(int i=startIndex; i<logList.size(); i++){
            ui->listwidget->addItem(logList[i]);
        }
#endif

    }

    logFile.flush();
    logFile.close();

}

void comm_log::sendToSD(){

}

void comm_log::onWriteLog(const QString &log, const LOG_TYPE &type){

    QDateTime time = QDateTime::currentDateTime();
    QString logmsg = time.toString("yyyyMMdd-hh:mm:ss.zzz ");

    switch(type){
        case LOG_RX:
            logmsg.append("R : ");
            break;

        case LOG_TX:
            logmsg.append("S : ");
            break;

        case LOG_SYS:
            logmsg.append("[SYSTEM] : ");
            break;

        default :   ;
    }

    logmsg.append(log);
    logmsg.append('\n');

    if(logmsg.length() >= DEF_MAXLENGTH_LOG){
        logmsg = logmsg.left(DEF_MAXLENGTH_LOG - 2);
        logmsg.append("\n");
        logmsg.append("");
    }

    if( (pFileThread->logIndex[0]) != (((pFileThread->logIndex[1] + 1) % DEF_SIZE_LOGBUFF)) )
    {
        strcpy(pFileThread->logRingBuffer[pFileThread->logIndex[1]], logmsg.toUtf8().constData());
        pFileThread->logIndex[1] = ((pFileThread->logIndex[1] + 1) % DEF_SIZE_LOGBUFF);
    }
}

void FileManageThread::initLink(QString dirName){
    gsDirName = dirName;
}

void FileManageThread::FileThreadStart(){
    while(1){
        usleep(500000);//500ms
        writeToFile();
    }
}

void FileManageThread::writeToFile(){

#ifdef DEF_LOG_SDCARD
    if(!comm_log::getInstance()->ckIsSDCard()){
        logIndex[1] = logIndex[0];
    }
#endif
    if(logIndex[0] != logIndex[1])
    {

        deleteFile();

        QString fileName = tr("%1").arg(logRingBuffer[logIndex[0]]).mid(0, 11);
        QFile logFile(gsDirName + fileName, this);

        if(logFile.open(QFile::WriteOnly | QFile::Append))
        {

            while(logIndex[0] != logIndex[1])
            {

                QString log = tr("%1").arg(logRingBuffer[logIndex[0]]);

                if(log.mid(0, 11) != fileName){
                    break;
                }
                else{
                    logFile.write(log.mid(9).toUtf8());
                    logIndex[0] = ((logIndex[0] + 1) % DEF_SIZE_LOGBUFF);
                }
            }
        }
        else
        {
            logIndex[0] = 0;
            logIndex[1] = 0;
        }

        logFile.flush();
        logFile.close();
        sync();
    }
}

void FileManageThread::deleteFile()
{

    QString filePath = "";
    int numFiles = 0;
    long long dirSize = 0;

    //gsDirName = "/sdcard/logs/CommLog/"
    dirSize = getDirSize(gsDirName, numFiles, filePath) / 1000000;//MB
#ifndef DEF_LOG_SDCARD
    if(dirSize > DEF_MAXSIZE_NOSD)
    {
#else
    if(dirSize > (DEF_MAXSIZE_LOGFILE * 20)) //20 * 1000MB 2025_04_04_shha
    {
#endif
        QFile firstFile(filePath, this);
        firstFile.remove();
    }
    else if(numFiles > (DEF_MAXNUM_LOGFILE * 10)) //2025_04_04_shha
    {
        QFile firstFile(filePath, this);
        firstFile.remove();
    }
}

//dirPath = "/sdcard/logs/CommLog/"
long long FileManageThread::getDirSize(QString dirPath, int &nFiles, QString &firstFile)
{

    long long retVal = 0;
    QDir dir(dirPath);

    //파일만 포함(디렉토리 제외)), 시스템 파일 포함, 숨김파일 포함
    QDir::Filters fileFilters = QDir::Files | QDir::System | QDir::Hidden;

    //디렉터리만 포함 (파일 제외), "."(현재 디렉터리) 및 ".."(상위 디렉터리) 제외, 시스템 디렉터리 포함, 숨김 디렉터리 포함
    QDir::Filters dirFilters = QDir::Dirs | QDir::NoDotAndDotDot | QDir::System | QDir::Hidden;

    //dirPath 내에서 fileFilters 조건에 맞는 파일 목록을 가져옴, 파일 이름 순 정렬
    QFileInfoList filesInfo = dir.entryInfoList(fileFilters, QDir::Name);

    foreach(QFileInfo info, filesInfo)
    {
        retVal += info.size();//byte
        if(nFiles==0)   firstFile = info.absoluteFilePath();  //2025_04_03_shha comm log debugging
        nFiles++;                                             //2025_04_03_shha comm log debugging
    }

    foreach(QString childDirPath, dir.entryList(dirFilters))
    {
        retVal += getDirSize(dirPath + childDirPath, nFiles, firstFile);
    }

    return retVal;
}


//241111 jylee
 void comm_log:: UpdateListData()
 {
     //m_StrListLog.size()가 100개이면 배열 Idx는 0~99 까지
     //m_StrListLog[0] ~ m_StrListLog[m_StrListLog.size()-1]

     int nStartIdx;
     int nEndIdx;

     nStartIdx = (m_nCurPage - 1) * DEF_LISTCTRL_LINE_CNT;  //0,12,24...
     nEndIdx = nStartIdx + DEF_LISTCTRL_LINE_CNT;           //12,24,36...

     if (m_StrListLog.size() < nEndIdx)
     {
         nEndIdx = m_StrListLog.size();
     }

     ui->listwidget->clear();

     for(int i = nStartIdx; i < nEndIdx; i++)
     {
         ui->listwidget->addItem(m_StrListLog[i]);
     }
}

//241111 jylee
void comm_log::on_Click_EditLine_CurPage()
{
    if(m_nMaxPage <= 0) return;

    dlg_number numDlg(this);
    numDlg.autoPosition(ui->lineEdit_page_current);

    if(numDlg.exec() == dlg_number::Accepted)
    {
        int nRet = (int)numDlg.getFValue();
        if(nRet < 1 || nRet > m_nMaxPage) return;

        m_nCurPage = nRet;
        ui->lineEdit_page_current->setText(QString::number(nRet));

        UpdateListData();
    }
}

void comm_log::on_btn_page_up_clicked()
{
    if(m_nMaxPage <= 0) return;
    if(m_nCurPage <= 1) return;

    m_nCurPage--;

    //update list
    UpdateListData();

    ui->lineEdit_page_current->setText(QString::number(m_nCurPage));
}

void comm_log::on_btn_page_down_clicked()
{
    if(m_nMaxPage <= 0) return;
    if(m_nCurPage >= m_nMaxPage) return;

    m_nCurPage++;

    //update list
    UpdateListData();

    ui->lineEdit_page_current->setText(QString::number(m_nCurPage));
}
