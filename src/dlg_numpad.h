#ifndef DLG_NUMPAD_H
#define DLG_NUMPAD_H

#include <QDialog>

enum NUMTYPE
{
    INTEGRAL,
    FLOAT,
    UNSIGNED_INTEGRAL,
    UNSIGNED_FLOAT,
};

namespace Ui {
class Dlg_Numpad;
}

class Dlg_Numpad : public QDialog
{
    Q_OBJECT

public:
    explicit Dlg_Numpad(QWidget *parent = 0);
    ~Dlg_Numpad();
    float getFValue();
    void setCurLocaFunction(QString str);
    void autoPosition(QWidget* hint = NULL);

    void setPrevValue(QString strValue);
    void setMinMaxValue(double dMin, double dMax);
    void setType(NUMTYPE nType);

private slots:
    void handleButton();

public slots:
    int execCurLoca();
    int exec();

private:
    Ui::Dlg_Numpad *ui;
    float m_fValue;
    double m_dMin, m_dMax;
    QString m_strCurLocation;
};

#endif // DLG_NUMPAD_H
