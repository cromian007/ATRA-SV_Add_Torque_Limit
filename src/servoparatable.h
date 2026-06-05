#ifndef SERVOPARATABLE_H
#define SERVOPARATABLE_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>

#include "systemstatus.h"

#define DEF_BTN_READ    "Read"
#define DEF_BTN_SET     "Set"
#define DEF_BTN_SAVE    "Save"

class ServoParaTable : public QWidget{
    Q_OBJECT
private:
    SystemStatus* system;
    QTabWidget* paramTab;
    QMap<QString, QPushButton*> pbts;
    QMap<int, QStringList> paramMap;
    QList<int> motorIdList;

private:
    void appendPbt(QString name, const char *slot);
    void initWidget();
    QTableWidget* genTable();
    QMap<int, QString> getChangedParams();
    QString getIndexString(int rowNo);

public:
    explicit ServoParaTable(QWidget *parent = 0);

private slots:
    void updateTabs(const bool &isLogin);
    void onItemChanged(QTableWidgetItem* item);
    void updateParams();
    void setParams();
    void saveParams();
    void onItemDoubleClicked(QTableWidgetItem* item);
    void getMotorId(const bool &isConf);
};

#endif // SERVOPARATABLE_H
