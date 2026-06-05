#include "setupsystem.h"
#include "setuphostmanager.h"
#include "setup_interlock.h"
#include "setup_sysio_manager.h"
#include "setup_device_actualtime.h"

SetupSystem::SetupSystem(QWidget *parent) :
        FormSubMenu(parent){
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 315));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("SYSTEM I/O", setup_sysio_manager::getInstance(), SECU_DEVELOPER);
    addMenu("HOST MANAGER", new SetupHostManager(this), SECU_DEVELOPER);
    addMenu("INTERLOCK", setup_interlock::getInstance(), SECU_SETUP_INTERLOCK);
    addMenu("OPERATING TIME", setup_device_actualtime::getInstance(),SECU_SETUP_ACTUALTIME);

    alignBtnsHorizontal(5);
}

