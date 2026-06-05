#include <QProcess>

#include "setupcommserver.h"
#include "ui_setupcommserver.h"

SetupCommServer::SetupCommServer(QWidget *parent) : QWidget(parent),
        ui(new Ui::SetupCommServer){
    ui->setupUi(this);

}

SetupCommServer::~SetupCommServer(){
    delete ui;
}
