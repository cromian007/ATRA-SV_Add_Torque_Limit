#ifndef SETUPJOGAXIS_H
#define SETUPJOGAXIS_H

#include <QWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>

#include "define_default.h"
#include "systemstatus.h"
#include "clickablewidgets.h"

#define DEF_AXIS_COORD              "coord"
#define DEF_AXIS_NAME               "name"
#define DEF_AXIS_ID                 "id"
#define DEF_AXIS_POS                "pos"
#define DEF_AXIS_UNIT               "unit"

#define DEF_NUM_COORD   2

struct JOGEDIT_SET{
    QLabel* lable;
    ClickableLineEdit* edit;
};

class SetupJogAxis : public QWidget{
    Q_OBJECT
private:
    static SetupJogAxis* instance;
    SystemStatus* system;
    int numAxis[DEF_NUM_COORD];
    QMap<int, AXIS_INFO> axisMap[DEF_NUM_COORD];
    QTabWidget* axisTab;
    QList<QTableWidget*> tableList;
    QList<QPushButton*> pbtList;
    QStringList items;
    QString robotName;
    QList<JOGEDIT_SET> editSets;

private:
    explicit SetupJogAxis(QWidget *parent = 0);
    void initWindow();
    void appendItems(QString itemName, bool isDataNum);
    void appendTab(QTableWidget* table, QString name);
    void appendPbt(QPushButton* pbt);
    void writeParams();

public:
    static SetupJogAxis* getInstance();
    int getNumAxis(int type);
    QList<AXIS_INFO> getAxisList(int type);

signals:
    void axisUpdate();

private slots:
    void readParams(const bool &isLoad);
    void updateDatas();
    void onPushButton();
    void onEditTextItem();
    void onEditNumItem();
    void onItemSelect();
};

#endif // SETUPJOGAXIS_H
