#include "job_teach.h"
#include "job_test_station.h"
#include "job_teach_jointcoordi.h"
#include "awc_teaching_data.h"
#include "job_teach_mapping.h"

/*
//2024_06_13_shha ATRA-SV
#if CURRENT_ROBOT==ROBOT_NO_ATRA_SV ||\
     CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)
#include "job_teach_mapping.h"
#endif

#if (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G) \
    || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_P) \
    || (CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P)\
    || (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) \
    || (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q)||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||\
    (CURRENT_ROBOT == ROBOT_NO_ATRA_SC)
#include "awc_teaching_data.h"
#endif
*/

job_teach::job_teach(QWidget *parent) : FormSubMenu(parent)
{
//    setGeometry(0, 0, 620, 350);
//    setFrame(QRect(0, 0, 620, 35), QRect(0, 35, 620, 312));
    int MenuCnt=0;
    setGeometry(0, 0, 793, 437);
    setFrame(QRect(0, 0, 793, 43), QRect(0, 43, 793, 390));

    addMenu("JOG", job_teach_jointcoordi::getInstance(), SECU_JOB_JOG);
    MenuCnt++;
    //
    addMenu("STATION", job_test_station::getInstance(), SECU_JOB_STATION);
    MenuCnt++;
    //

//2024_09_05_shha
#if (CURRENT_ROBOT == ROBOT_NO_VACTRA_SP_300) || (CURRENT_ROBOT == ROBOT_NO_VACTRC_Q) \
    ||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)\
    ||(CURRENT_ROBOT == ROBOT_NO_ATRA_SV) ||(CURRENT_ROBOT == ROBOT_NO_ATRA_SC)
    addMenu("AWC TEACH", awc_teaching_data::getInstance(), SECU_JOB_AWCTEACH);
    MenuCnt++;
#endif

//2024_06_13_shha ATRA-SV
#if CURRENT_ROBOT == ROBOT_NO_ATRA_SV || CURRENT_ROBOT == ROBOT_NO_WTR_SD_300_G_3P || (CURRENT_ROBOT == ROBOT_NO_ATRA_SC) ||(CURRENT_ROBOT == ROBOT_NO_VACTRA_ORBIT)
    addMenu("MAPPING", job_teach_mapping::getInstance(), SECU_JOB_JOG);
    MenuCnt++;
#endif

    alignBtnsHorizontal(MenuCnt);
}
