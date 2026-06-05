#include "setup_device.h"
#include "setup_device_client.h"
#include "setup_device_time.h"
#include "setupjogaxis.h"

setup_device::setup_device(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 315));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("SECURITY LEVEL SETUP", setup_device_client::getInstance(), SECU_DEVELOPER);
    addMenu("TIME SETUP", setup_device_time::getInstance(), SECU_SETUP_TIMESETUP);
    addMenu("JOG AXIS", SetupJogAxis::getInstance(), SECU_DEVELOPER);
    alignBtnsHorizontal(5);
}

