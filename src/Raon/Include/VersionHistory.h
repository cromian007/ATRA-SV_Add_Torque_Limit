#ifndef VERSTIONINFO
#define VERSTIONINFO

#include "../../define_default.h"
//#endif // VERSTIONINFO

//
#define RAON_UI_VER CUSTOMER ROBOT_VER SW_VERSION
/******************************************************************************************
- UI Ver : 1.00.61_250417
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어:
          //2025_04_16_shha add ErrorCode

- 수정내용
         //2025_04_16_shha add ErrorCode
            ERR_MAPPING_CALIBRATION_NOT_COMPLETE = 257, //0x101
            ERR_MAPPING_WAFER_ABNORMAL_STATUS = 258,    //0x102
            ERR_MAPPING_WAFER_ABNORMAL_WTOW = 259       //0x103
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.61_250414
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어:
          //2025_04_14_shha aligner dx/dy
          //2025_04_15_shha connected status
- 수정내용
         //2025_04_14_shha aligner dx/dy
            얼라이너 보정 데이터 티칭포지션에 적용하는 기능 추가
         //2025_04_15_shha connected status
            통신 연결 상태 모드(manual, auto, remote) 문구에 색깔로 나타내도록 표시
            Green : Connected
            White : Disconnected
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.60_250404
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어:
          //2025_04_04_shha
- 수정내용
         //2025_04_04_shha
          - 통신로그 용량 확장( 10000mb -> 20000mb(20gb), 100개 -> 1000개 )
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.60_250328
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어:
          //2025_03_28_shha
          //2025_03_31_shha
          //2025_03_31_shha Vactra orbit protocol add
          //2025_04_03_shha comm log debugging
- 수정내용
         //2025_03_28_shha
           => awc teach master arm 선택 버튼 추가

         //2025_03_31_shha
           => 해당 구문 segmentation fault 발생으로 주석 처리함 (setup_sysio_manager.cpp)

         //2025_03_31_shha Vactra orbit protocol add
           => vactra orbit protocol 추가  (set station : posl posu, rq station :  posl posu, rq status, set speed, rq speed)
           => 사용 안하는 걸로 결정
         //2025_04_03_shha comm log debugging
           => 통신 로그 파일 삭제 안되는 현상 관련 코드 추가
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.59_250327
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : //2025_03_27_shha
- 수정내용
         //2025_03_27_shha
         min max debug
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.58_250324
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : //2025_03_18_shha protocol add
          //2025_03_19_shha param_used
          //2025_03_20_shha
          //2025_03_24_shha
- 수정내용
         //2025_03_18_shha procol add
         -> 통신 명령어 추가 set map
         //2025_03_19_shha param_used, 2025_03_24_shha
         -> 사용하지 않는 파라미터 숨김 및 초기화
         //2025_03_20_shha
         -> mainwindow 1시간 간격으로 변수 저장하는 구문 삭제
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.57_250312
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : //2025_03_12_shha rq_present debug

- 수정내용
    - rq_present debug
    - SETUP -> ROBOT -> Menu 버튼 이름 약어로 변경
      ENCODER RESET => ENC RESET,
      TORQUE LIMIT => TRQ LIMIT,
      DRIVER SERIAL => DRV SERIAL
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.56_250310
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : //2025_03_10_shha rpm

- 수정내용
    - rpm 화면 추가
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.55_250228
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : //2025_02_28_shha param_used
          //2025_02_28_shha comm_debug

- 수정내용
    - 사용하지 않는 Param 메뉴 숨길 수 있도록 수정
    - rq map mint 명령어 수신시 error 리턴하는 현상 수정
********************************************************************************************/

/******************************************************************************************
- UI Ver : 1.00.54_250212
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
매크로 파일 로딩메뉴 선택시 진행률 표시 되도록 수정
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.53_250210
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
GeneralMotion 이전 셋팅값 유지하도록 수정
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.52_250210
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
파라미터 화면 깨진거 수정
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.51_250207
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
개발자 모드로 로그인 했을 경우에만 Program Load 메뉴 활성화 되도록 수정
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.50_250206
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
Program Loading 전 Servo On 되어 있을 경우 경고 메시지 박스 출력 되도록 수정
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.49_250205
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
  Program loading 추가(program load 완료시 init_values 변수 1로 됨)
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.46_250204
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
  VACTRA Oribit Robot 추가
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.45_250203
- Robot Type :
- Customer :
- Project Code :

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
  mouse 커서 표시 disable.
  통신 프로토콜 추가.
    CMD_EXPICK,
    CMD_EXPLACE,
    CMD_REPICK,
    CMD_REPLACE,
    CMD_AWCCAL
    CMD_SET_WAFER
    CMD_RQ_LOAD
    CMD_RQ_AWC
 *******************************************************************************************/

/******************************************************************************************
- UI Ver : E1ASV_1.00.44_250123
- Robot Type :
- Customer :
- Project Code :


- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : 2025_01_23_shha

- 수정내용
 - Low, Mid, High 단계별 속도 설정 할 수 있도록 메뉴 추가
 *******************************************************************************************/


/******************************************************************************************
- UI Ver : E1ASV_1.00.40_250116
- Robot Type :
- Customer :
- Project Code :


- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
 - general motion 메뉴 변경
 - 개발자 모드 시 속도 설정 메뉴 화면 변경 되도록 수정
 - 로봇 conf 파일에서 L_TYPE 값이 실수 타입일 경우 메인화면 축 이름이 Joint 축 명이 되는 현상 수정
 *******************************************************************************************/


/******************************************************************************************
- UI Ver : E1ASG4_1.00.37_241219,  J1ASG_1.00.37_241219, E1ASV_1.00.37_241219
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASV_1.00.37_241219
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG4_1.00.37_241219
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG_1.00.37_241219

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 :

- 수정내용
 - 리부팅 메뉴 추가
 - Station Param 메뉴 구조 번경
 - Atra Sorce 통합

*******************************************************************************************/

//"E1ASG_1.00.32_241118"
//"J1ASG_1.00.32_241118"
//"E1ASV_1.00.32_241118"
/******************************************************************************************
- UI Ver : E1ASG4_1.00.32_241118,  J1ASG_1.00.32_241118, E1ASV_1.00.32_241118
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASP_1.00.32_241118
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG_1.00.32_241118
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG_1.00.32_241118

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : 2024_11_18_shha

- 수정내용
 - comm_version_01.cpp의 ondone 함수에서 DEF_MACRO_MAP 을 DEF_MACRO_MAP_TEACH로 수정(검색어 : 2024_11_14_shha)
 - DIO 8배수(32, 64, ...) 동작 안되는 현상 수정(검색어 : 240326 jylee)
*******************************************************************************************/

//"E1ASG_1.0.31_241112"
//"J1ASG_1.0.31_241112"
//"E1ASV_1.0.31_241114"
/******************************************************************************************
- UI Ver : E1ASG4_1.0.31_241114,  J1ASG_1.0.31_241114, E1ASV_1.0.30_241114
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASP_1.0.31_241114
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG_1.0.31_241114
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG_1.0.31_241114

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : 2024_11_14_shha

- 수정내용
 - comm_version_01.cpp의 ondone 함수에서 DEF_MACRO_MAP 을 DEF_MACRO_MAP_TEACH로 수정(검색어 : 2024_11_14_shha)
*******************************************************************************************/


//"E1ASG_1.0.30_241112"
//"J1ASG_1.0.30_241112"
//"E1ASP_1.0.30_241112"
/******************************************************************************************
- UI Ver : E1ASG4_1.0.30_241112,  J1ASG_1.0.30_241112, E1ASV_1.0.30_241112
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASP_1.0.30_241112
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG_1.0.30_241112
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG_1.0.30_241112

- 코드 수정 : 하성현
- 적용 유무 :
- update date :2024. 11. 12
- 검색어 : 2024_11_12_shha

- 수정내용
 - 커맨드 로그 화면 버튼 추가 : Line Jump, Page Up, Page Down(검색어 : 2024_11_11_shha, 2024_11_12_shha)
*******************************************************************************************/

//"E1ASG_1.0.29_241107"
//"J1ASG_1.0.29_241107"
//"E1ASP_1.0.29_241107"
/******************************************************************************************
- UI Ver : E1ASG4_1.0.29_241107,  J1ASG_1.0.29_241107, E1ASV_1.0.29_241107
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASP_1.0.29_241107
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG_1.0.29_241107
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG_1.0.28_241107

- 코드 수정 : 하성현
- 적용 유무 :
- update date :
- 검색어 : 2024_11_07_shha


- 수정내용
 - 커맨드 로그 서보on이거나 동작중일때 리턴 하도록 수정 ( 검색어 : 2024_11_07_shha)
*******************************************************************************************/

//"E1ASG__CG44_1.0.28_241104"
//"J1ASG__CG44_1.0.28_241104"
//"E1ASPV_CG44_1.0.28_241104"
/******************************************************************************************
- UI Ver : E1ASG__CG44_1.0.28_241104,  J1ASG__CG44_1.0.28_241104, E1ASPV_CG44_1.0.28_241104
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASPV_CG44_1.0.28_241104
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG__CG44_1.0.28_241104
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG__CG44_1.0.28_241104

- 코드 수정 : 하성현
- 적용 유무 : 직접 업데이트
- update date : 2024. 11. 04
- 검색어


- 수정내용
 - RQ MAP 에서 응답할때 MAXT, UPMGN, DNMGN, 만 리턴하는 현상 수정
*******************************************************************************************/

//"E1ASG__CG44_1.0.27_241101"
//"J1ASG__CG44_1.0.27_241101"
//"E1ASPV_CG44_1.0.27_241101"
/******************************************************************************************
- UI Ver : E1ASG__CG44_1.0.27_241101,  J1ASG__CG44_1.0.27_241101, E1ASPV_CG44_1.0.27_241101,
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASPV_CG44_1.0.27_241101
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG__CG44_1.0.27_241101
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG__CG44_1.0.27_241101

- 코드 수정 : 하성현
- 적용 유무 : 라온테크 제조 현장 직접 업데이트 진행(김민석D)
- update date : 2024. 11. 04
- 검색어


- 수정내용
 - Manual 모드에서 Jog Key 입력시 Jog 화면 버튼 터치 안되도록 수정
 - is_home "1"로 셋 안되있을 경우 Auto Mode 구동 및 Mapping 안되도록 수정
 - 가변타입 로봇 인터락 그립/패시브 타입과 동일하게 수정
 - operating time 기능 누락 되어 있던 부분 적용
*******************************************************************************************/


//"E1ASPV_DMC_TEST_1.0.25_241023"
//"J1ASG__DMC_TEST_1.0.25_241023"
/******************************************************************************************
- UI Ver : E1ASPV_CG44_1.0.25_241023, E1ASG__CG44_1.0.25_241023, J1ASG__CG44_1.0.25_241023,
- Robot Type : ATRA-SV(PASSIVE), ATRA-SC(GRIP)
- Customer : EUGENE, JUSUNG
- Project Code :
  (1) EUGENE
    - 23R124R 유진테크_Mini-Batch ATM SCARA가변피치 로봇 : E1ASPV_CG44_1.0.25_241023
    - 24R-EF036 유진테크 E2-C6F Falcon EFEM 4 Port #3_ATM Robot : E1ASG__CG44_1.0.25_241023
  (2) JUSUNG
    - 24R-VD022_주성_GA4S 대응 VTR-D : J1ASG__CG44_1.0.25_241023

- 코드 수정 : 하성현
- 적용 유무 : 라온테크 제조 현장 직접 업데이트 진행(김민석D)
- update date : 2024. 10. 28
- 검색어


- 수정내용
 통신 프로토콜 수정, 버전 관리 구문 수정


*******************************************************************************************/


//#define RAON_UI_VER "E1ASPV_DMC_TEST_1.0.24_241017"
//#define RAON_UI_VER "J1ASG__DMC_TEST_1.0.24_241017"
/******************************************************************************************
 * 1.Robot Type : ATRA-SC, ATRA-SV
 *   Ver :
 *   Ver : J1ASG__DMC_TEST_1.0.24_241017

*******************************************************************************************/

//#define RAON_UI_VER "E1ASPV_DMC_TEST_1.0.22_241002"
//#define RAON_UI_VER "J1ASG__DMC_TEST_1.0.22_241002"
/******************************************************************************************
 * 1.Robot Type : ATRA-SG, ATRA-SV
 *   Ver :
 *   Ver : J1SAG__DMC_TEST_1.0.20_241002
 *   - "map_teach, map" 파일 실행  완료시 job->teach->mapping 상태창 갱신 하도록 수정(검색어 : 2024_09_27_shha, job_teach_mapping.cpp)
 *   - rq present 처리 구문 macro에서 처리하는 방식으로 변경(comm_version_01.h)
*******************************************************************************************/

//#define RAON_UI_VER "E1SAPV_DMC_TEST_1.0.19_240927"
//#define RAON_UI_VER "J1SAG__DMC_TEST_1.0.19_240927"
/******************************************************************************************
 * 1.Robot Type : ATRA-SV, WTR-SD-300_G_3P
 *   Ver : E1SAPV_DMC_TEST_1.0.19_240927
 *   Ver : J1SAG__DMC_TEST_1.0.19_240927
 *   - "map_teach, map" 파일 실행  완료시 job->teach->mapping 상태창 갱신 하도록 수정(검색어 : 2024_09_27_shha, job_teach_mapping.cpp)
*******************************************************************************************/

//#define RAON_UI_VER "E1SAPV_DMC_TEST_1.0.18_240925"
//#define RAON_UI_VER "J1SAG__DMC_TEST_1.0.18_240925"
/******************************************************************************************
 * 1.Robot Type : ATRA-SV
 *   Ver : E1SAV_DMC_TEST_1.0.18_240925
 *   - PARAM STATION1~20 정보(변수명포함) Grip 타입과 동일하게 변경(job_test_station_h, job_test_station.cpp, job_test_station.ui)
 *   - ui_stn_wfr_ck_delay => ui_wf_detct_chk_tm (job_test_station_h, job_test_station.cpp, job_test_station.ui)
 *   - Mapping 속도 단위 변경 (% => mm/s, job_test_station.cpp)
 *   - map teach 프로토콜 추가(comm_version_01.h)
 *
 * 2. Robot Type : WTR-SD-300_G_3P
 *    Ver : J1SAG_DMC_TEST_1.0.18_240925
 *   - Mapping 속도 단위 변경 (% => mm/s, job_test_station.cpp)
 *   - map teach 프로토콜 추가(comm_version_01.h)
*******************************************************************************************/

//#define RAON_UI_VER "E1SAV_DMC_TEST_1.0.16_240905"
//#define RAON_UI_VER "J1SAG_DMC_TEST_1.0.17_240923"
/******************************************************************************************
 * 1.Robot Type : WTR-SD-300_G_3P
 *   Ver : J1SAG_DMC_TEST_1.0.17_240923
 *   - 가변 피치 타입과 PARAM 화면 동일하게 변경(job_test_station_h, job_test_station.cpp, job_test_station.ui
*******************************************************************************************/


//#define RAON_UI_VER "E1SAV_DMC_TEST_1.0.16_240905"
//#define RAON_UI_VER "J1SAG_DMC_TEST_1.0.16_240905"
/******************************************************************************************
 * 1.Robot Type : ATRA-SV
 *   Ver : E1SAV_TEST_1.0.15_240902
 *   - General Motion debug(job_test_generalmotion.cpp, //2024_09_02_shha)
 *   - General Motion debug(job_test_generalmotion.cpp, job_test_generalmotion.cpp //2024_09_03_shha)
 *   Ver : E1SAV_TEST_1.0.16_240905
 *   - JOB -> TEACH -> AWC TEACH 메뉴 숨김.(job_teach.cpp, //2024_09_05_shha)
 *
 * 2.Robot Type : WTR-SD-300_G_3P
 *   Ver : J1SAG_TEST_1.0.15_240903
 *   - JOB->TEST->PICK PLACE "TEACH" debug(job_test_motion.cpp, //2024_09_03_shha)
 *   Ver : J1SAG_TEST_1.0.16_240905
 *   - awc_sensor_select Add (//2024_09_05_shha awc_sensor_select)
 *     (define_variable.h, job_test_station.cpp, job_test_station.h)
 *   - JOB -> TEACH -> AWC TEACH 메뉴 숨김.(job_teach.cpp, //2024_09_05_shha)
*******************************************************************************************/

//#define RAON_UI_VER "E1SAV_TEST_1.0.14_240820"
//#define RAON_UI_VER "J1SAG_TEST_1.0.14_240820"
/******************************************************************************************
 * 1.Robot Type : ATRA-SV
 * - 통신 커맨드 GOTO P3/G3 수신시 down/up job 실행하는 구문을 teach를 실행 하도록 수정 (comm_version_01.cpp, //2024_08_20_shha)
 * - g_iInitFlag debug (comm_version_01.cpp, //2024_08_20_shha)
*******************************************************************************************/

//#define RAON_UI_VER "E1SAV_1.0.10_240809"
//#define RAON_UI_VER "UDSAG_1.0.8_240729"
/******************************************************************************************
 * 1.Robot Type : ATRA-SV
 * - job -> teach -> jog 메뉴에서 joint 좌표 trans 좌표 같이 표시 하도록 변경.(2024_07_23_shha coord_display)
 * - 통신 프로토콜 추가 (//2024_08_09_shha  : pick, place, rq status) : E1SAV_1.0.10_240809
 * (Changed to display joint coordinates and trans coordinates in the job -> teach -> jog menu.)
 * 2. Robot Type : WTR_SD_300_G_3P
 * - Wafer Status wafer status 화면에서 low 와 upper 위치 변경 (form_main.ui)
 *   (Change low and upper positions on wafer status screen (form_main.ui))
 * - ui_grp_retry_count (search : 2024_07_29_shha)
*******************************************************************************************/

//#define RAON_UI_VER "UDSAG_1.0.5_240715"
/******************************************************************************************
 * 1. 2024_07_15_shha mapping_debug
 * 2. 2024_07_15_shha PROTECT_SINGULAR2 add
*******************************************************************************************/

//#define RAON_UI_VER "E1SAV_1.0.4_240715"
/******************************************************************************************
 * 1. 2024_07_15_shha comm_debug
*******************************************************************************************/

//#define RAON_UI_VER "E1SAV_1.0.3_240712"
/******************************************************************************************
 * 1. //2024_02_14_shha PROTECT_SINGULAR add
*******************************************************************************************/

//#define RAON_UI_VER "E1SAV_1.0.2_240711"
/******************************************************************************************
 **** #define RAON_UI_VER "240613-8"
 **** #define RAON_UI_VER "240613-1"
 * 1. 2024_06_13_shha ATRA-SV param8, param9 add
 * 2. 2024_06_13_shha ATRA-SV JOB -> TEACH -> MAPPING add
 * 3. //2024_06_13_shha ATRA-SV mapping , mapping_cal add
 * 4. Added files : job_teach_mapping.cpp, job_teach_mapping.h, job_teach_mapping.ui
 * 5. Changed files
 *      .cpp : comm_version_01.cpp, form_main.cpp, job_test_station.cpp, job_teach.cpp
 *             dlginfomation.cpp
 *      .h : comm_version_01.h, define_macro.h, define_robotconfig.h,
 *           define_variable.h, job_test_station.h
*******************************************************************************************/

//#define RAON_UI_VER "240611-1"
// 1. 240610 mskim teach switch add
//
// 2. 2024_06_10_mskim variable name change
//
// 3. 240610 mskim DOWN OFFSET ADD
//
// 4. 240610 mskim fWaferDetectDelayTime

//#define RAON_UI_VER "240607-1"
// 1. 2024_06_07_Shha


//#define RAON_UI_VER "240529-1"
// 1. 240529 jylee PitchSensorDelayTime
// 2. 240529 jylee PitchSensorInterlock
// 3. 240529 jylee PitchMotionEnable


//#define RAON_UI_VER "240502-1"
//
// 1. 240502 jylee Add Robot Model
//  - Add ROBOT_NO_WTR_SD_300_G_3P
//
// 2. 240502 jylee modify RobotModel Check
//
// 3. 240502 jylee InterLock Change
//
// 4. 240502 jylee Modify getSpeed
//    - getMotorActualVelocity() 사용시 화면 느려지는 문제 있어 삭제
//
// 5. 240502 jylee Modify Zeroing
//      - void setup_robot_zeroing::zeroing()
//
// 6. 240502 jylee tp dryrun mode
//
// 7. 240502 jylee Pick/Place 2Step Mode
//
// 8. 240502 jylee Add rTheta
//  - Add Job Station Data rTheta


//#define RAON_UI_VER "240216-1"
//  240216 jylee DiagonalMotion add
//
//  - 로봇 타입 : ROBOT_NO_WTR_SD_300_P
//	- 고객사 : 유진
//  - 배포 여부 : X
//  - 스테이션 정보에 대각선 모션 플레그 추가
//  - 민석이가 추가해달라고 해서 만듬
//  - ROBOT_NO_WTR_SD_300_P 타입에만 적용되며 추후 ROBOT_NO_WTR_SD_300_G 타입에도 적용해야함
//
#endif // VERSTIONINFO
