#ifndef COMM_LOG_H
#define COMM_LOG_H

#include <unistd.h>
#include <QDir>
#include <QDebug>
#include <QWidget>
#include <QThread>
#include <QDateTime>

#include "define_default.h"


#include <QLineEdit>    //2024_11_12_shha

#define DEF_SIZE_LOGBUFF        1000
#define DEF_MAXLENGTH_LOG       200
#define DEF_MAX_LOG_SIZE        10000

#define DEF_MAXNUM_LOGFILE      100
#define DEF_MAXSIZE_LOGFILE     1000
#define DEF_MAXSIZE_NOSD        30

enum LOG_TYPE{
    LOG_RX,     LOG_TX,     LOG_SYS
};

class FileManageThread : public QObject
{
    Q_OBJECT

public :
    explicit FileManageThread(QObject *parent = 0):QObject(parent){}
    static FileManageThread* getInstance();
    int logIndex[2];
    char logRingBuffer[DEF_SIZE_LOGBUFF][DEF_MAXLENGTH_LOG];
    void initLink(QString dirName);
    void deleteFile();
    int  line_pointer;

private :
    void writeToFile();
    long long getDirSize(QString dirPath, int &nFiles, QString &firstFile);

    static FileManageThread* instance;
    QString gsDirName;

private slots :
    void FileThreadStart();

};

namespace Ui {
class comm_log;
}

class comm_log : public QWidget
{
    Q_OBJECT

public:    
    ~comm_log();
    static comm_log* getInstance();
    bool ckIsSDCard();

private:
    Ui::comm_log *ui;
    explicit comm_log(QWidget *parent = 0);
    static comm_log* instance;

    void fnThreadManageStart();

    FileManageThread* pFileThread;
    QThread thFileThread;
    bool isSDcard[2];
    QString dirName;
    QString gqsSdName;

    //2024_11_12_Shha
    void UpdateListData();
    void SetEventEditLine(QLineEdit **body);

    //241111 jylee
    int m_nCurPage;
    int m_nMaxPage;
    QStringList m_StrListLog;
    //241111 End
    //end 2024_11_12_Shha

signals:
    void sdStateChanged(const bool &isSD);

protected:
    void showEvent(QShowEvent *);

private slots :
    void updateLog();
    void updateCombo();
    void sendToSD();

    //2024_11_12_Shha
    //241111 jylee
    void on_btn_page_up_clicked();
    void on_btn_page_down_clicked();
    void on_Click_EditLine_CurPage();
    //241111
    //end 2024_11_12_Shha


public slots:
    void onWriteLog(const QString &log, const LOG_TYPE &type);

};

#endif // COMM_LOG_H
