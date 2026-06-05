#ifndef SETUPIOMANAGER_H
#define SETUPIOMANAGER_H

#include <QWidget>
#include <QModelIndex>
#include <QTableWidgetItem>
#include <QMap>
#include <QList>

#include "define_default.h"
#include "systemstatus.h"


namespace Ui {
class SetupIOManager;
}

class SetupIOManager : public QWidget{
    Q_OBJECT
private:
    Ui::SetupIOManager *ui;
    SystemStatus* system;
    QMap<DIO, QList<QTableWidgetItem*> > dioItems;
    static SetupIOManager* instance;
    explicit SetupIOManager(QWidget *parent = 0);
    void initTable();
    bool ioDelete(DIO curInfo);
    bool writeToUserParam();
    QList<QTableWidgetItem*> structToItemList(DIO viewIO);
    QString robotName;

public:
    ~SetupIOManager();
    static SetupIOManager* getInstance();

signals:
    void resetList(const bool &isReset);

private slots:
    void updateList(const bool &isLoad);
    void handleButton();
};

#endif // SETUPIOMANAGER_H
