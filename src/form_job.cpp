
#include "form_job.h"
#include "job_teach.h"
#include "job_test.h"
#include "job_jobeditor.h"

Form_job::Form_job(QWidget *parent) : FormSubMenu(parent){
//    setGeometry(0, 0, 620, 400);
//    setFrame(QRect(0, 0, 620, 50), QRect(0, 50, 620, 350));
    setGeometry(0, 0, 793, 500);
    setFrame(QRect(0, 0, 793, 62), QRect(0, 62, 793, 437));

    addMenu("TEACH", new job_teach(this));
    addMenu("JOB EDITOR", new job_jobeditor(this));
    addMenu("TEST", new job_test(this));

    alignBtnsHorizontal(5);
}

