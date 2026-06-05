#ifndef DLG_MESSAGEBOX_H
#define DLG_MESSAGEBOX_H

#include <QDialog>

#include "define_default.h"

enum MESSAGE{
    MSG_ERROR,
    MSG_INFORM,
    MSG_FORBID,
    MSG_QUESTION,
    MSG_WARNING
};

namespace Ui {
class dlg_messagebox;
}

/**
 * @brief The dlg_messagebox class
 *
 *          Big button message dialog class
 *
 */
class dlg_messagebox : public QDialog{
    Q_OBJECT
private:
    /**
     * @brief ui :              Format of dialog
     */
    Ui::dlg_messagebox *ui;

public:
    /**
     * @brief dlg_messagebox :  Constructor of messagebox dialog
     * @param parent :          Parent class
     */
    explicit dlg_messagebox(QWidget *parent = 0);
    /**
     * @brief ~dlg_messagebox : Destructor of messagebox dialog
     */
    ~dlg_messagebox();
    /**
     * @brief msgInfo :         Set messagebox setting before execute
     * @param kind :            Mode of messagebox
     * @param title :           Title of dialog
     * @param contents :        Text contents of messagebox
     */
    void msgInfo(MESSAGE kind,QString title,QString contents);
};

#endif // DLG_MESSAGEBOX_H
