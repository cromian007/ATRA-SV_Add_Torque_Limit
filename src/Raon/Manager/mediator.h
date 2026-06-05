#ifndef MEDIATOR_H
#define MEDIATOR_H

#include <QObject>
#include "systemstatus.h"


//
class Mediator : public QObject
{
    Q_OBJECT
public:
    explicit Mediator(QObject *parent = 0);
    ~Mediator();
    static void savePrograms(QString programName = "");
    static int ckFileName(const QString &file);
    int resetBackground(void);


signals:

public slots:

};

#endif // MEDIATOR_H
