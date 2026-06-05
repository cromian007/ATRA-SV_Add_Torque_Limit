#ifndef DLG_KEYBOARD_H
#define DLG_KEYBOARD_H

#include <QDialog>
#include <QPushButton>
#include <QList>

namespace Ui{
    class dlg_keyboard;
}
/**
 * @brief The dlg_keyboard class
 *
 *      Software keyboard dialog
 */
class dlg_keyboard : public QDialog{
    Q_OBJECT
private:
    /**
     * @brief ui :              Format of widget
     */
    Ui::dlg_keyboard *ui;
    /**
     * @brief buttons :         List of buttons pointer
     */
    QList<QPushButton *> buttons;
public:
    /**
     * @brief dlg_keyboard :    Constructor of object
     * @param parent :          Parent object
     */
    explicit dlg_keyboard(QWidget *parent = 0);
    ~dlg_keyboard();
    /**
     * @brief getSValue :       Getter function of sValue
     * @return :                The string typed
     */
    QString getSValue();

    /**
     * @brief enErrorHandle :   Function enable/disable the error message dialog
     * @param enable :          Enables dialog at true and disables at false
     */
    void enErrorHandle(bool enable);

    /**
     * @brief executeStr :      Execute start after text setted
     * @param oriStr :          Initial text on start
     * @return :                Execute result
     */
    int executeStr(QString oriStr);
    /**
     * @brief keyBoardSetting : Set text
     * @param contents :        Text to set
     */
    void keyBoardSetting(const QString &contents);

    /**
     * @brief sValue :          Real value storage
     * @return :                The string typed
     */
    QString sValue;
    /**
     * @brief keyboard shift function : Alphabet is shifted when you press this button
     */
    void on_btn_shft();

private slots:
    /**
     * @brief handdleButton :   Execute the buttons function
     */
    void handdleButton();
    /**
     * @brief handleError :     Show message on error occur
     * @param msg :             Error message
     * @return :                Message box execute result
     */
    int handleError(const QString &msg);

signals:
    /**
     * @brief error :           Signal function for error
     * @param msg :             Error message
     */
    void error(const QString &msg);
};

#endif // DLG_KEYBOARD_H
