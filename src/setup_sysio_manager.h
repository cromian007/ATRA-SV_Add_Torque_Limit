#ifndef SETUP_SYSIO_MANAGER_H
#define SETUP_SYSIO_MANAGER_H

#include <QWidget>
#include <QModelIndex>
#include <QTableWidgetItem>
#include <QMap>
#include <QList>

#include "define_default.h"
#include "systemstatus.h"
#include "userparamter.h"
#include "dlg_number.h"
#include "dlg_messagebox.h"
#include <QDebug>

namespace Ui {
class setup_sysio_manager;
}

class setup_sysio_manager : public QWidget
{
    Q_OBJECT

private:
    Ui::setup_sysio_manager *ui;

    static setup_sysio_manager* instance;
    SystemStatus* system;
    void initTable();
    QList<QTableWidgetItem*> structToItemList(IO_info data);
    bool writeData();
    IO_info info;
    QStringList columnLabel;
    QList<QList<QTableWidgetItem*> > itemLst;
    QString robotName;
    void updateData();
    QMap<SYSTEM_IO,IO_info> systemIoExt;
    void drawTable();

public:
    explicit setup_sysio_manager(QWidget *parent = 0);
    ~setup_sysio_manager();
    static setup_sysio_manager* getInstance();

signals:
    void systemIoChanged(const QMap<SYSTEM_IO,IO_info> sysIoData);
    void resetList(const bool &isReset);

private slots:
    void onHandleButton();
    void readData(const bool &isLoad);
};

#endif // SETUP_SYSIO_MANAGER_H
