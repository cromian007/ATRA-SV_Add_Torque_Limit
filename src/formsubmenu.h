#ifndef FORMSUBMENU_H
#define FORMSUBMENU_H

#include <QWidget>
#include <QFrame>
#include <QStackedWidget>
#include <QPushButton>
#include <QList>

#include "define_default.h"

/**
 * @brief The SUBMENU struct
 *
 *      Submenu widget data structure
 *
 */
struct SUBMENU{
    /**
     * @brief id :                  Flag id for show or hide
     */
    int id;
    /**
     * @brief btn :                 Corresponding button pointer
     */
    QPushButton* btn;
    /**
     * @brief widget :              Menu widget pointer
     */
    QWidget* widget;
};


/**
 * @brief The FormSubMenu class
 *
 *          Frame class of sub menu
 *
 */
class FormSubMenu : public QWidget{
    Q_OBJECT
public:
    /**
     * @brief menuFrame :           Frame for buttons
     */
    QFrame* menuFrame;
    /**
     * @brief widgetFrame :         Frame for sub window
     */
    QStackedWidget* widgetFrame;
    /**
     * @brief menus :               List of sub menus
     */
    QList<SUBMENU> menus;

    /**
     * @brief gRowNo :              Global row number when align buttons
     */
    int gRowNo;
    /**
     * @brief gGap :                Global gap between buttons
     */
    int gGap;

public:
    /**
     * @brief FormSubMenu :         Constructor of class
     * @param parent :              Parent class
     */
    explicit FormSubMenu(QWidget *parent = 0);
    /**
     * @brief setFrame :            Set Frame geometry
     * @param menuGeo :             Geometry of menu frame
     * @param widgetGeo ;           Geometry of widget frame
     */
    void setFrame(QRect menuGeo, QRect widgetGeo);
    /**
     * @brief addMenu :             Add sub menu to list
     * @param menuName :            Sub menu name
     * @param widget :              Sub menu widget
     * @param id :                  Flag of sub menu authority
     */
    void addMenu(QString menuName, QWidget* widget, int id = 0);
    /**
     * @brief alignBtnsHorizontal : Align menu buttons by horizontal
     * @param gap :                 Gap between buttons
     */
    void alignBtnsHorizontal(int gap);
    /**
     * @brief alignBtnsVertical :   Align menu buttons by vertical
     * @param gap :                 Gap between buttons
     */
    void alignBtnsVertical(int gap);
    /**
     * @brief alignBtns :           Align menu buttons by rule of before
     */
    void alignBtns();
    /**
     * @brief alignBtns :           Align menu buttons by row number
     * @param rowNo :               Row number of align rule
     * @param gap :                 Gap between buttons
     */
    void alignBtns(int rowNo, int gap);
    /**
     * @brief adjustBtnFontSize :   Adjust font size fit to button
     * @param pb :                  Target button
     * @param gap :                 Gap between text and button edge
     * @param maxSize :             Maximum size of text
     */
    void adjustBtnFontSize(QPushButton* pb, int gap, int maxSize = 0);
    /**
     * @brief adjustAllBtnFontSize : Adjust all buttons font size
     * @param gap :                 Gap between text and button edge
     * @param maxSize :             Maximum size of text
     */
    void adjustAllBtnFontSize(int gap, int maxSize = 0);
    /**
     * @brief isAllMenuHidden :     Check is all menus hidden
     * @return :                    Result of checking
     */
    bool isAllMenuHidden();
    /**
     * @brief getViewWidget :       Get current view widget
     * @return :                    Widget pointer of current view
     */
    QWidget* getViewWidget();

signals:
    /**
     * @brief allMenuHidden :       Signal on all menu is hidden
     */
    void allMenuHidden();

public slots:
    /**
     * @brief onClickMenuBtn :      Execute menu button function
     */
    void onClickMenuBtn();
    /**
     * @brief onAllMenuHidden :     Hide upper menu on all sub menu hidden
     */
    void onAllMenuHidden();
    /**
     * @brief onAuthorityChanged :  Hide or show sub menus on authority changed
     * @param showFlag :            Authority flag
     */
    void onAuthorityChanged(const unsigned int showFlag);
};

#endif // FORMSUBMENU_H
