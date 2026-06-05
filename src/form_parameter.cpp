#include "form_parameter.h"
#include "para_robotpara.h"
#include "servoparatable.h"
#include "dlg_login.h"
#include "para_servo_torquetable.h"

Form_parameter::Form_parameter(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 400);
//    setFrame(QRect(0, 0, 620, 50), QRect(0, 50, 620, 350));
    setGeometry(0, 0, 793, 500);
    setFrame(QRect(0, 0, 793, 62), QRect(0, 62, 793, 437));

    addMenu("ROBOT PARAMETER", para_robotpara::getInstance(), SECU_PARAM_ROBOTPARAM);
//    addMenu("SERVO PARAMETER", new ServoParaTable(this),SECU_DEVELOPER);

    alignBtnsHorizontal(2);
}

