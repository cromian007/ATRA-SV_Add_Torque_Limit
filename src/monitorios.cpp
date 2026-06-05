#include "monitorios.h"
#include "monitordio.h"


MonitorIOs::MonitorIOs(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 315));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 393));

    addMenu("ROBOT", new MonitorDIO(this, ROBOT), SECU_MONITOR_IO);
    addMenu("SYSTEM", new MonitorDIO(this, SYSTEM), SECU_MONITOR_IO);
    addMenu("EXTERNAL", new MonitorDIO(this, EXTERNAL), SECU_MONITOR_IO);
    addMenu("ALL", new MonitorDIO(this, CATE_ALL), SECU_DEVELOPER);

    alignBtnsHorizontal(5);
}

