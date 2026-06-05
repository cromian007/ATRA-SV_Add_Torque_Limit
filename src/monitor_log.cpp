#include "monitor_log.h"
#include "systemstatus.h"
#include "monitor_log_system.h"
#include "monitor_log_error.h"
#include "comm_log.h"

monitor_log* monitor_log::m_pInstance = NULL;

monitor_log* monitor_log::getInstance(){
    if(m_pInstance == NULL){
        m_pInstance = new monitor_log();
    }

    return m_pInstance;
}

monitor_log::monitor_log(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 312));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("SYSTEM LOG", new monitor_log_system(this), SECU_MONITOR_SYSTEMLOG);
    addMenu("ERROR LOG", new monitor_log_error(this), SECU_MONITOR_ERRORLOG);
    addMenu("COMMAND LOG", comm_log::getInstance(), SECU_MONITOR_COMMLOG);

    alignBtnsHorizontal(5);
}

