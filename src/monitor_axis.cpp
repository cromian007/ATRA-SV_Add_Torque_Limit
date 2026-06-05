#include "monitor_axis.h"
#include "monitor_axis_torque.h"
#include "monitor_axis_speed.h"
#include "monaxisfollowerr.h"
#include "monitor_axis_overload.h"
#include "monitor_axis_count.h"
#include "monitor_axis_rpm.h"

monitor_axis::monitor_axis(QWidget *parent) :
    FormSubMenu(parent){
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 312));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("TORQUE", new monitor_axis_torque(this), SECU_MONITOR_TORQUE);
    addMenu("SPEED", new monitor_axis_speed(this), SECU_MONITOR_SPEED);
    addMenu("OVER LOAD", new monitor_axis_overload(this), SECU_MONITOR_OVERLOAD);
    addMenu("WORKING COUNT", new monitor_axis_count(this), SECU_MONITOR_COUNT);
    addMenu("RPM", new monitor_axis_rpm(this), SECU_MONITOR_SPEED);
    alignBtnsHorizontal(5);
}
