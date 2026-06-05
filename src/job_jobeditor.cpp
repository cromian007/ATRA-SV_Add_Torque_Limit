#include "job_jobeditor.h"
#include "job_teach_program.h"
#include "job_teach_data.h"

job_jobeditor::job_jobeditor(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 312));
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("MACRO EDIT", job_teach_program::getInstance(), SECU_JOB_MACROEDIT);
    addMenu("DATA", new job_teach_data(this), SECU_JOB_DATA);

    alignBtnsHorizontal(5);
}

