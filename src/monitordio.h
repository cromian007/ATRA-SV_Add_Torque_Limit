#ifndef MONITORDIO_H
#define MONITORDIO_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QList>

#include "systemstatus.h"
#include "clickablewidgets.h"
#include "setupiomanager.h"

#define DEF_NUM_DI      32 * DEF_CR_DI_NUM_ARRAY
#define DEF_NUM_DO      32 * DEF_CR_DO_NUM_ARRAY


struct INPUT_SET{
    QLabel* icon;
    QLabel* label;
    bool contact;
};

struct OUTPUT_SET{
    QPushButton* btn;
    QLabel* label;
    bool contact;
};

struct IO_VIEW{
    ClickableFrame* frame;
    QLabel* icon[2];
    QPushButton* btn;
    DIO info;
};

struct IO_FRAME{
    QFrame* frame;
    QList<IO_VIEW> ios;
    QPushButton* shiftBtn[2];
    int page;
    int maxPage;
};


class MonitorDIO : public QWidget{
    Q_OBJECT
private:
    SystemStatus* system;
    SetupIOManager* ioManager;
    QList<QPushButton*> pagePbts;
    IO_FRAME ioFrame[2];
    IO_CATEGORY category;
    int gap;
    int sbWidth;
    int sbHeigth;

private:
    void initWidget();
    void setPage(int frame, int page);
    void addIOView(DIO io);
    void alignIOView();
    void fillIOViews();

public:
    explicit MonitorDIO(QWidget *parent = 0,IO_CATEGORY cate = CATE_NONE);

signals:

private slots:
    void onPageChange();
    void onConfigLoaded(const bool &isConf);
    void onIOClicked();
    void onDIChanged(const cn_ui32 *diFlag);
    void onDOChanged(const cn_ui32 *doFlag);
};

#endif // MONITORDIO_H
