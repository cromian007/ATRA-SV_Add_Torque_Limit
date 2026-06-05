//#include "pch.h"
#include "json_base.h"
#include "prettywriter.h"
#include "stringbuffer.h"
#include "filewritestream.h"

#include <QApplication>
#include <QFile>
#include <QDir>
#include <QDebug>

Json_Base::Json_Base()
{
    m_strError = "";
}

Json_Base::~Json_Base()
{

}

void Json_Base::SetPath(QString strName)
{
    QString strPath = QCoreApplication::applicationDirPath() + "/RaonTec/Config/json";
    QString name = strName;
    m_strFullPath = strPath + name;

    QDir _dir(strPath);
    if(!_dir.exists())
        _dir.mkdir(strPath);

    QFile file(m_strFullPath);
    if(!file.open(QFile::ReadOnly | QFile::Text))
    {
        m_bExistReadData = false;
        m_strError = "The JSON file doesn't exist.\nPlease insert the file and reboot.";
        return;
    }
    else
    {
        QByteArray loadData = file.readAll();
        if(loadData.size() > 0)
        {
            m_bExistReadData = true;
        }
        else
        {
            m_bExistReadData = false;
        }
        m_docJson.Parse<0>(loadData);

        //qDebug() << "JSON DATA : " << m_bExistReadData;
    }
}

void Json_Base::Save(QString strName, QList<DataList> list, QList<DataValue> value)
{
    QString strPath = QCoreApplication::applicationDirPath() + "/RaonTec/Config/json";
    QString name = strName;
    m_strFullPath = strPath + name;

    QFile file(m_strFullPath);
    if(!file.open(QFile::WriteOnly | QFile::Text))
        return;
    else
    {
        QByteArray arr = GetStringBuffer(list, value);

        file.write(arr);

        file.close();
    }
}

QList<DataValue> Json_Base::LoadAllValues()
{
    QList<DataValue> list;
    Value::MemberIterator it;// = m_docJson.MemberBegin();

    if(!m_bExistReadData)
    {
        return list;
    }

    for(it = m_docJson.MemberBegin(); it != m_docJson.MemberEnd(); ++it)
    {
        DataValue data;

        if((*it).value.GetType() == 3) // Object
        {
            list.push_back(GetSectionValue((*it).name.GetString()));

            Value::MemberIterator v;
            for(v = (*m_docJson.FindMember((*it).name.GetString())).value.MemberBegin();
                v != (*m_docJson.FindMember((*it).name.GetString())).value.MemberEnd(); ++v)
            {
                data.strDescription = (*v).name.GetString();

                if((*v).value.GetType() == 4) // Array
                {
                    data.bUse = true;

                    Value::ConstValueIterator itr = (*v).value.Begin();
                    QString strType = itr->GetString();

                    itr = (*v).value.End() - 1;

                    if(strType == "Integral")
                    {
                        data.value = itr->GetInt();
                    }
                    else if(strType == "Double")
                    {
                        data.value = itr->GetDouble();
                    }
                    else if(strType == "String")
                    {
                        data.value = itr->GetString();
                    }
                    else if(strType == "Check" || strType == "Button")
                    {
                        data.value = itr->GetBool();
                    }
                }
                list.push_back(data);
            }
        }
    }
    return list;
}

QList<DataList> Json_Base::LoadAllKeys()
{
    QList<DataList> list;
    Value::MemberIterator it;// = m_docJson.MemberBegin();

    for(it = m_docJson.MemberBegin(); it != m_docJson.MemberEnd(); ++it)
    {
        DataList data;

        if((*it).value.GetType() == 3) // Object
        {
            list.push_back(GetSectionList((*it).name.GetString()));

            Value::MemberIterator v;
            for(v = (*m_docJson.FindMember((*it).name.GetString())).value.MemberBegin();
                v != (*m_docJson.FindMember((*it).name.GetString())).value.MemberEnd(); ++v)
            {
                data.strDescription = (*v).name.GetString();

                if((*v).value.GetType() == 4) // Array
                {
                    int nCnt = 0;
                    for(Value::ConstValueIterator itr = (*v).value.Begin(); itr != (*v).value.End(); ++itr)
                    {
                        if(nCnt == 0)
                        {
                            data.bUseValue = true;
                            data.strValueType = itr->GetString();
                            nCnt++;
                        }
                        else if(nCnt == 1)
                        {
                            data.strUnit = itr->GetString();
                            nCnt++;
                        }
                        else if(nCnt == 2)
                        {
                            data.dMin = itr->GetDouble();
                            nCnt++;
                        }
                        else if(nCnt == 3)
                        {
                            data.dMax = itr->GetDouble();
                            nCnt++;
                        }
                        else if(nCnt == 4)
                        {
                            nCnt = 0;
                        }
                    }
                }
                list.push_back(data);
            }
        }
    }

    return list;
}

QList<RDataValue> Json_Base::LoadRobotAllValues()
{
    //QList<RDataValue> list;
    //Value::MemberIterator it;// = m_docJson.MemberBegin();
    //
    //if(!m_bExistReadData)
    //{
    //    return list;
    //}
    //
    //for(it = m_docJson.MemberBegin(); it != m_docJson.MemberEnd(); ++it)
    //{
    //    RDataValue data;
    //
    //    if((*it).value.GetType() == 3) // Object
    //    {
    //        list.push_back(GetSectionValue((*it).name.GetString()));
    //
    //        Value::MemberIterator v;
    //        for(v = (*m_docJson.FindMember((*it).name.GetString())).value.MemberBegin();
    //            v != (*m_docJson.FindMember((*it).name.GetString())).value.MemberEnd(); ++v)
    //        {
    //            data.strDescription = (*v).name.GetString();
    //
    //            if((*v).value.GetType() == 4) // Array
    //            {
    //                data.bUse = true;
    //
    //                Value::ConstValueIterator itr = (*v).value.Begin();
    //                QString strType = itr->GetString();
    //
    //                itr = (*v).value.End() - 1;
    //
    //                if(strType == INT)
    //                {
    //                    data.value = itr->GetInt();
    //                }
    //                else if(strType == DOUBLE)
    //                {
    //                    data.value = itr->GetDouble();
    //                }
    //                else if(strType == STRING)
    //                {
    //                    data.value = itr->GetString();
    //                }
    //                else if(strType == BOOL_BTN || strType == BOOL_CHECK)
    //                {
    //                    data.value = itr->GetBool();
    //                }
    //            }
    //            list.push_back(data);
    //        }
    //    }
    //}
    //return list;
}

QList<RDataList> Json_Base::LoadRobotAllKeys()
{
    QList<RDataList> list;
    QList<RDataList> unUsedList;
    bool useFlag = true;

    if(!m_docJson.IsObject())
    {
        //LogInstance::instance()->Log(IDX1_LOG_SYSTEM, "JSON object is not exist.");
        qDebug() << "JSON Object is not extist";
        m_strError = "The JSON file is not valid.\nPlease fix the file and reboot.";
        return list;
    }

    Value::MemberIterator it;// = m_docJson.MemberBegin();

    for(it = m_docJson.MemberBegin(); it != m_docJson.MemberEnd(); ++it)
    {
        RDataList data;
        try
        {
            /*************************************************
             enum Type {
                            kNullType = 0,      //!< null
                            kFalseType = 1,     //!< false
                            kTrueType = 2,      //!< true
                            kObjectType = 3,    //!< object
                            kArrayType = 4,     //!< array
                            kStringType = 5,    //!< string
                            kNumberType = 6     //!< number
                        };
             *************************************************/
            if((*it).value.GetType() == 3) // Object => PARAM1,...
            {
#if 1
                //2025_02_28_shha param_used
                //2025_03_19_shha param_used
                useFlag = true;
                const Value& param_used = (*it).value;
                RDataList Section = GetSectionRList((*it).name.GetString());

                if(param_used.HasMember("PARAM_USED") && !param_used["PARAM_USED"].GetBool())
                {
                    //continue;
                    useFlag = false;
                }               
                else
                {
                    //list.push_back(GetSectionRList((*it).name.GetString()));    //PARAM_1, PARAM_2....
                    list.push_back(Section);
                }
#else
                list.push_back(GetSectionRList((*it).name.GetString()));    //PARAM_1, PARAM_2....
#endif
                Value::MemberIterator v;
                for(v = (*m_docJson.FindMember((*it).name.GetString())).value.MemberBegin();
                    v != (*m_docJson.FindMember((*it).name.GetString())).value.MemberEnd(); ++v )
                {
                    data.strDescription = (*v).name.GetString();        //STATION_USE, ....
                    if((*v).value.GetType() == 4) // Array
                    {
                        int nCnt = 0;                        
                        for(Value::ConstValueIterator itr = (*v).value.Begin(); itr != (*v).value.End(); ++itr)
                        {
                            try
                            {
                                if(nCnt == DataType)
                                {
                                    if(itr->IsString())
                                    {
                                        data.bUseValue = true;
                                        data.strValueType = itr->GetString();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataType");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataName)
                                {
                                    if(itr->IsString())
                                    {
                                        data.strValName = itr->GetString();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataName");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataUnit)
                                {
                                    if(itr->IsString())
                                    {
                                        data.strUnit = itr->GetString();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataUnit");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataMin)
                                {
                                    if(itr->IsDouble() || itr->IsInt())
                                    {
                                        data.dMin = itr->GetDouble();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataMin");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataMax)
                                {
                                    if(itr->IsDouble() || itr->IsInt())
                                    {
                                        data.dMax = itr->GetDouble();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataMax");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataDefaultVal)
                                {
                                    if(itr->IsDouble() || itr->IsInt())
                                    {
                                        data.dDefaultValue = itr->GetDouble();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataDefaultVal");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataComboUse)
                                {
                                    if(itr->IsBool())
                                    {
                                        data.bUseCombo = itr->GetBool();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type DataComboUse");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataComboList)
                                {
                                    data.listCombo.clear();
                                    if(itr->IsArray())
                                    {
                                        Value::ConstArray array = itr->GetArray();

                                        for(Value::ConstValueIterator it = array.Begin(); it != array.End(); ++it)
                                        {
                                            if(it->IsString())
                                                data.listCombo.append(it->GetString());
                                        }
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataComboList");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataButtonUse)
                                {
                                    if(itr->IsBool())
                                    {
                                        data.bUseBtn = itr->GetBool();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataButtonUse");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataButtonType)
                                {
                                    if(itr->IsString())
                                    {
                                        data.strBtnType = itr->GetString();
                                    }
                                    else
                                    {
                                        throw std::runtime_error("Invalid data type for DataButtonType");
                                    }
                                    nCnt++;
                                }
                                else if(nCnt == DataVal)
                                {
                                    nCnt = 0;
                                }
                            }
                            catch(const std::runtime_error& e)
                            {
                                m_strError = QString("%1\n(%2).\nPlease fix the file and reboot.").arg(e.what()).arg(data.strDescription);

                                list.clear();
                                return list;

                                //LogInstance::instance()->Log(IDX1_LOG_SYSTEM, QString("Data parsing error : %1").arg(e.what()));
                            }
                        }

                        if(useFlag)
                        {
                            list.push_back(data);
                        }
                        else
                            unUsedList.push_back(data);//2025_03_19_shha param_used
                    }
                    //list.push_back(data);
                }
            } //end if((*it).value.GetType() == 3)
        }
        catch (const std::exception& e)
        {
            m_strError = QString("%1.\nPlease fix the file and reboot.").arg(e.what());
            //LogInstance::instance()->Log(IDX1_LOG_SYSTEM, QString("Error while processing JSON object : %1").arg(e.what()));
            continue;
        }



    }

    if(unUsedList.size() > 0)  setRobotDataDefaultValue(unUsedList);

    return list;
}

DataList Json_Base::GetSectionList(QString name)
{
    DataList data;
    data.strDescription = name;
    data.bUseValue = false;
    data.strValueType = "";
    data.strUnit = "";
    data.dMin = 0;
    data.dMax = 0;
    return data;
}

DataValue Json_Base::GetSectionValue(QString name)
{
    DataValue data;
    data.strDescription = name;
    data.bUse = false;
    data.value = "";
    return data;
}

RDataList Json_Base::GetSectionRList(QString name)
{
    RDataList data;
    data.strDescription = name;
    data.bUseValue = false;         // bUseValue = false 면 Descrition
    data.strValueType = "";
    data.strUnit = "";
    data.dMin = 0;
    data.dMax = 0;
    data.dDefaultValue = 0;
    data.bUseBtn = false;
    data.bUseCombo = false;
    data.strBtnType = "";
    data.listCombo = {};

    return data;
}

QByteArray Json_Base::GetStringBuffer(QList<DataList> list, QList<DataValue> value)
{
    int nSize = list.size();
    Document docJson;
    docJson.SetObject();

    QList<int> nlistObject;
    for(int i = 0; i < nSize; i++)
    {
        if(list[i].bUseValue == false)
            nlistObject.push_back(i);
    }

    for(int i = 0; i < nlistObject.size(); i++)
    {
        if(i == nlistObject.size() - 1)
        {
            SetObject(nlistObject[i], nSize, list, value, docJson);
        }
        else
        {
            SetObject(nlistObject[i], nlistObject[i+1], list, value, docJson);
        }
    }

    StringBuffer sb;
    PrettyWriter<StringBuffer> writer(sb);
    docJson.Accept(writer);

    return sb.GetString();
}

void Json_Base::SetObject(int nStart, int nEnd, QList<DataList> list, QList<DataValue> value, Document &doc)
{
    QString sectionName;
    Document::AllocatorType &allocator = doc.GetAllocator();

    Value object(rapidjson::Type(3));
    for(int i = nStart; i < nEnd; i++)
    {
        if(list[i].bUseValue == false)
        {
            sectionName = list[i].strDescription;
        }
        else
        {
            Value array(rapidjson::Type(4));
            array.PushBack(Value(list[i].strValueType.toStdString().c_str(), allocator).Move(), allocator);
            array.PushBack(Value(list[i].strUnit.toStdString().c_str(), allocator).Move(), allocator);
            array.PushBack(list[i].dMin, allocator);
            array.PushBack(list[i].dMax, allocator);

            if(list[i].strValueType == "Integral")
                array.PushBack(value[i].value.toInt(), allocator);
            else if(list[i].strValueType == "Double")
                array.PushBack(value[i].value.toDouble(), allocator);
            else if(list[i].strValueType == "Button" || list[i].strValueType == "Check")
                array.PushBack(value[i].value.toBool(), allocator);
            else if(list[i].strValueType == "String")
                array.PushBack(Value(value[i].value.toString().toStdString().c_str(), allocator).Move(), allocator);

            object.AddMember(Value(list[i].strDescription.toStdString().c_str(), allocator).Move(), array, allocator);
        }
    }

     doc.AddMember(Value(sectionName.toStdString().c_str(), allocator).Move(), object, allocator);
}


//2025_03_19_shha param_used
void Json_Base :: setRobotDataDefaultValue(QList<RDataList>list)
{
    int i, ret, stn;
    cn_variant value;
    QStringList valNames;
    QList<cn_variant>values;

    for( stn = 1; stn <= DEF_MAX_NUM_STATION; stn ++)
    {
        for(i=0; i < list.size(); i++)
        {
            if(list[i].bUseValue == true)
            {
                valNames.append(list[i].strValName.arg(stn));
                value.type = CNVAR_FLOAT;
                value.val.f32 = static_cast<float>(list[i].dDefaultValue);  //(float)list[i].dDefaultValue;
                values.append(value);
            }
        }

    }
    if(valNames.size() == values.size())
    {
        ret = nrobo->setVariables(valNames, values);
    }
}
//end 2025_03_19_shha param_used
