#include "form_monitor.h"
#include "monitor_log.h"

#include "dlg_login.h"
#include "monitor_axis.h"
#include "monitordriver.h"
#include "monitorios.h"
#include "monitor_awc.h"
#include "monitor_driver_error.h"

#include <QDebug>

Form_monitor::Form_monitor(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 400);
//    setFrame(QRect(0, 0, 620, 50), QRect(0, 50, 620, 350));
    setGeometry(0, 0, 793, 500);
    setFrame(QRect(0, 0, 793, 62), QRect(0, 62, 793, 437));

    addMenu("DIO", new MonitorIOs(this));
    addMenu("LOG", monitor_log::getInstance());
    addMenu("AXIS", new monitor_axis(this));
    addMenu("DRIVER", new MonitorDriver(this), SECU_MONITOR_DRIVER);
    addMenu("DRIVER\nERROR", new monitor_driver_error(this),SECU_MONITOR_DRIVER_ERROR);

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) \
    || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) \
    || (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) \
    || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P) \
    || (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)||\
    (CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT) ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)
    addMenu("AWC MONITOR", monitor_awc::getInstance(), SECU_MONITOR_AWC);
#endif

    alignBtnsHorizontal(6);
}

