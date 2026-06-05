#ifndef DATATABWIDGET_ROBO_H
#define DATATABWIDGET_ROBO_H

#include "datamanager_robo.h"
#include "define_struct.h"
#include <QTabWidget>
#include <QSharedPointer>
#include <QTableWidget>

#include <QTabBar>
#include <QEvent>

#define TAB_VISIABLE_CELL_CNT 5
#define VISIABLE_CELL_CNT 8
#define HEADER_HEIGHT 30

class QSCrollBar;
class QTableWidgetItem;
class DataTabWidget_Robo : public QTabWidget
{
    Q_OBJECT
public:
    DataTabWidget_Robo(RDataList* arrData, int nArrSize, bool bStation, QWidget* parent);
    ~DataTabWidget_Robo();

    void Move(int x, int y); //위치이동
    void SetPageBtn();
    bool isChanged();
    void clearTable();
    bool getButtonChecked(QString strType);
    QString getError() { return m_strError; }
    void getValueRobo(int nStn);
    void copySave(int nFromStn, int nToStn);    

private:
    QSharedPointer<QTabWidget> m_pTabWidget;

    //QSharedPointer<QTableWidget> m_pTableWidget;
    QSharedPointer<DataManager_Robo> m_pDataManager;
    QWidget* m_pParent;

    int m_nPageStep;
    QList<int> m_listCurPage;
    QList<int> m_listMinPage, m_listMaxPage;
    QList<int> m_listTabSize;
    int m_nCurTab;
    bool m_bShowPageBtn;
    QString m_strError;

    bool InitUI(RDataList* arrData, int nArrSize, bool bStation);
    void InitTable(QList<int> list);
    void ResizeColumn(QTableWidget* table, int nWidth);
    QVariant GetDataValue(int idx);
    int GetIndex(int nRow);
    void RefreshData();
    void Save(int nStn = 0);      

signals:
    void pageChange(int nIndex);
    void showPageBtn(bool bShow);
    void sendError(QString strError);


public slots:
    void changedTab(int nIndex);
    void clickedPageUp();
    void clickedPageDown();
    void clickedOnItem(QTableWidgetItem* itm);
    void stnNumChange(int nStn);
    void clickedBtnSave(int nStn = 0);
    void clickedBtnRefresh();

};

#endif // DATATABWIDGET_ROBO_H
