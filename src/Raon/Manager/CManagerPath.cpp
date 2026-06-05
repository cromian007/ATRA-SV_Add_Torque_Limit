#include "CManagerPath.h"
#include <QFileInfo>
#include <QCoreApplication>
#include <QDebug>

CManagerPath gPath;

CManagerPath::CManagerPath()
{
    qDebug()<<Q_FUNC_INFO<<"Open";
}

CManagerPath::~CManagerPath()
{
    qDebug()<<Q_FUNC_INFO<<"Close";
}

void CManagerPath::Init(void)
{
    qDebug()<<Q_FUNC_INFO<<"Open";
    QString strPath = QCoreApplication::applicationDirPath();
    qDebug()<<Q_FUNC_INFO<<"QCoreApplication::applicationDirPath() : "<<strPath;

    strPath = QCoreApplication::applicationFilePath();
    qDebug()<<Q_FUNC_INFO<<"QCoreApplication::applicationFilePath() : "<<strPath;

    AppPath = ExtractFilePath(strPath);
    qDebug()<<Q_FUNC_INFO<<"AppPath : "<<AppPath;
}

QString CManagerPath::ExtractFilePath(QString strFilePath)
{
    return QFileInfo(strFilePath).path();
}

QString CManagerPath::ExtractFileName(QString strFileName)
{
    return QFileInfo(strFileName).fileName();
}

QString CManagerPath::ExtractFileBaseName(QString strFileName)
{
    return QFileInfo(strFileName).baseName();
}

QString CManagerPath::ExtractFileCompleteSuffix(QString strFileName)
{
    return QFileInfo(strFileName).completeSuffix();
}
