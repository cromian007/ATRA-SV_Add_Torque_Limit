#include "boolpushbutton.h"

BoolPushButton::BoolPushButton(bool bOn, QString strType, QWidget *parent)
    : QPushButton (parent), m_strType(strType)
{
    this->setCheckable(true);
    this->setChecked(bOn);
    SetBtn();
    connect(this, SIGNAL(clicked()), this, SLOT(clickedBtn()));
}

BoolPushButton::~BoolPushButton()
{

}

void BoolPushButton::SetBtn()
{
    if(this->isChecked())
        this->setChecked(true);
    else
        this->setChecked(false);

    SetText();
}

void BoolPushButton::SetBtn(bool bOn)
{
    if(bOn)
        this->setChecked(true);
    else
        this->setChecked(false);

    SetText();
}

void BoolPushButton::SetText()
{
    if(m_strType == "CHECK")
    {
        if(this->isChecked())
            this->setText("Check");
        else
            this->setText("Uncheck");
    }
    else if(m_strType == "ENABLE")
    {
        if(this->isChecked())
            this->setText("Enable");
        else
            this->setText("Disable");
    }
    else if(m_strType == "ONOFF")
    {
        if(this->isChecked())
            this->setText("On");
        else
            this->setText("Off");
    }
    else if(m_strType == "NEG_POS")
    {
        if(this->isChecked())
            this->setText("Positive");
        else
            this->setText("Negative");
    }
    else if(m_strType == "MOTION_METHOD")
    {
        if(this->isChecked())
            this->setText("Linear");
        else
            this->setText("R-theta");
    }
    else if(m_strType == "SLAVE_METHOD")
    {
        if(this->isChecked())
            this->setText("Linear");
        else
            this->setText("Relative");
    }
}

void BoolPushButton::clickedBtn()
{
    SetBtn();
}

BoolPushButton* addBoolButton(QPushButton **body, bool bOn, QString strType)
{
    QWidget* parentWidget = qobject_cast<QWidget*>((*body)->parent());

    BoolPushButton* subject = new BoolPushButton(bOn, strType, parentWidget);

    subject->setGeometry((*body)->geometry());
    subject->setFocusPolicy(Qt::NoFocus);

    (*body)->close();
    (*body) = subject;

    return subject;
}
