#ifndef SETUPTORQUELIMIT_H
#define SETUPTORQUELIMIT_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QList>
#include <QString>

#include "systemstatus.h"
#include "clickablewidgets.h"

#define DEF_TORQUELIM_START         "tl_isstart"
#define DEF_TORQUELIM_MIN           "tl_min[%1]"
#define DEF_TORQUELIM_MAX           "tl_max[%1]"

struct SETUP_AXIS{
    QLabel* name;
    ClickableLineEdit* data[2];
    QLabel* unit[2];
    QPushButton* btn;
};

class SetupTorqueLimit : public QWidget{
    Q_OBJECT
private:
    SystemStatus* system;
    QList<SETUP_AXIS> axisList;
    QPushButton* monBtn;
    bool isStart;

private:
    void add(QString name);
    void align(int gap, int wName, int hName, float perData);
    QString ckValue(cn_variant value);

public:
    explicit SetupTorqueLimit(QWidget *parent = 0);

signals:

public slots:
    void initWidget(const bool &isConf);
    void onDataEdit();
    void onSave();
    void updateData();
    void onStart();
};

#endif // SETUPTORQUELIMIT_H
