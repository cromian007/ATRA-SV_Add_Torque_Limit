#include "dlg_save.h"
#include "ui_dlg_save.h"
#include "dlg_keyboard.h"
#include "dlg_messagebox.h"
#include <QDir>

Dlg_Save::Dlg_Save(QString path, QWidget *parent) :
    QDialog(parent),
    m_strPath(path),
    ui(new Ui::Dlg_Save)
{
    ui->setupUi(this);

    Initialize();
}

Dlg_Save::~Dlg_Save()
{
    delete ui;
}

void Dlg_Save::Initialize()
{
    initUI();
    initConnect();
}

void Dlg_Save::initUI()
{
    m_strSaveMotion = "";

    ui->listWidget->clear();

    QDir motionDir(m_strPath);

    ui->listWidget->addItems(motionDir.entryList(QDir::Files, QDir::Name));

    m_lineEdit = QSharedPointer<ClickableLineEdit>(new ClickableLineEdit());
    ui->horizontalLayout->addWidget(m_lineEdit.data());
}

void Dlg_Save::initConnect()
{
    connect(ui->btn_save, SIGNAL(clicked()), this, SLOT(Save()));
    connect(ui->btn_cancel, SIGNAL(clicked()), this, SLOT(Cancel()));
    connect(m_lineEdit.data(), SIGNAL(clicked()), this, SLOT(clickedLineEdit()));
    connect(ui->listWidget, SIGNAL(itemClicked(QListWidgetItem*)), this, SLOT(listItemClicked(QListWidgetItem*)));
}

void Dlg_Save::Save()
{
    dlg_messagebox message;
    message.msgInfo(MSG_QUESTION, "rewrite", "Are you rewrite?");
    m_strSaveMotion = m_lineEdit->text();

    QDir motionDir(m_strPath);
    if(motionDir.entryList(QDir::Files, QDir::Name).contains(m_strSaveMotion))
    {
        if(message.exec() == QDialog::Rejected)
        {
            m_strSaveMotion = "";
            return;
        }
        else
        {
            QDialog::accept();
        }
    }
    else
    {
        QDialog::accept();
    }
}

void Dlg_Save::Cancel()
{
    QDialog::reject();
}

void Dlg_Save::listItemClicked(QListWidgetItem *item)
{
    m_lineEdit->setText(item->text());
}

void Dlg_Save::clickedLineEdit()
{
    QString strTemp;
    dlg_keyboard dlg(this);

    if(dlg.exec() == QDialog::Accepted)
    {
        strTemp = dlg.getSValue();
        m_lineEdit->setText(strTemp);
    }
}
