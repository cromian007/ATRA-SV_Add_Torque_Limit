#ifndef DLG_LOGIN_H
#define DLG_LOGIN_H

#include <QDialog>

#include "define_default.h"


namespace Ui {
class dlg_login;
}

/**
 * @brief The dlg_login class
 *
 *      Login dialog
 *
 */
class dlg_login : public QDialog{
    Q_OBJECT
private:
    /**
     * @brief ui :              Format of dialog
     */
    Ui::dlg_login *ui;
    /**
     * @brief m_pInstance :     Login dialog class pointer
     */
    static dlg_login* m_pInstance;

private:
    /**
     * @brief dlg_login :       Constructor of login dialog
     * @param parent :          Parent class
     */
    explicit dlg_login(QWidget *parent = 0);
    /**
     * @brief comparePwd :      Check password and login
     */
    void comparePwd();
    LOGIN_LEVEL curLevel;

public:
    /**
     * @brief ~dlg_login :      Destructor of login dialog
     */
    ~dlg_login();
    /**
     * @brief getInstance :     Return class pointer by Singleton pattern
     * @return :                Class pointer
     */
    static dlg_login* getInstance();
    void logOutStatus();
    LOGIN_LEVEL getCurLevel();

signals:
    /**
     * @brief levelChange :     Signal of client level changed
     * @param level :           Changed level
     */
    void levelChange(const LOGIN_LEVEL &level);

private slots:
    /**
     * @brief handdleButton :   Execute button function
     */
    void handdleButton();
};

#endif // DLG_LOGIN_H
