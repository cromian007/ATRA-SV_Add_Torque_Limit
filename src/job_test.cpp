#include "job_test.h"
#include "job_test_ptop.h"
#include "job_test_motion.h"
#include "job_test_run.h"
#include "goto_point.h"
#include "job_test_generalmotion.h"
#include "generalmotion.h"

job_test::job_test(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 315));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("PICK PLACE", job_test_motion::getInstance(), SECU_JOB_PICKPLACE);
#if 0
    addMenu("GENERAL MOTION", job_test_generalmotion::getInstance(), SECU_JOB_GENERALMOTION);
#else
    addMenu("GENERAL MOTION", new GeneralMotion(this) , SECU_JOB_GENERALMOTION);
#endif
    addMenu("GOTO POINT", goto_point::getInstance(), SECU_DEVELOPER);
    addMenu("P TO P", job_test_ptop::getInstance(), SECU_JOB_PTOP);
    addMenu("CYCLE RUN", job_test_run::getInstance(), SECU_JOB_CYCLERUN);

    alignBtnsHorizontal(5);
}

