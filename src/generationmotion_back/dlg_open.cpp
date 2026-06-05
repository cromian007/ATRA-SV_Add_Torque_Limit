#include "dlg_open.h"
#include "ui_dlg_open.h"
#include <QDir>

Dlg_Open::Dlg_Open(QString path , QWidget *parent) :
    QDialog(parent),
    m_strPath(path),
    ui(new Ui::Dlg_Open)
{
    ui->setupUi(this);

    m_strSelectedMotion = "";

    InitUI();
}

Dlg_Open::~Dlg_Open()
{
    delete ui;
}

void Dlg_Open::InitUI()
{
    connect(ui->btn_open, SIGNAL(clicked(bool)), this, SLOT(Open()));
    connect(ui->btn_del, SIGNAL(clicked(bool)), this, SLOT(Delete()));
    connect(ui->btn_cancel, SIGNAL(clicked(bool)), this, SLOT(Cancel()));
    connect(ui->btn_up, SIGNAL(clicked(bool)), this, SLOT(Up()));
    connect(ui->btn_down, SIGNAL(clicked(bool)), this, SLOT(Down()));
    connect(ui->listWidget, SIGNAL(itemClicked(QListWidgetItem*)), this, SLOT(listItemClicked(QListWidgetItem*)));
    connect(ui->listWidget, SIGNAL(currentRowChanged(int)), this, SLOT(changedRow(int)));

    ui->btn_up->setIcon(QIcon(":/icon/resource/up.png"));
    ui->btn_up->setIconSize(QSize(20, 20));
    ui->btn_down->setIcon(QIcon(":/icon/resource/down.png"));
    ui->btn_down->setIconSize(QSize(20, 20));

    InputFileNames();
}

void Dlg_Open::InputFileNames()
{
    ui->listWidget->clear();

    QDir motionDir(m_strPath);
    ui->listWidget->addItems(motionDir.entryList(QDir::Files, QDir::Name));
    ui->listWidget->setCurrentRow(0);
}

void Dlg_Open::Open()
{
    m_strSelectedMotion = ui->lineEdit->text();

    if(m_strSelectedMotion != "")
        QDialog::accept();
}

void Dlg_Open::Delete()
{
    if(ui->lineEdit->text() != "")
    {
        QString strRemove;
        strRemove = m_strPath + "/" + ui->lineEdit->text();

        QFile file(strRemove);
        if(file.exists())
        {
            ui->listWidget->clear();

            file.remove();
            InputFileNames();
        }
    }
}

void Dlg_Open::Cancel()
{
    QDialog::reject();
}

void Dlg_Open::Up()
{
    int cur_index = ui->listWidget->currentRow();

    if(cur_index <= 0)
        return;

    ui->listWidget->setCurrentRow(cur_index - 1);
}

void Dlg_Open::Down()
{
    int cur_index = ui->listWidget->currentRow();

    if(cur_index >= ui->listWidget->count() - 1 || cur_index < 0)
        return;

    ui->listWidget->setCurrentRow(cur_index + 1);
}

void Dlg_Open::listItemClicked(QListWidgetItem *item)
{
    if(item != NULL)
        ui->lineEdit->setText(item->text());
}

void Dlg_Open::changedRow(int index)
{
    if(index >= 0)
        ui->lineEdit->setText(ui->listWidget->item(index)->text());
}
