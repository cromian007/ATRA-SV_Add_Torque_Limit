#include <math.h>
#include <QDebug>

#include "setup_device_client.h"
#include "formsubmenu.h"
#include "setup_device_client.h"


FormSubMenu::FormSubMenu(QWidget *parent) : QWidget(parent),
        menuFrame(new QFrame(this)),
        widgetFrame(new QStackedWidget(this)){
    menuFrame->setObjectName("menuFrame");

    connect(setup_device_client::getInstance(), SIGNAL(autorityChanged(uint)),
                this, SLOT(onAuthorityChanged(uint)));
}

void FormSubMenu::setFrame(QRect menuGeo, QRect widgetGeo){
    menuFrame->setGeometry(menuGeo);
    widgetFrame->setGeometry(widgetGeo);

    menuFrame->setFrameShape(QFrame::Box);
    widgetFrame->setFrameShape(QFrame::Box);
}

void FormSubMenu::addMenu(QString menuName, QWidget *widget, int id)
{
    QPushButton* pb = new QPushButton(menuName, menuFrame);
    SUBMENU sm = {id, pb, widget};

    pb->setCheckable(true);

    if(id !=0){
        pb->hide();
        pb->setChecked(false);
    }

    connect(pb, SIGNAL(clicked()), this, SLOT(onClickMenuBtn()));

    if(FormSubMenu* sub = qobject_cast<FormSubMenu*>(widget))
    {
        if(sub->isAllMenuHidden())
        {
            pb->hide();
            pb->setChecked(false);
        }

        connect(sub, SIGNAL(allMenuHidden()), this, SLOT(onAllMenuHidden()));
    }

    widgetFrame->addWidget(widget);
    menus.append(sm);
}

void FormSubMenu::alignBtnsHorizontal(int gap){
    gRowNo = 1;
    gGap = gap;

    alignBtns(gRowNo, gGap);
}

void FormSubMenu::alignBtnsVertical(int gap){
    gRowNo = menus.size();
    gGap = gap;

    alignBtns(gRowNo, gGap);
}

void FormSubMenu::alignBtns(){
    alignBtns(gRowNo, gGap);
}

void FormSubMenu::alignBtns(int rowNo, int gap){
    if(isAllMenuHidden()){
        emit allMenuHidden();
    }
    else{
        QList<SUBMENU> shownList;
        bool isCurrChecked = false;

        foreach(SUBMENU menu, menus){
            if(!menu.btn->isHidden()){
                shownList.append(menu);

                if(menu.btn->isChecked()){
                    isCurrChecked = true;
                }
            }
            else{
                menu.btn->setChecked(false);
            }
        }

        int btnNo = shownList.size();

        if(btnNo > 0){
            if(rowNo > btnNo){
                rowNo = btnNo;
            }

            int columnNo = ceil((float)btnNo / (float)rowNo);
            int width = (menuFrame->geometry().width() - (gap * (columnNo + 1)))
                                                            / columnNo;
            int height = (menuFrame->geometry().height() - (gap * (rowNo + 1)))
                                                            / rowNo;
            int index = 0;

            for(int i=0; i<rowNo; i++){
                for(int j=0; j<columnNo; j++){
                    if(btnNo > index){
                        QRect geo = QRect(gap + ((width + gap) * j),
                                                gap + ((height + gap) * i),
                                                width, height);

                        shownList[index++].btn->setGeometry(geo);
                    }
                }
            }

            if((btnNo > 0) && !isCurrChecked){
                shownList[0].btn->setChecked(true);
                widgetFrame->setCurrentWidget(shownList[0].widget);
            }
        }
    }
}

void FormSubMenu::onClickMenuBtn()
{

    if(QPushButton* pb = qobject_cast<QPushButton*>(sender()))
    {
        foreach(SUBMENU menu, menus)
        {
            if(menu.btn == pb)
            {
                pb->setChecked(true);
                widgetFrame->setCurrentWidget(menu.widget);
            }
            else
            {
                menu.btn->setChecked(false);
            }
        }
    }
}

void FormSubMenu::adjustBtnFontSize(QPushButton *pb, int gap, int maxSize){
    QFont font = pb->font();

    if(maxSize > 0){
        font.setPixelSize(maxSize);
        pb->setFont(font);
    }

    if((pb->width() - (2 * gap)) < pb->fontMetrics().width(pb->text())){
        font.setPixelSize(font.pixelSize() - 1);
        pb->setFont(font);

        adjustBtnFontSize(pb, gap);
    }
}

void FormSubMenu::adjustAllBtnFontSize(int gap, int maxSize){
    foreach(SUBMENU menu, menus){
        adjustBtnFontSize(menu.btn, gap, maxSize);
    }
}

void FormSubMenu::onAllMenuHidden(){

    if(FormSubMenu* subMenu = qobject_cast<FormSubMenu*>(sender())){
        foreach(SUBMENU menu, menus){
            if(subMenu == menu.widget){
                menu.btn->hide();
                menu.btn->setChecked(false);
            }
        }
        alignBtns();
    }
}

bool FormSubMenu::isAllMenuHidden(){
    foreach(SUBMENU menu, menus){
        if(!menu.btn->isHidden()){
            return false;
        }
    }

    return true;
}

void FormSubMenu::onAuthorityChanged(const unsigned int showFlag){
    foreach(SUBMENU menu, menus){
        if((menu.id != 0) && ((menu.id & showFlag) == 0)){
            menu.btn->hide();
        }
        else{
            menu.btn->show();
            menu.btn->setChecked(false);
        }
    }

    alignBtns();
}

QWidget* FormSubMenu::getViewWidget(){
    QWidget* currWidget = widgetFrame->currentWidget();

    if(FormSubMenu* sub = qobject_cast<FormSubMenu*>(currWidget)){
        return sub->getViewWidget();
    }
    else{
        return currWidget;
    }
}

