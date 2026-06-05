#ifndef MONITORDRIVER_H
#define MONITORDRIVER_H

#include <QWidget>
#include <QPushButton>
#include <QTabWidget>
#include <QTableWidget>
#include <QList>
#include <QThread>

class SlaveThread : public QThread{
    Q_OBJECT
private:
    int numSlaves;
    int tabIndex;
    QTableWidget* table;

public:
    explicit SlaveThread(QObject *parent = 0);
    void setParams(int nSlave, int iTab, QTableWidget* curTable);
    void run();
};

class MonitorDriver : public QWidget{
    Q_OBJECT
private:
    QPushButton* pbRead;
    int numSlaves;
    QTabWidget* dataTab;
    SlaveThread* readThread;

private:
    void updateNumSlaves();
    void initWidget();
    QTableWidget* genTable();

public:
    explicit MonitorDriver(QWidget *parent = 0);

signals:

private slots:
    void onRead();
    void onReadFinished();
};

#endif // MONITORDRIVER_H
