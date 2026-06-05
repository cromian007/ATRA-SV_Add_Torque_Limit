#ifndef CLICKABLEWIDGETS
#define CLICKABLEWIDGETS

#include <QLineEdit>
#include <QLabel>
#include <QLCDNumber>
#include <QFrame>
#include <QString>
#include <QPushButton>


class ClickableLineEdit : public QLineEdit{
    Q_OBJECT
protected:
    void mousePressEvent(QMouseEvent *){emit clicked();}

public:
    ClickableLineEdit(QWidget *parent = 0) : QLineEdit(parent){}
    ClickableLineEdit(QString str, QWidget *parent = 0) :
        QLineEdit(str, parent){}

signals:
    void clicked();
};


class ClickableLabel : public QLabel{
    Q_OBJECT
protected:    
    void mousePressEvent(QMouseEvent*){emit clicked();}

public:
    ClickableLabel(QWidget *parent = 0) : QLabel(parent){}

signals:
    void clicked();
};


class ClickableLCDNumber : public QLCDNumber{
    Q_OBJECT
protected:
    void mousePressEvent(QMouseEvent*){emit clicked();}

public:
    ClickableLCDNumber(QWidget *parent = 0) : QLCDNumber(parent){}

signals:
    void clicked();
};


class ClickableFrame : public QFrame{
    Q_OBJECT
protected:
    void mousePressEvent(QMouseEvent*){emit clicked();}

public:
    ClickableFrame(QWidget *parent = 0) : QFrame(parent){}

signals:
    void clicked();
};


class UnClickablePB : public QPushButton{
    Q_OBJECT
protected:
    void mousePressEvent(QMouseEvent*){emit clicked();}

public:
    UnClickablePB(QWidget *parent = 0) : QPushButton(parent){}
};


extern void addClickable(QLineEdit ** body);
extern void addClickable(QLabel ** body);
extern void addClickable(QLCDNumber ** body);


#endif // CLICKABLEWIDGETS

