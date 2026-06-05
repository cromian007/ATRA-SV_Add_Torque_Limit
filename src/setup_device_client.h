#ifndef SETUP_DEVICE_CLIENT_H
#define SETUP_DEVICE_CLIENT_H

#include <QWidget>
#include <QMap>
#include <QSet>
#include <QCheckBox>
#include <QFrame>

#include "define_default.h"
#include "systemstatus.h"


#define DEF_INFO_STR_LEVEL      "SecLevel"
#define DEF_INFO_STR_PASS       "Password"
#define DEF_INFO_STR_CONTENT    "ShowContents"

struct CLIENT_INFO{
    LOGIN_LEVEL level;
    QString password;
    unsigned int showContents;
};

namespace Ui {
class setup_device_client;
}

/**
 * @brief The setup_device_client class
 *
 *          Class to setup clients authority and password
 *
 */
class setup_device_client : public QWidget{
    Q_OBJECT
private:
    /**
     * @brief ui :              Form of this widget
     */
    Ui::setup_device_client *ui;
    /**
     * @brief m_pInstance :     Class pointer for Singleton pattern
     */
    static setup_device_client* m_pInstance;
    /**
     * @brief system :          System status pointer
     */
    SystemStatus* system;
    /**
     * @brief checkBoxMap :     Map of check boxis
     */
    QMap<unsigned int, QCheckBox*> checkBoxMap;
    /**
     * @brief categorySet :     Set of autority category
     */
    QSet<QFrame*> categorySet;
    /**
     * @brief clientMap :       Map of client information
     */
    QMap<LOGIN_LEVEL, CLIENT_INFO> clientMap;
    /**
     * @brief defaultMap :      Map of default client information
     */
    QMap<LOGIN_LEVEL, CLIENT_INFO> defaultMap;
    /**
     * @brief showLevel :       Level of shown information on window
     */
    LOGIN_LEVEL showLevel;
    /**
     * @brief curLevel :        Level of current client
     */
    LOGIN_LEVEL curLevel;

private:
    /**
     * @brief setup_device_client : Constructor of class
     * @param parent :              Parent class
     */
    explicit setup_device_client(QWidget *parent = 0);
    /**
     * @brief initBtns :            Initialize the buttons
     */
    void initBtns();
    /**
     * @brief initCheckBox :        Initialize the check boxis
     */
    void initCheckBox();
    /**
     * @brief writeToServer :       Write client information to file
     * @return :                    Result of writing
     */
    bool writeToServer();
    /**
     * @brief addCheckBox :         Add check box of client autority
     * @param name :                Label text of check box
     * @param catgry :              Category of autority
     * @param flag :                Autority flag of check box
     */
    void addCheckBox(QString name, QFrame* catgry, unsigned int flag = 0);
    /**
     * @brief alignCheckBox :       Align the check boxis
     */
    void alignCheckBox();
    /**
     * @brief dataLoad :            Set check boxis and buttons state by autority
     */
    void dataLoad();
    /**
     * @brief Encrypt :             Encrypt password
     * @param origin :              Origin password
     * @param enStr :               Encrypted password
     */
    void Encrypt(QString origin, QString *enStr);
    /**
     * @brief Decrypt :             Decrypt password
     * @param enStr :               Encrypted password
     * @param deStr :               Decrypted password
     */
    void Decrypt(QString enStr, QString *deStr);

public:
    /**
     * @brief getInstance :         Return class pointer by Singleton pattern
     * @return :                    Class pointer
     */
    static setup_device_client* getInstance();
    /**
     * @brief ~setup_device_client : Destructor of class
     */
    ~setup_device_client();
    /**
     * @brief ckPassword :          Check password
     * @param level :               Client level of checking
     * @param pwd :                 Password to check
     * @return :                    Result of checking
     */
    bool ckPassword(LOGIN_LEVEL level, QString pwd);
    /**
     * @brief getCurLevel :         Get current client level
     * @return :                    Current client level
     */
    LOGIN_LEVEL getCurLevel();

signals:
    /**
     * @brief autorityChanged :     Signal of autority changed
     * @param showFlag :            Flag of autority
     */
    void autorityChanged(const unsigned int &showFlag);

private slots:
    /**
     * @brief on_btn_passwordSet_clicked : Execute password set button function
     */
    void on_btn_passwordSet_clicked();
    /**
     * @brief on_btn_save_clicked : Execute save button fuction
     */
    void on_btn_save_clicked();
    /**
     * @brief levelChange :         Execute up/down button function
     */
    void levelChange();
    /**
     * @brief readFromServer :      Read client information
     * @param isLogin :             Is login finished
     */
    void readFromServer(const bool &isLogin);


public slots :
    /**
     * @brief onLevelChange :       Set parameters by level changed
     * @param level :               Setting level
     */
    void onLevelChange(const LOGIN_LEVEL &level);
};

#endif // SETUP_DEVICE_CLIENT_H
