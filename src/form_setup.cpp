#include "form_setup.h"
#include "setup_device.h"
#include "setuprobot.h"
#include "setupsystem.h"


Form_setup::Form_setup(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 400);
//    setFrame(QRect(0, 0, 620, 50), QRect(0, 50, 620, 350));
    setGeometry(0, 0, 793, 500);
    setFrame(QRect(0, 0, 793, 62), QRect(0, 62, 793, 437));

    addMenu("GUI", new setup_device(this));
    addMenu("ROBOT", new SetupRobot(this));
    addMenu("SYSTEM", new SetupSystem(this));

    alignBtnsHorizontal(5);
}


