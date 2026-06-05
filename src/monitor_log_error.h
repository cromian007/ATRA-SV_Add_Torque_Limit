#ifndef MONITOR_LOG_ERROR_H
#define MONITOR_LOG_ERROR_H

#include "monitor_log_system.h"

class monitor_log_error : public monitor_log_system
{
public:
    explicit monitor_log_error(QWidget *parent = 0);
};

#endif // MONITOR_LOG_ERROR_H
