#ifndef JSONBASE_H
#define JSONBASE_H
//# 1번 노드 : Tab 이름
//# 2번 노드 : 데이터 이름
//# 2번 노드 안 Array : 데이터 타입, 데이터 변수 명(Macro Variable), 단위, 최소값, 최대값, 콤보박스 사용여부, 콤보박스 리스트, 버튼 사용여부
//                    , 버튼 타입(CHECK, ENABLE, ONOFF, NEG_POS), 데이터 값.(데이터 값은 사실상 큰 의미는 없음. 추후 컨피그와 실 Core데이터 비교 용도로 쓸수도 있어서 추가해 둠.)
//{
//    "PARAM_1": { -> Tab 이름
//        "NUMBER OF SLOT": [ -> 데이터 이름
//            "f32", -> 데이터 타입
//			"stn_numslot[%1]", -> 데이터 변수 명(Macro Variable)
//            "EA", -> 단위
//            0, -> 최소값
//            20, -> 최대값
//            0, 초기값(디폴트값)
//			true, -> 콤보박스 사용여부
//			["Test1", "Test2", "Test3"], -> 콤보박스 리스트
//			false, -> 버튼 사용여부
//			"", -> 버튼 타입
//            0.0 -> 데이터 값
//        ],
//        "STATION SPEED": [
//            "f32",
//			"stn_young[%1]",
//            "mm",
//            -10.5,
//            20.5,
//			false,
//			[],
//			true,
//			"ONOFF",
//            0.0
//        ]
//    }
//}
#include "define_struct.h"
#include "document.h"
#include "define_default.h"

using namespace rapidjson;

enum{
    DataType,
    DataName,
    DataUnit,
    DataMin,
    DataMax,
    DataDefaultVal,
    DataComboUse,
    DataComboList,
    DataButtonUse,
    DataButtonType,
    DataVal,
};

class Json_Base
{
public:
    Json_Base();
    virtual ~Json_Base();

    void SetPath(QString strName);
    void Save(QString strName, QList<DataList> list, QList<DataValue> value);
    QList<DataValue>    LoadAllValues();
    QList<DataList>     LoadAllKeys();

    QList<RDataValue>   LoadRobotAllValues();
    QList<RDataList>    LoadRobotAllKeys();

    QString GetError() { return m_strError; }

    void setRobotDataDefaultValue(QList<RDataList> list);//2025_03_19_shha param_used

private:
    QString m_strFullPath;
    Document m_docJson;
    bool m_bExistReadData;
    QString m_strError;

    QByteArray GetStringBuffer(QList<DataList> list, QList<DataValue> value);
    void SetObject(int nStart, int nEnd, QList<DataList> list, QList<DataValue> value, Document &doc);
    DataList GetSectionList(QString name);
    DataValue GetSectionValue(QString name);
    RDataList GetSectionRList(QString name);
};

#endif // JSONBASE_H
