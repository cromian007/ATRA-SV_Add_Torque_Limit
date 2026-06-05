#include "clickablewidgets.h"


void addClickable(QLineEdit ** body){
    QWidget* parentWidget = qobject_cast<QWidget*>((*body)->parent());
    ClickableLineEdit* subject = new ClickableLineEdit(parentWidget);

    subject->setGeometry((*body)->geometry());
    subject->setFocusPolicy(Qt::NoFocus);
    subject->setAlignment((*body)->alignment());

    (*body)->close();

    (*body) = subject;
}

void addClickable(QLabel ** body){
    QWidget* parentWidget = qobject_cast<QWidget*>((*body)->parent());
    ClickableLabel* subject = new ClickableLabel(parentWidget);

    subject->setGeometry((*body)->geometry());
    subject->setFocusPolicy(Qt::NoFocus);
    subject->setAlignment((*body)->alignment());

    (*body)->close();

    (*body) = subject;
}

void addClickable(QLCDNumber ** body){
    QWidget* parentWidget = qobject_cast<QWidget*>((*body)->parent());
    ClickableLCDNumber* subject = new ClickableLCDNumber(parentWidget);

    subject->setGeometry((*body)->geometry());
    subject->setFocusPolicy(Qt::NoFocus);

    (*body)->close();

    (*body) = subject;
}


