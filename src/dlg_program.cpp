#include "dlg_program.h"
#include "ui_dlg_program.h"

#include "dlg_messagebox.h"
#include "define_default.h"
#include "systemstatus.h"

dlg_program::dlg_program(QWidget *parent) : QDialog(parent),
    ui(new Ui::dlg_program),
    system(SystemStatus::getInstance()),
    m_selectedProgram("")
{
    ui->setupUi(this);

    ui->pushButton_dlg_program_open->setText("OPEN");
    ui->pushButton_dlg_program_cancel->setText("CANCEL");

    connect(ui->listWidget_dlg_program, SIGNAL(currentTextChanged(QString)),
        this, SLOT(onItemChanged(QString)));

    /* load program list */
    QStringList programs;

    nrobo->getPrograms(programs);
    ui->listWidget_dlg_program->addItems(programs);
}

dlg_program::~dlg_program()
{
    delete ui;
}

void dlg_program::on_pushButton_dlg_program_open_clicked()
{
    QDialog::accept();
}

void dlg_program::on_pushButton_dlg_program_cancel_clicked()
{
    QDialog::reject();
}

void dlg_program::onItemChanged(QString item)
{
    m_selectedProgram = item;
    ui->lineEdit_dlg_program->setText(m_selectedProgram);
}

void dlg_program::on_listWidget_dlg_program_itemDoubleClicked(QListWidgetItem *item)
{
    m_selectedProgram = item->text();

    QDialog::accept();
}

void dlg_program::on_btn_del_clicked(){
    dlg_messagebox msgq;
    dlg_messagebox msg;
    QString prgName;

    if(system->getMode() != TEACH_MANUAL){
        msg.msgInfo(MSG_FORBID, "critical",
                            "You must Delete the Macro on Manual Mode...");
        msg.exec();
        return;
    }

    prgName = ui->lineEdit_dlg_program->text();

    msgq.msgInfo(MSG_QUESTION, "Delete", "Are you sure\nyou want to delete?");

    if(msgq.exec()){
        if(nrobo->deleteProgram(prgName) == CN_ERR_NONE){
            msg.msgInfo(MSG_INFORM, "Delete", "Delete complete!!");
            msg.exec();

            //list reset
            QStringList prgList;

            ui->listWidget_dlg_program->clear();
            nrobo->getPrograms(prgList);

            for(int i=0; i< prgList.size(); i++){
                ui->listWidget_dlg_program->addItem(prgList[i]);
            }
        }
    }
    else return;

}
