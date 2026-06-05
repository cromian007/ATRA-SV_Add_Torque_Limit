#include "unistd.h"
#include "define_default.h"

int coreSetSpeed(float speed){
    int retVal;
    cn_variant value;

    value.val.f32 = speed;

    retVal = nrobo->setVariableData(CN_ROBOT_VARIABLE_NUMBER, VAR_MAIN_SPEED, value, true);
    if(retVal != CN_ERR_NONE)
    {
        return retVal;
    }

    retVal = nrobo->setSpeed(speed);

    if(retVal == CN_ERR_NONE){
        nrobo->saveVariable();
    }

    return retVal;
}

int coreProgStop(int taskId)
{
    //동작 하고있는 macro를 Hold 시킨다.
    //동작 중 hold 시 즉시 멈춘다.
    //getTaskStatus를 확인하여 motion 동작이 hold 되었는지 확인할 수 있지만
    //내부 systeom이 완전히 멈췄는지 확인하기 위해서는 getHoldDoneStatus를
    //사용하여 확인해야한다.

    //getHoldDoneStatus
    //holdProgram 사용시 내부 시스템이 완전히 멈추었는지 확인하기 위해서는 getHoldDoneStatus을 사용하여 확인하여야 한다.

    //getTaskStatus
    //robot의 동작 상태를 return 한다. macro 동작 상태 확인을 할 수 있다. 파일을 load 했을 때 status가 2로 바뀐다.

    int retVal;
    int maxSleep = 3000;

    retVal = nrobo->holdProgram(taskId);

    if(retVal != CN_ERR_NONE){
        return retVal;
    }

    do{
        if(nrobo->getTaskStatus(taskId) != CNR_TASK_RUNNING)
        {
            break;
        }

        usleep(1000);
    }while(maxSleep-- > 0);

    //if(nrobo->getTaskStatus(taskId) == CNR_TASK_RUNNING) qDebug(">>>>>>>> %s hold fail", Q_FUNC_INFO);

    //2024_10_10_shha
    maxSleep = 3000;
    do
    {
        if(nrobo->getHoldDoneStatus())
        {
            break;
        }

        usleep(1000);
    } while(maxSleep-- > 0);
    //end 2024_10_10_shha

    retVal = nrobo->clearCurProgram(taskId);

    return retVal;
}


