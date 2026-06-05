#ifndef COREROBOTDEFINE
#define COREROBOTDEFINE

#define IS_CUIECAT      true

#ifdef DEF_TYPE_LIB
#include "cuiapi.h"
#include "cuifunc.h"
#if IS_CUIECAT
#include "cuiecat.h"
extern CUIEcat* crEcat;
#endif
extern CUIApp* nrobo;
#else
#include "cnrobo.h"

extern CNRobo* nrobo;
#endif
#include "cnerror.h"

#define DEF_CR_PASSWORD             "corerobot"
#define DEF_CR_TRANS_NUM_AXIS       6
#define DEF_CR_DI_NUM_ARRAY         4
#define DEF_CR_DO_NUM_ARRAY         4

#define DEF_NUM_MACRO_THREAD        2

extern int coreSetSpeed(float speed);
extern int coreProgStop(int taskId);

#endif // COREROBOTDEFINE

