#ifndef BOOLPUSHBUTTON_H
#define BOOLPUSHBUTTON_H

#include <QPushButton>

//#define BTN_CHECK "CHECK"
//#define BTN_ENABLE "ENABLE"
//#define BTN_ONOFF "ONOFF"
//#define BTN_NEG_POS "NEG_POS"

class BoolPushButton : public QPushButton
{
    Q_OBJECT
public:
    BoolPushButton(bool bOn, QString strType, QWidget *parent = 0);
    virtual ~ BoolPushButton();

    void SetBtn();
    void SetBtn(bool bOn);
    void SetText();
    QString GetType() { return m_strType; }

private:
    QString m_strType;

public slots:
    void clickedBtn();
};

extern BoolPushButton* addBoolButton(QPushButton ** body, bool bOn, QString strType);

#endif // BOOLPUSHBUTTON_H
