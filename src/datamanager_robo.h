#ifndef DATAMANAGER_ROBO_H
#define DATAMANAGER_ROBO_H

#include "define_struct.h"

//# 1번 노드 : Tab 이름
//# 2번 노드 : 데이터 이름
//# 2번 노드 안 Array : 데이터 타입, 데이터 변수 명(Macro Variable), 단위, 최소값,
//                    최대값, Default Value, 콤보박스 사용여부, 콤보박스 리스트, 버튼 사용여부,
//                    버튼 타입(CHECK, ENABLE, ONOFF, NEG_POS), 데이터 값.
//(CHECK, ENABLE, ONOFF, NEG_POS), 데이터 값.(데이터 값은 사실상 큰 의미는 없음. 추후 컨피그와 실 Core데이터 비교 용도로 쓸수도 있어서 추가해 둠.)
//{
//    "PARAM_1": { -> Tab 이름
//        "NUMBER OF SLOT": [ -> 데이터 이름
//            "f32", -> 데이터 타입
//			"stn_numslot[%1]", -> 데이터 변수 명(Macro Variable)
//            "EA", -> 단위
//            0, -> 최소값
//            20, -> 최대값
//            0, -> 초기값(디폴트값)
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

class DataManager_Robo
{
public:
    DataManager_Robo(RDataList* data, int arrSize, bool g_3p);
    ~DataManager_Robo();

    RDataList GetDataList(int idx){return m_listDataList[idx];}
    RDataValue GetDataValue(int idx) {return m_listDataValue[idx];}

    void ClearDataValue() {m_listDataValue.clear();}
    void PushDataValue(RDataValue value) { m_listDataValue.push_back(value);}

    void Save(int nStn = 0);

    void DefalutSave();
    int GetDataSize() {return m_nDataCnt;}
    void SetStn(int nStn) { m_nStation = nStn;}
    void GetValueRobo(int nStn = 0);
    void GetAllValueRobo();
    QString GetError() { return m_strError; }

private:
    QList<RDataList> m_listDataList;
    QList<RDataValue> m_listDataValue;
    int m_nDataCnt;
    int m_nUseDataCnt;
    int m_nStation;
    QString m_strError;

    void InitializeRLists(bool g_3p);
};

//2025_03_24_shha
extern QList<RDataList> m_listDataList1;
extern int m_nDataCnt1;

#endif // DATAMANAGER_ROBO_H
