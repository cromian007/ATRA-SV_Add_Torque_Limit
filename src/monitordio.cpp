#include <math.h>
#include <QDebug>
#include <QSet>

#include "monitordio.h"
#include "userparamter.h"


MonitorDIO::MonitorDIO(QWidget *parent, IO_CATEGORY cate) : QWidget(parent),
        system(SystemStatus::getInstance()),
        ioManager(SetupIOManager::getInstance()),
        category(cate)
{
    //setGeometry(0, 0, 620, 315);
    setGeometry(0, 0, 793, 393);

    initWidget();

    connect(system, SIGNAL(robotConfigLoaded(bool)), this, SLOT(onConfigLoaded(bool)));

#if 1
    connect(system, SIGNAL(digitalInputChanged(const cn_ui32*)),  this, SLOT(onDIChanged(const cn_ui32*)));
    connect(system, SIGNAL(digitalOutputChanged(const cn_ui32*)), this, SLOT(onDOChanged(const cn_ui32*)));
    connect(ioManager, SIGNAL(resetList(bool)), this, SLOT(onConfigLoaded(bool)));
#endif
}

void MonitorDIO::initWidget(){
    QFrame* centerLine = new QFrame(this);
    int wWidth = width();
    int wHeigth = height();
    int fWidth = wWidth / 2 - 1;

    gap = 10;
    sbWidth = (fWidth - (gap * 3)) / 2;
    sbHeigth = (wHeigth - (gap * 6)) / 5;

    centerLine->setGeometry(fWidth, 0, 2, wHeigth);
    centerLine->setFrameShape(QFrame::VLine);
    centerLine->setFrameShadow(QFrame::Sunken);

    for(int i=0; i<2; i++)
    {
        ioFrame[i].frame = new QFrame(this);
        ioFrame[i].frame->setGeometry((wWidth - fWidth) * i, 0, fWidth, wHeigth);

        for(int j=0; j<2; j++){
            ioFrame[i].shiftBtn[j] = new QPushButton(ioFrame[i].frame);
            ioFrame[i].shiftBtn[j]->setGeometry( gap + ((sbWidth + gap) * j),
                                                (gap * 5) + (sbHeigth * 4),
                                                sbWidth, sbHeigth );
            ioFrame[i].shiftBtn[j]->setEnabled(false);

            pagePbts.append(ioFrame[i].shiftBtn[j]);

            connect(ioFrame[i].shiftBtn[j], SIGNAL(clicked(bool)), this, SLOT(onPageChange()));
        }

        ioFrame[i].shiftBtn[0]->setText("<<");
        ioFrame[i].shiftBtn[1]->setText(">>");

        ioFrame[i].page = 0;
        ioFrame[i].maxPage = 0;
    }
}

void MonitorDIO::onConfigLoaded(const bool &isConf){
    if(isConf){
        QString robotName = system->getRobotName();
        UserParamter param(this);
        ParamTree* ioMembers = param.getParamTree(
                                tr(DEF_UP_PATH_IO_INFO).arg(robotName));

        if(ioMembers != NULL){
            for(int i=0; i<2; i++){
                foreach(IO_VIEW io, ioFrame[i].ios){
                    io.frame->close();
                }

                ioFrame[i].ios.clear();
            }

            foreach(ParamTree* ioMember, ioMembers->getChildren()){
                QMap<QString, QString> datas = ioMember->getDatas();
                DIO viewIO;

                viewIO.isInput = datas[DEF_VIEWDIO_STR_INOUT].toInt() == 1;
                viewIO.port = datas[DEF_VIEWDIO_STR_PORT].toInt();
                viewIO.name = datas[DEF_VIEWDIO_STR_NAME];
                viewIO.isAcon = datas[DEF_VIEWDIO_STR_CONTACT].toInt() == 1;
                viewIO.ctgry = static_cast<IO_CATEGORY>(
                                datas[DEF_VIEWDIO_STR_CATEGORY].toInt());
                viewIO.mainName = datas[DEF_VIEWDIO_STR_MAINNAME];
                viewIO.isView = datas[DEF_VIEWDIO_STR_MAINVEIW].toInt() == 1;

                if((viewIO.ctgry == category) || category == CATE_ALL){
                    addIOView(viewIO);
                }
            }
        }

        if(category == CATE_ALL){
            fillIOViews();
        }

        alignIOView();

        //2024_10_17_Shha
#if 0

        disconnect(system, SIGNAL(digitalInputChanged(const cn_ui32*)),this, SLOT(onDIChanged(const cn_ui32*)));
        disconnect(system, SIGNAL(digitalOutputChanged(const cn_ui32*)), this, SLOT(onDOChanged(const cn_ui32*)));
#endif

        //connect(system, SIGNAL(digitalInputChanged(const cn_ui32*)),  this, SLOT(onDIChanged(const cn_ui32*)));
        //connect(system, SIGNAL(digitalOutputChanged(const cn_ui32*)), this, SLOT(onDOChanged(const cn_ui32*)));

        onDIChanged(system->getDigitalInput());
        onDOChanged(system->getDigitalOutput());

        //connect(ioManager, SIGNAL(resetList(bool)), this, SLOT(onConfigLoaded(bool)));
    }
}

void MonitorDIO::addIOView(DIO io){
    IO_VIEW ioView;
    int iFrame = io.isInput ? 0 : 1;

    ioView.frame = new ClickableFrame(ioFrame[iFrame].frame);

    connect(ioView.frame, SIGNAL(clicked()), this, SLOT(onIOClicked()));

    QLabel* name = new QLabel(ioView.frame);

    name->setGeometry(sbHeigth + 2, 1, sbWidth - sbHeigth, sbHeigth - 2);
    name->setText(io.name);

    int iconGap = gap / 2;

    if(io.isInput){
        for(int i=0; i<2; i++){
            ioView.icon[i] = new QLabel(ioView.frame);

            ioView.icon[i]->setGeometry(iconGap, iconGap,
                                        sbHeigth - gap, sbHeigth - gap);
            ioView.icon[i]->setScaledContents(true);
        }

        ioView.icon[0]->setPixmap(QPixmap(":/icon/resource/unable.png"));
        ioView.icon[1]->setPixmap(QPixmap(":/icon/resource/mainwin_ready_on.png"));
    }
    else{
        ioView.btn = new UnClickablePB(ioView.frame);

        ioView.btn->setCheckable(true);
        ioView.btn->setGeometry(iconGap, iconGap, sbHeigth - gap, sbHeigth - gap);

        connect(ioView.btn, SIGNAL(clicked()), this, SLOT(onIOClicked()));
    }

    ioView.info = io;

    ioFrame[iFrame].ios.append(ioView);
}

void MonitorDIO::alignIOView()
{
    for(int i=0; i<2; i++){
        int size = ioFrame[i].ios.size();

        for(int j=0; j<size; j++)
        {
            int index = j % 4;

            ioFrame[i].ios[j].frame->setGeometry(
                gap + (((((int)floor(j / 4.0)) % 2) > 0) ? (gap + sbWidth) : 0),
                gap + (gap + sbHeigth) * index,
                sbWidth, sbHeigth);
        }

        ioFrame[i].maxPage = ceil(size / 8.0);

        setPage(i, 0);
    }
}

void MonitorDIO::onPageChange(){
    if(QPushButton* pbt = qobject_cast<QPushButton*>(sender()))
    {
        for(int i=0; i<2; i++){
            if(pbt == ioFrame[i].shiftBtn[0]){
                setPage(i, ioFrame[i].page - 1);
            }
            else if(pbt == ioFrame[i].shiftBtn[1]){
                setPage(i, ioFrame[i].page + 1);
            }
        }
    }
}

void MonitorDIO::setPage(int frame, int page){
    IO_FRAME* tarFrame = &ioFrame[frame];

    if(page < 0){
        tarFrame->page = 0;
    }
    else if(page >= tarFrame->maxPage){
        tarFrame->page = tarFrame->maxPage - 1;
    }
    else{
        tarFrame->page = page;
    }

    int size = tarFrame->ios.size();

    for(int i=0; i<size; i++){
        tarFrame->ios[i].frame->setVisible((i >= (8 * tarFrame->page))
                                            && (i < (8 * (tarFrame->page + 1))));
    }

    tarFrame->shiftBtn[0]->setEnabled(tarFrame->page != 0);
    tarFrame->shiftBtn[1]->setEnabled(tarFrame->page != tarFrame->maxPage -1);
}

void MonitorDIO::onIOClicked(){
    QPushButton* pbt;

    //not yet.... shha
    //if(system->getMode() == TEACH_REMOTE)   return;

    if((pbt = qobject_cast<QPushButton*>(sender())) != 0)
    {
        foreach(IO_VIEW io, ioFrame[1].ios)
        {
            if(io.btn == pbt)
            {
                unsigned int port = io.info.port;
                int iDO = port;

                if(pbt->isChecked() == io.info.isAcon)
                {
                    iDO *= -1;
                }

                //qDebug(">>>> %s iDO %d, %d, %d", Q_FUNC_INFO, iDO, pbt->isChecked(), io.info.isAcon);
                nrobo->setDO(&iDO, 1);
            }
        }
    }
}

void MonitorDIO::onDIChanged(const cn_ui32 *diFlag)
{
    foreach(IO_VIEW io, ioFrame[0].ios)
    {
        unsigned int port = io.info.port;
#if 1
        //240326 jylee Modify MonitorDIO::onDIChanged
        //port : 1~128
        int index = floor((port-1) / 32.0);
        int masDI = 1 << ((port-1) % 32);
#else
        int index = floor(port / 32.0);
        int masDI = 1 << ((port % 32) - 1);
#endif

        if((io.icon[0] != NULL) && (io.icon[1] != NULL))
        {
            if(((diFlag[index] & masDI) > 0) == io.info.isAcon)
            {
                io.icon[0]->setVisible(false);
                io.icon[1]->setVisible(true);
            }
            else
            {
                io.icon[0]->setVisible(true);
                io.icon[1]->setVisible(false);
            }
        }
    }
}

void MonitorDIO::onDOChanged(const cn_ui32 *doFlag)
{
    foreach(IO_VIEW io, ioFrame[1].ios)
    {
        unsigned int port = io.info.port;
#if 1
        //240326 jylee Modify MonitorDIO::onDIChanged
        //port : 1~128
        int index = floor((port-1) / 32.0);
        int maskDO = 1 << ((port-1) % 32) ;
#else
        int index = floor(port / 32.0);
        int maskDO = 1 << ((port % 32) - 1);
#endif
        if(io.btn != NULL)
        {
            //qDebug(">>>> %s, port %d,  [%d]doFlag %x, maskDO %x", Q_FUNC_INFO, port, index, doFlag[index], maskDO);
            if(((doFlag[index] & maskDO) > 0) == io.info.isAcon)
            {
                io.btn->setChecked(true);
                io.btn->setText("ON");
            }
            else
            {
                io.btn->setChecked(false);
                io.btn->setText("OFF");
            }
        }
    }
}

void MonitorDIO::fillIOViews(){
    QList<DIO> ios;

    for(int i=1; i<=DEF_NUM_DI; i++){
        DIO io;

        io.isInput = true;
        io.port = i;
        io.name = tr("di_%1").arg(i);
        io.isAcon = true;
        io.ctgry = CATE_NONE;
        io.mainName = io.name;
        io.isView = false;

        ios.append(io);
    }

    for(int i=1; i<=DEF_NUM_DO; i++){
        DIO io;

        io.isInput = false;
        io.port = i;
        io.name = tr("do_%1").arg(i);
        io.isAcon = true;
        io.ctgry = CATE_NONE;
        io.mainName = io.name;
        io.isView = false;

        ios.append(io);
    }

    for(int i=0; i<2; i++){
        foreach(IO_VIEW view, ioFrame[i].ios){
            ios.replace(ios.indexOf(view.info), view.info);

            view.frame->close();
        }

        ioFrame[i].ios.clear();
    }

    foreach(DIO dio, ios){
        addIOView(dio);
    }
}

