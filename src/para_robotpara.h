#ifndef PARA_ROBOTPARA_H
#define PARA_ROBOTPARA_H

#include <unistd.h>
#include <QDir>
#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QFile>
#include <QProcess>

#include "systemstatus.h"
#include "setupjogaxis.h"
#include "job_teach_jointcoordi.h"
#include "clickablewidgets.h"
#include "dlg_number.h"

#define NUMBER_OF_CONF_LIST     8

enum AXIS_TYPE{
    ROTATIONAL,
    TRANSLATIONAL
};

namespace Ui{
class para_robotpara;
}

class para_robotpara : public QWidget{
    Q_OBJECT
private:
    Ui::para_robotpara *ui;
    static para_robotpara* m_pInstance;
    explicit para_robotpara(QWidget *parent = 0);
    bool isDataLoad;
    SystemStatus* system;
    SetupJogAxis* axis;
    QList<QLabel*> lstaxisLab;
    QList<QLineEdit*> lstLcd;
    QList<QLabel*> lstLab;
    QList<QFrame*> axisFrameList;    
    QList<ClickableLineEdit*> contentsLineEdit;
    QList<QList<ClickableLineEdit*> > contentsLineEditList;
    QList<QLabel*> contentsLabel;
    QList<QList<QLabel*> > contentsLabelList;
    QList<QStringList> itemList;
    QStringList saveData;
    bool isVAxis;
    QStringList confList;
    int numberOfAxis;

    void axisLabelSet();
    void confListLabelSet();
    void confAxisFrameSet();
    void confContentsSet();
    void updateContents();
    void dataToList();

protected:
    virtual void showEvent(QShowEvent *);

public:
    static para_robotpara* getInstance();
    ~para_robotpara();    

private slots:    
    void initAxis(const bool &isRobotConf);
    void on_btn_save_clicked();
    void onAxisEdit();
    void on_btn_initializing_clicked();
};

#endif // PARA_ROBOTPARA_H
