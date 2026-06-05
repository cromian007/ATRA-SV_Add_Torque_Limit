//#include "pch.h"
#include "datamanager_robo.h"
#include "define_default.h"
#include "json_base.h"
#include <QDebug>
#include <cmath>

QList<RDataList> m_listDataList1;
int m_nDataCnt1;

DataManager_Robo::DataManager_Robo(RDataList *data, int arrSize, bool g_3p) : m_nDataCnt(arrSize)
{
    m_nStation = 1;
    m_nUseDataCnt = 0;

    if(data == NULL)
    {
        InitializeRLists(g_3p);
    }
    else
    {
        //not used
        for(int i = 0; i < m_nDataCnt; i++)
        {
            m_listDataList.push_back(data[i]);
            if(data[i].bUseValue)
                m_nUseDataCnt++;
        }
    }
    GetAllValueRobo();
    GetValueRobo();
}

DataManager_Robo::~DataManager_Robo()
{

}

void DataManager_Robo::Save(int nStn)
{
    cn_variant value;
    QStringList valNames;
    QList<cn_variant> values;

    valNames.clear();
    values.clear();

    for(int i = 0; i < m_nDataCnt; i++)
    {
        if(m_listDataList[i].bUseValue)
        {
            if(nStn == 0)
                valNames.append(m_listDataList[i].strValName.arg(m_nStation));
            else
                valNames.append(m_listDataList[i].strValName.arg(nStn));

            if(m_listDataList[i].strValueType == UI8)
            {
                value.type = CNVAR_UINT8;
                value.val.ui8 = m_listDataValue[i].value.val.ui8;
            }
            else if(m_listDataList[i].strValueType == UI16)
            {
                value.type = CNVAR_UINT16;
                value.val.ui16 = m_listDataValue[i].value.val.ui16;
            }
            else if(m_listDataList[i].strValueType == UI32)
            {
                value.type = CNVAR_UINT32;
                value.val.ui32 = m_listDataValue[i].value.val.ui32;
            }
            else if(m_listDataList[i].strValueType == I8)
            {
                value.type = CNVAR_INT8;
                value.val.i8 = m_listDataValue[i].value.val.i8;
            }
            else if(m_listDataList[i].strValueType == I16)
            {
                value.type = CNVAR_INT16;
                value.val.i16 = m_listDataValue[i].value.val.i16;
            }
            else if(m_listDataList[i].strValueType == I32)
            {
                value.type = CNVAR_INT32;
                value.val.i32 = m_listDataValue[i].value.val.i32;
            }
            else if(m_listDataList[i].strValueType == F32)
            {
                value.type = CNVAR_FLOAT;
                value.val.f32 = m_listDataValue[i].value.val.f32;
            }
            else if(m_listDataList[i].strValueType == F64)
            {
                value.type = CNVAR_DOUBLE;
                value.val.f64 = m_listDataValue[i].value.val.f64;
            }
            else if(m_listDataList[i].strValueType == CH)
            {
                value.type = CNVAR_STRING;

                QByteArray ba = m_listDataValue[i].qValue.toString().toLocal8Bit();
                char *val = ba.data();
                strcpy(value.val.str, val);
            }
            else if(m_listDataList[i].strValueType == JOINT)
            {
                value.type = CNVAR_JOINT;
                value.val.joint = m_listDataValue[i].value.val.joint;
            }
            else if(m_listDataList[i].strValueType == TRANS)
            {
                value.type = CNVAR_TRANS;
                value.val.trans = m_listDataValue[i].value.val.trans;
            }
            else if(m_listDataList[i].strValueType == LOCATION)
            {
                //value.val.location
            }
            else if(m_listDataList[i].strValueType == UC)
            {

            }
            else if(m_listDataList[i].strValueType == SSTR)
            {

            }
            else if(m_listDataList[i].strValueType == DATE)
            {
                value.type = CNVAR_DATE;
                value.val.date = m_listDataValue[i].value.val.date;
            }

            values.append(value);
        }
    }

    nrobo->setVariables(valNames, values);
    nrobo->saveVariable();
    //RoboSystem::instance()->setVariables(valNames, values);
    //RoboSystem::instance()->saveVariable(true, true);
}

void DataManager_Robo::GetValueRobo(int nStn)
{
    if(m_nDataCnt == 0)
        return;

    QStringList valNames;
    QList<cn_variant> values;

    valNames.clear();
    values.clear();
    m_listDataValue.clear();

    for(int i = 0; i < m_nDataCnt; i++)
    {
        if(m_listDataList[i].bUseValue)
        {
            if(nStn == 0)
                valNames.append(m_listDataList[i].strValName.arg(m_nStation));
            else
                valNames.append(m_listDataList[i].strValName.arg(nStn));
        }
    }

    //if(RoboSystem::instance()->getVariables(valNames, values) != 0)
    nrobo->getVariables(valNames, values);
#if 1
    int cnt = 0;
    if(nrobo->getVariables(valNames, values) != 0)
    {
        for(int i = 0; i < m_nDataCnt; i++)
        {
            RDataValue value;
            value.bUse = m_listDataList[i].bUseValue;
            value.strDescription = m_listDataList[i].strDescription;

            if(m_listDataList[i].bUseValue)
            {
                if(m_listDataList[i].strValueType == UI8)
                    value.value.val.ui8 = 0;
                else if(m_listDataList[i].strValueType == UI16)
                    value.value.val.ui16 = 0;
                else if(m_listDataList[i].strValueType == UI32)
                    value.value.val.ui32 = 0;
                else if(m_listDataList[i].strValueType == I8)
                    value.value.val.i8 = 0;
                else if(m_listDataList[i].strValueType == I16)
                    value.value.val.i16 = 0;
                else if(m_listDataList[i].strValueType == I32)
                    value.value.val.i32 = 0;
                else if(m_listDataList[i].strValueType == F32)
                {
                    if(values[cnt].type == CNVAR_STRING)
                    {
                        value.value.val.f32 = m_listDataList[i].dDefaultValue;
                    }
                    else if(values[cnt].type == CNVAR_FLOAT)
                    {
                        if(std::isnan(values[cnt].val.f32))
                        {
                            value.value.val.f32  = m_listDataList[i].dDefaultValue;
                        }
                        else
                        {
                            value.value.val.f32 = values[cnt].val.f32;
                        }
                    }
                }
                else if(m_listDataList[i].strValueType == F64)
                    value.value.val.f64 = 0;
                else if(m_listDataList[i].strValueType == CH)
                    value.qValue = "";
                cnt++;
            }
            m_listDataValue.push_back(value);
        }

        return;
    }
#endif

    cnt = 0;
    for(int i = 0; i < m_nDataCnt; i++)
    {
        RDataValue value;
        value.bUse = m_listDataList[i].bUseValue;
        value.strDescription = m_listDataList[i].strDescription;

        if(m_listDataList[i].bUseValue)
        {
            if(m_listDataList[i].strValueType == UI8)
                value.value.val.ui8 = values[cnt].val.ui8;
            else if(m_listDataList[i].strValueType == UI16)
                value.value.val.ui16 = values[cnt].val.ui16;
            else if(m_listDataList[i].strValueType == UI32)
                value.value.val.ui32 = values[cnt].val.ui32;
            else if(m_listDataList[i].strValueType == I8)
                value.value.val.i8 = values[cnt].val.i8;
            else if(m_listDataList[i].strValueType == I16)
                value.value.val.i16 = values[cnt].val.i16;
            else if(m_listDataList[i].strValueType == I32)
                value.value.val.i32 = values[cnt].val.i32;
            else if(m_listDataList[i].strValueType == F32)
            {
                if(std::isnan(values[cnt].val.f32))
                {
                    values[cnt].val.f32 = m_listDataList[i].dDefaultValue;
                }
                value.value.val.f32 = values[cnt].val.f32;
            }
            else if(m_listDataList[i].strValueType == F64)
                value.value.val.f64 = values[cnt].val.f64;
            else if(m_listDataList[i].strValueType == CH)
                value.qValue = values[cnt].val.str;
            else if(m_listDataList[i].strValueType == JOINT)
                value.value.val.joint = values[cnt].val.joint;
            else if(m_listDataList[i].strValueType == TRANS)
                value.value.val.trans = values[cnt].val.trans;
            else if(m_listDataList[i].strValueType == LOCATION)
                value.value.val.location = values[cnt].val.location;
            else if(m_listDataList[i].strValueType == UC)
                value.value.val.uc = values[cnt].val.uc;
            else if(m_listDataList[i].strValueType == SSTR)
                value.value.val.sstr = values[cnt].val.sstr;
            else if(m_listDataList[i].strValueType == DATE)
                value.value.val.date = values[cnt].val.date;

            cnt++;
        }
        m_listDataValue.push_back(value);
    }
}

void DataManager_Robo::GetAllValueRobo()
{
    if(m_nDataCnt == 0)
        return;

    QStringList valNames, valNames2;
    QList<cn_variant> values;
    QStringList list;
    QVector<CNR_TP_MSG_STATUS> stVec;   
    //cn_variant value;
    //QString name;

    for(int stn = 1; stn <= DEF_MAX_NUM_STATION; stn ++)
    {
        valNames.clear();
        values.clear();

        for(int i = 0; i < m_nDataCnt; i++)
        {
            if(m_listDataList[i].bUseValue)
            {
                valNames.append(m_listDataList[i].strValName.arg(stn));
            }

        }

        //if(RoboSystem::instance()->getVariables(valNames, values) != 0)
        int cnt = 0;
        int checkCnt = 0;
        values.clear();
        if(nrobo->getVariables(valNames, values) != 0)
        {
            for(int i = 0; i < m_nDataCnt; i++)
            {
                RDataValue value;
                value.bUse = m_listDataList[i].bUseValue;
                value.strDescription = m_listDataList[i].strDescription;

                if(m_listDataList[i].bUseValue)
                {
                    if(m_listDataList[i].strValueType == F32)
                    {
                        if(values[cnt].type == CNVAR_STRING)
                        {
                            checkCnt++;
                        }
                    }

                    cnt++;

                    if(i == m_nDataCnt - 1)
                    {
                        if(valNames.size() != checkCnt && checkCnt > 0)
                        {
                            list.append(QString(" Station %1 data is not exist!!").arg(stn));
                            stVec.append(CNR_TP_MSG_ERROR);
                        }

                        checkCnt = 0;
                    }
                }
                //m_listDataValue.push_back(value);
            }
        }
    }

    for(int i = 0; i < list.size(); i++)
    {
        nrobo->enquePrintListItem(stVec[i], list[i]);
    }

}

void DataManager_Robo :: InitializeRLists(bool g_3p)
{
    Json_Base base;
    if(g_3p)
        base.SetPath("/StationParam.json");
    else
        base.SetPath("/StationParam.json");

    m_listDataList = base.LoadRobotAllKeys();
    m_nDataCnt = m_listDataList.size();

    //2025_03_24_shha
    m_listDataList1 = m_listDataList;
    m_nDataCnt1 = m_nDataCnt;

    if(m_nDataCnt == 0) m_strError = base.GetError();
}
