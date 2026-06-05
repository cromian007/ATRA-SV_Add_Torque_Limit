#ifndef DLG_NUMBER_H
#define DLG_NUMBER_H

#include <QDialog>


namespace Ui{
class dlg_number;
}

/**
 * @brief The dlg_number class
 *
 *      Software number keyboard dialog
 *
 */
class dlg_number : public QDialog{
    Q_OBJECT
private:
    /**
     * @brief ui :                      Format of dialog
     */
    Ui::dlg_number *ui;
    /**
     * @brief fValue :                  Result float value
     */
    float fValue;
    /**
     * @brief curLocaFunc :             Function pointer for getting current location
     */
    QString (*curLocaFunc)();

public:
    /**
     * @brief dlg_number :              Constructor of dialog
     * @param parent :                  Parent object
     */
    explicit dlg_number(QWidget *parent = 0);
    /**
     * @brief ~dlg_number :             Destructor of dialog
     */
    ~dlg_number();
    /**
     * @brief getFValue :               Getter function of fValue
     * @return : Final number value
     */
    float getFValue();
    /**
     * @brief setCurLocaFunction :      Set function pointer
     */
    void setCurLocaFunction(QString (*func)());
    /**
     * @brief autoPosition :            Set position automatically
     * @param hint :                    Position hint
     */
    void autoPosition(QWidget* hint = NULL);

private slots:
    /**
     * @brief handdleButton :           Execute button function
     */
    void handdleButton();

public slots:
    /**
     * @brief execCurLoca :             Execute dialog with current location button
     * @return :                        Result of dialog execute
     */
    int execCurLoca();
    /**
     * @brief exec :                    Execute dialog without current location button
     * @return :                        Result of dialog execute
     */
    int exec();
};

#endif // DLG_NUMBER_H
