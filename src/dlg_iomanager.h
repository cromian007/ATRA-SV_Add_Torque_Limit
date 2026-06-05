#ifndef DLG_IOMANAGER_H
#define DLG_IOMANAGER_H

#include <QDialog>

#include "define_default.h"


namespace Ui{
class dlg_iomanager;
}

/**
 * @brief The dlg_iomanager class
 *
 *      DIO information editor dialog
 *
 */
class dlg_iomanager : public QDialog{
    Q_OBJECT
private:
    /**
     * @brief ui :              Format of dialog
     */
    Ui::dlg_iomanager *ui;
    /**
     * @brief setIO :           Information of DIO
     */
    DIO setIO;

public:
    /**
     * @brief dlg_iomanager :   Constructor of dialog
     * @param parent :          Parent class
     */
    explicit dlg_iomanager(QWidget *parent = 0);
    /**
     * @brief ~dlg_iomanager :  Destructor of dialog
     */
    ~dlg_iomanager();
    /**
     * @brief setting :         Set buttons and text state of dialog
     * @param ioinfo :          Setting information
     */
    void setting(DIO ioinfo);
    /**
     * @brief getSetIO :        Getter of DIO information
     * @return :                DIO information
     */
    DIO getSetIO();

private slots:
    /**
     * @brief handleButton :    Execute button fuction
     */
    void handleButton();
};

#endif // DLG_IOMANAGER_H
