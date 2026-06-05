#include "setuprobot.h"
#include "setupiomanager.h"
#include "setup_zeroing.h"
#include "multiturn_reset.h"
#include "setuptorquelimit.h"
#include "setup_sysio_manager.h"
#include "setup_driver_serial.h"

#ifdef PROTECT_SINGULAR
//2024_02_14_shha protect_singular
#include "./Raon/Manager/CManagerINIWidget.h" //shha
#include "setup_robot_torque_limit.h"
#endif

SetupRobot::SetupRobot(QWidget *parent) : FormSubMenu(parent)
{
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 315));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("DIGITAL I/O", SetupIOManager::getInstance(), SECU_SETUP_IOMANAGER);
    addMenu("ZEROING", new setup_zeroing(this), SECU_SETUP_ZEROING);
    addMenu("ENC RESET", new multiturn_reset(this), SECU_SETUP_MULTITURN);

#if 0
    addMenu("TRQ LIMIT", new SetupTorqueLimit(this), SECU_SETUP_TORQUELIMIT);
#else
    addMenu("TRQ LIMIT", new Setup_Robot_Torque_Limit(this), SECU_SETUP_TORQUELIMIT);
#endif

    addMenu("DRV SERIAL", setup_driver_serial::getInstance(), SECU_DEVELOPER);

#ifdef PROTECT_SINGULAR
    //2024_02_14_shha protect_singular
    addMenu("INISET", new CManagerINIWidget(this), SECU_DEVELOPER);
    alignBtnsHorizontal(6);
#else
        alignBtnsHorizontal(5);
#endif
}

