#ifndef MONITOR_LOG_H
#define MONITOR_LOG_H

#include "formsubmenu.h"


class monitor_log : public FormSubMenu{
private:
    static monitor_log* m_pInstance;

public:
    static monitor_log* getInstance();

private:
    explicit monitor_log(QWidget *parent = 0);
};

#endif // MONITOR_LOG_H
