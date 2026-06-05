#ifndef SETUPCOMMSERVER_H
#define SETUPCOMMSERVER_H

#include <QWidget>

namespace Ui {
class SetupCommServer;
}

class SetupCommServer : public QWidget
{
    Q_OBJECT

public:
    explicit SetupCommServer(QWidget *parent = 0);
    ~SetupCommServer();

private:
    Ui::SetupCommServer *ui;
};

#endif // SETUPCOMMSERVER_H
