#ifndef DEFINE_STRUCT_H
#define DEFINE_STRUCT_H

#include "cntype.h"
#include <QString>
#include <QStringList>
#include <QVariant>

struct DataValue
{
    bool bUse;
    QString strDescription;
    QVariant value;
};

struct DataList
{
    QString strDescription;
    QString strValueType;
    QString strUnit;
    bool bUseValue;
    double dMin;
    double dMax;
};

////////////////CN_ROBO//////////////////////////
#define UI8 "ui8"
#define UI16 "ui16"
#define UI32 "ui32"
#define I8 "i8"
#define I16 "i16"
#define I32 "i32"
#define F32 "f32"
#define F64 "f64"
#define CH  "str"
#define JOINT "joint"
#define TRANS "trans"
#define LOCATION "location"
#define UC "uc"
#define SSTR "sstr"
#define DATE "date"


struct RDataValue
{
    bool bUse;
    QString strDescription;
    cn_variant value;
    QVariant qValue;
};

struct RDataList
{
    QString strDescription;
    QString strValueType; // bUseValue = false 면 Descrition
    QString strValName;
    QString strUnit;
    bool bUseValue;
    double dMin;
    double dMax;
    double dDefaultValue;
    bool bUseCombo;
    QStringList listCombo;
    bool bUseBtn;
    QString strBtnType;

};

#endif // DEFINE_STRUCT_H
