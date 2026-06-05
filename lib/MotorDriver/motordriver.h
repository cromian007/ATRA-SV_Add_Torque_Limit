#ifndef MOTORDRIVER_H
#define MOTORDRIVER_H

#include <QObject>
#include <QMap>

#include "def_pana_params.h"

class MotorDriver : public QObject{
    Q_OBJECT
private:
    static MotorDriver* instance;

private:
    explicit MotorDriver(QObject *parent = 0);

public:
    static MotorDriver* getInstance();
    QString uintToHexString(unsigned int intNum, unsigned int length = 0);
    QString unitToString(unsigned int unit);
    QString dataTypeToString(ENUM_DATATYPE dataType);
    unsigned int dataTypeToFlag(ENUM_DATATYPE dataType);
    QString accessToString(ENUM_ACCESS access);
    void enNegEdgeFlag(unsigned int *probeFuncFlag);
    void enPosEdgeFlag(unsigned int *probeFuncFlag);
    void disProbFlag(unsigned int *probeFuncFlag);
    bool isNegValStored(unsigned long dataFlag);
    bool isPosValStored(unsigned long dataFlag);
    QList<STRUCT_PANA> getServoParamList();
    QList<STRUCT_PANA> getDriverProfileList();
    QMap<QString, QString> structToMap(STRUCT_PANA stPana);
    int getSdoFlag(STRUCT_PANA stPana);
    bool findByIndex(int index, int subIndex, QList<STRUCT_PANA> input,
                            STRUCT_PANA &output);
    bool findByIndex(int index, int subIndex, STRUCT_PANA *input, int inputSize,
                            STRUCT_PANA &output);
    bool findByIndex(QString indexStr, QList<STRUCT_PANA> input,STRUCT_PANA &output);
    unsigned long StringDataToULong(QString data, ENUM_DATATYPE type);
    unsigned long StringDataToULong(QString data, STRUCT_PANA stPana);
    QString uLongDataToString(unsigned long data, ENUM_DATATYPE type);
    QString uLongDataToString(unsigned long data, STRUCT_PANA stPana);
};

#endif // MOTORDRIVER_H
