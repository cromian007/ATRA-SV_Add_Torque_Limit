//#include "pch.h"
#include "dlg_numpad.h"
#include "ui_dlg_numpad.h"
#include "mainwindow.h"

Dlg_Numpad::Dlg_Numpad(QWidget *parent) : QDialog(parent),
    ui(new Ui::Dlg_Numpad)
{
    ui->setupUi(this);
    this->setFixedSize(this->width(), this->height());

    setWindowTitle("Input Number");
    m_fValue = 0.0f;

    m_strCurLocation = "";

    m_dMin = -999;
    m_dMax = 999;

    QString str = QString(tr("Min : %1 Max : %2")).arg(m_dMin).arg(m_dMax);

    ui->label_setting->setText(str);

    ui->btn_curloca->hide();

    QObjectList elements = this->children();

    foreach(QObject* element, elements)
    {
        if(QWidget* widget = qobject_cast<QWidget*>(element))
        {
            if(widget != ui->numberInput)
            {
                widget->setFocusPolicy(Qt::NoFocus);
            }

            if(QPushButton* button = qobject_cast<QPushButton*>(widget))
                connect(button, SIGNAL(clicked()), this, SLOT(handleButton()));
        }
    }

    setModal(true);
}

Dlg_Numpad::~Dlg_Numpad()
{
    delete ui;
}

int Dlg_Numpad::execCurLoca()
{
    ui->btn_curloca->show();

    return QDialog::exec();
}

int Dlg_Numpad::exec()
{
    ui->btn_curloca->hide();

    return QDialog::exec();
}

void Dlg_Numpad::setCurLocaFunction(QString str)
{
    m_strCurLocation = str;
}

void Dlg_Numpad::handleButton()
{
    if(QPushButton* btn = qobject_cast<QPushButton*>(sender()))
    {
        if((btn->text().length() == 1) && (btn->text().at(0).isNumber()))
        {
            ui->numberInput->insert(btn->text());
        }
        else if(btn == ui->btnDot)
        {
            if(!ui->numberInput->text().contains("."))
            {
                if((ui->numberInput->text().length() == 0) ||
                        (ui->numberInput->text() == "-"))
                {
                    ui->numberInput->insert("0");
                }
                ui->numberInput->insert(".");
            }
        }
        else if(btn == ui->btnDel)
        {
            ui->numberInput->backspace();
        }
        else if(btn == ui->btnClear)
        {
            ui->numberInput->clear();
        }
        else if(btn == ui->btnMinus)
        {
            if(ui->numberInput->text().contains("-"))
            {
                ui->numberInput->setText(ui->numberInput->text().remove("-"));
            }
            else
            {
                ui->numberInput->setText(ui->numberInput->text().insert(0, "-"));
            }
        }
        else if(btn == ui->btnCancel)
        {
            reject();
        }
        else if(btn == ui->btnOK)
        {
            if(ui->numberInput->text().length() == 0)
            {
                dlg_messagebox message;
                message.msgInfo(MSG_FORBID, "INPUT", "Input the number!");
                message.exec();
                return;
            }
            else
            {
                bool isOk;

                m_fValue = ui->numberInput->text().toFloat(&isOk);
                if(m_fValue < m_dMin || m_fValue > m_dMax)
                { 
                    dlg_messagebox message;
                    message.msgInfo(MSG_FORBID, "ERROR", "Check min, max value..");
                    message.exec();
                    return;
                }
                if(isOk)
                    accept();
                else
                {
                    dlg_messagebox message;
                    message.msgInfo(MSG_FORBID, "INPUT", "Input the number!");
                    message.exec();
                    return;
                }
            }
        }
        else if(btn == ui->btn_curloca)
        {
            if(m_strCurLocation != "")
            {
                ui->numberInput->setText(m_strCurLocation);
            }
        }
        else
        {
            dlg_messagebox message;
            message.msgInfo(MSG_FORBID, "INPUT", "Input the number!");
            message.exec();
            return;
        }
    }
    else
    {
        dlg_messagebox message;
        message.msgInfo(MSG_FORBID, "INPUT", "Input the number!");
        message.exec();
        return;
    }
}

float Dlg_Numpad::getFValue()
{
    return m_fValue;
}

void Dlg_Numpad::autoPosition(QWidget *hint)
{
    //QWidget* parentWidget = MainWindow::getInstance()->
    //                            getSubMenu()->widgetFrame;
    //QWidget* parentWidget = Mediator::instance()->GetSubWindow();
    //QPoint targetPos;
    //
    //targetPos.setX(parentWidget->width() - width() - 5);
    //targetPos.setY(parentWidget->height() - height() - 35);
    //
    //if(hint){
    //    QPoint hintPos = hint->mapTo(parentWidget, QPoint(0, 0));
    //
    //    if((hintPos.x() + (hint->width() / 2.0))
    //                    > (parentWidget->width() / 2.0)){
    //        targetPos.setX(0);
    //    }
    //
    //    if((hintPos.y() + (hint->height() /2.0))
    //                    > (parentWidget->height() / 2.0)){
    //        targetPos.setY(0);
    //    }
    //}
    //
    //move(parentWidget->mapToGlobal(targetPos));
}

void Dlg_Numpad::setPrevValue(QString strValue)
{
    ui->prevValue->setText(strValue);
}

void Dlg_Numpad::setMinMaxValue(double dMin, double dMax)
{
    m_dMin = dMin;
    m_dMax = dMax;
    QString str = QString(tr("Min : %1 Max : %2")).arg(dMin).arg(dMax);

    ui->label_setting->setText(str);
}

void Dlg_Numpad::setType(NUMTYPE nType)
{
    switch (nType)
    {
        case INTEGRAL:
        {
            ui->btnDot->setEnabled(false);
        }
        break;

        case FLOAT:
        {

        }
        break;

        case UNSIGNED_INTEGRAL:
        {
            if(m_dMin < 0)
                m_dMin = 0;

            setMinMaxValue(m_dMin, m_dMax);

            ui->btnDot->setEnabled(false);
            ui->btnMinus->setEnabled(false);
        }
        break;

        case UNSIGNED_FLOAT:
        {
            if(m_dMin < 0)
                m_dMin = 0;

            setMinMaxValue(m_dMin, m_dMax);

            ui->btnMinus->setEnabled(false);
        }
        break;
    }
}

