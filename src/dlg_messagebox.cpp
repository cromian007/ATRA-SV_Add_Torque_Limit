#include "dlg_messagebox.h"
#include "ui_dlg_messagebox.h"


dlg_messagebox::dlg_messagebox(QWidget *parent) : QDialog(parent),
        ui(new Ui::dlg_messagebox){
    ui->setupUi(this);

    ui->lab_icon->setScaledContents(true);

    connect(ui->btn_1, SIGNAL(clicked(bool)), this, SLOT(accept()));
    connect(ui->btn_2, SIGNAL(clicked(bool)), this, SLOT(reject()));
}

dlg_messagebox::~dlg_messagebox(){
    delete ui;
}

void dlg_messagebox::msgInfo(MESSAGE kind, QString title, QString contents){
    switch(kind){
        case MSG_INFORM:
            ui->lab_icon->setPixmap(QPixmap(":/icon/resource/mainwin_ready_on.png"));

            ui->btn_1->setText("OK");
            ui->btn_1->setGeometry(290, 120, 250, 50);
            ui->btn_2->setGeometry(0, 0, 0, 0);
            break;

        case MSG_FORBID:
            ui->lab_icon->setPixmap(QPixmap(":/icon/resource/unable.png"));

            ui->btn_1->setText("OK");
            ui->btn_1->setGeometry(290, 120, 250, 50);
            ui->btn_2->setGeometry(0, 0, 0, 0);
            break;

        case MSG_ERROR:
            ui->lab_icon->setPixmap(QPixmap(":/icon/resource/error_on.png"));

            ui->btn_1->setText("RESET");
            ui->btn_2->setText("CLOSE");
            ui->btn_1->setGeometry(150, 120, 190, 50);
            ui->btn_2->setGeometry(350, 120, 190, 50);
            break;

        case MSG_QUESTION:
            ui->lab_icon->setPixmap(QPixmap(":/icon/resource/help.png"));

            ui->btn_1->setText("YES");
            ui->btn_2->setText("NO");
            ui->btn_1->setGeometry(150, 120, 190, 50);
            ui->btn_2->setGeometry(350, 120, 190, 50);
            break;

        case MSG_WARNING:
            ui->lab_icon->setPixmap(QPixmap(":/icon/resource/warning_16.png"));

            ui->btn_1->setText("OK");
            ui->btn_1->setGeometry(290, 120, 250, 50);
            ui->btn_2->setGeometry(0, 0, 0, 0);
            break;

        default :
            ui->lab_icon->setGeometry(0, 0, 0, 0);
            ui->btn_1->setGeometry(0, 0, 0, 0);
            ui->btn_2->setGeometry(0, 0, 0, 0);
            break;
    }

    setWindowTitle(title);

    ui->lab_contents->setText(contents);
}

