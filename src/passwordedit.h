#ifndef PASSWORDEDIT_H
#define PASSWORDEDIT_H

#include <QDialog>

#include "setup_device_client.h"


namespace Ui {
class PasswordEdit;
}

/**
 * @brief The PasswordEdit class
 *
 *      Password edit dialog
 *
 */
class PasswordEdit : public QDialog{
    Q_OBJECT
private:
    /**
     * @brief ui :              Format of dialog
     */
    Ui::PasswordEdit *ui;
    /**
     * @brief isSecond :        Is second input or not
     */
    bool isSecond;
    /**
     * @brief curLevel :        Current client level
     */
    LOGIN_LEVEL curLevel;

public:
    /**
      * @brief pw_1st :         First input password
      */
    QString pw_1st;
    /**
     * @brief pw_2nd :          Second input password
     */
    QString pw_2nd;

private:
    /**
     * @brief ckLength :        Check is password length ok
     * @return :                Result of checking
     */
    bool ckLength();
    /**
     * @brief ckPassword :      Check is first and second password same
     * @return :                Result of checking
     */
    bool ckPassword();

public:
    /**
     * @brief PasswordEdit :    Constructor of password edit dialog
     * @param parent :          Parent class
     */
    explicit PasswordEdit(QWidget *parent = 0);
    /**
     * @brief ~PasswordEdit :   Destructor of password edit dialog
     */
    ~PasswordEdit();
    /**
      * @brief setLevel :       Set current client level
      * @param lev :            Client level
      */
     void setLevel(LOGIN_LEVEL lev);

private slots:
     /**
     * @brief handdleButton :   Execute button fuction
     */
    void handdleButton();
};

#endif // PASSWORDEDIT_H
