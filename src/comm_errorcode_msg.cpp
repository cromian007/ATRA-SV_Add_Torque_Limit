#include "comm_errorcode_msg.h"
#include <QDebug>

comm_errorcode_msg* comm_errorcode_msg::instance = NULL;

comm_errorcode_msg* comm_errorcode_msg::getInstance(){
    if(instance == NULL){
        instance = new comm_errorcode_msg();
    }
    return instance;
}

comm_errorcode_msg::comm_errorcode_msg(QObject *parent) :
    QObject(parent){

}

int comm_errorcode_msg::crError(){

    COMM_ERR commError = ERR_UNDEFINED;
    int err[3];

    nrobo->getLastErrorInfo(err[0], err[1], err[2]);

    switch(err[0]){
        case -1:
        case -2:
        case -14:
        case -16:
        case -17:
        case -1350:
        case -1351:
        case -1352:
        case -1353:
        case -1354:
        case -1355:
        case -1356:
        case -1357:
        case -1358:
        case -1371:
        case -1400:
        case -1800:
        case -1900:
        case -2000:
        case -2002:
        case -2003:
        case -2004:
        case -2005:
        case -2006:
            commError = ERR_ROBOTPOS;
            break;

        case -22:
            commError = ERR_COREVALUE;
            break;

        case -1000:
        case -1500:
        case -1501:
        case -1502:
        case -1503:
        case -1504:
        case -1505:
            commError = ERR_DRIVERFAIL;
            break;

        case -1001:
        case -1007:
            commError = ERR_ROBOTMODE;
            break;

        case -1009:
        case -1010:
            commError = ERR_EMS;
            break;

        case -1100:
        case -1101:
        case -1103:
            commError = ERR_COMMONMOVE;
            break;

        case -1102:
            commError = ERR_HOLDFAIL;
            break;

        case -1114:
        case -1117:
        case -1125:
        case -1126:
        case -1127:
        case -1129:
        case -1150:
        case -1151:
        case -1153:
        case -1200:
        case -1201:
        case -1202:
        case -1205:
        case -1206:
        case -1207:
        case -1208:
        case -1210:
        case -1212:
        case -1213:
        case -1214:
        case -1215:
        case -1216:
        case -1217:
        case -1224:
        case -1226:
        case -1250:
        case -1251:
        case -1252:
        case -1253:
        case -1254:
        case -1255:
        case -1256:
        case -1257:
        case -1258:
        case -1259:
        case -1260:
        case -1261:
        case -1300:
        case -1301:
        case -1302:
        case -1303:
        case -1304:
        case -1307:
        case -1308:
        case -1310:
        case -1312:
        case -1313:
        case -1314:
        case -1315:
        case -1316:
        case -1317:
        case -1320:
        case -1321:
        case -1322:
        case -1323:
        case -1324:
        case -1325:
        case -1327:
        case -1328:
        case -1329:
        case -1340:
        case -1342:
        case -1346:
        case -1372:
        case -1376:
            commError = ERR_MACROFAIL;
            break;

        case -7:
        case -2001:
            commError = ERR_CORESYSTEM;
            break;

        default:
            break;
    }

//    if((-9300 < err[0]) && (err[0] < -9100)){
//        return (COMM_ERR)(-err[0] - 9100);
//    }

//    return ERR_UNDEFINED;

    //if((-9300 < err[0]) && (err[0] < -9100))
    if((-9358 < err[0]) && (err[0] < -9100))//2025_04_16_shha add ErrorCode
    {
        commError = (COMM_ERR)(-err[0] - 9100);
    }

    return commError;

//    switch(commError){
//        case ERR_NONE:
//            return ERR_NOERROR;

//        case ERR_ORIPOS:
//            return ERR_NOTHOME;

//        case ERR_SLOT:
//        case ERR_BSLOT:
//            return ERR_SLOTNO;

//        case ERR_PICKVAC:
//        case ERR_VACONMOVE:
//        case ERR_VACONFAIL:
//        case ERR_PANEL_FALL:
//            return ERR_NOVACUUM;

//        case ERR_PICKONHAND:
//        case ERR_WAFEREXIST_ING:
//        case ERR_WAFEREXIST_START:
//            return ERR_DETECT;

//        case ERR_PLACEONHAND:
//        case ERR_NOPANEL:
//        case ERR_WAFERNONEXIST_ING:
//        case ERR_WAFERNONEXIST_START:
//            return ERR_UNDETECT;

//        case ERR_PLACEVAC:
//        case ERR_VACOFFFAIL:
//            return ERR_VACUUM;

//        case ERR_COMMMATCH:
//            return ERR_COMMAND;

//        case ERR_ALINEFRANGE:
//        case ERR_ALINETRANGE:
//        case ERR_ALINESRANGE:
//        case ERR_SENSNIGLIMIT_X:
//        case ERR_SENSNIGLIMIT_Y:
//        case ERR_AWC_CALCULATION:
//            return ERR_AWCRANGE;

//        case ERR_ALINEFNONE:
//        case ERR_ALINESNONE:
//        case ERR_SENSNIGFALE_EXT:
//        case ERR_SENSNIGFALE_RET:
//            return ERR_AWCFAILED;

//        case ERR_ENTERINTERLOCK:
//            return ERR_GATECLOSE;

//        case ERR_BSTATION:
//        case ERR_STATION:
//        case ERR_WCHECKNOTTEACH:
//            return ERR_STNNO;

//        case ERR_ARMMODE:
//            return ERR_ARM;

//        case ERR_PARAMETER:
//            return ERR_FEWARG;

//        case ERR_COMMONMOVE:
//            return ERR_RUNNING;

//        case ERR_COMMONALARM:
//            return ERR_ROBOTERR;

//        case ERR_COMMNONSERVO:
//        case ERR_SERVOFAIL:
//            return ERR_SERVOOFF;

//        case ERR_POSMATCH:
//            return ERR_GOTOPOS;

//        case ERR_ROBOTMODE:
//            return ERR_OFFLINE;

//        case ERR_SLIDE:
//            return ERR_SLIDING;

//        case ERR_EMS:
//            return ERR_EMERGENCY;

//        case ERR_ROBOTPOS:
//        case ERR_AUTOHOMEFAIL:
//            return ERR_SOFTLIMIT;

//        case ERR_DRIVERFAIL:
//            return ERR_DRIVER;

//        case ERR_MACROFAIL:
//            return ERR_EXECUTE;

//        case ERR_COREVALUE:
//            return ERR_VALUE;

//        case ERR_CORESYSTEM:
//            return ERR_SYNC;

//        case ERR_SOL_SENSOR:
//            return ERR_SOLSENSOR;

//        case ERR_FAN:
//            return ERR_FANALRAM;

//        case ERR_LOW_BATTERY:
//            return ERR_BATTERY;

//        case ERR_WAFER_EXIST_L:
//            return ERR_WAFER_EXIST_L;

//        case ERR_WAFER_EXIST_U:
//            return ERR_WAFER_EXIST_U;

//        case ERR_WAFER_NOEXIST_L:
//        case ERR_WAFER_NOEXIST_U:
//        case ERR_WAFER_EXIST_ONMOVING_L:
//        case ERR_WAFER_EXIST_ONMOVING_U:
//        case ERR_WAFER_NOEXIST_ONMOVING_L:
//        case ERR_WAFER_NOEXIST_ONMOVING_U:
//        case ERR_UNGRIP_FAIL_L:
//        case ERR_UNGRIP_FAIL_U:
//        case ERR_GRIP_TIMEOUT:

//        default:
//            return ERR_NOTDEFINED;
//    }
}

void comm_errorcode_msg::errCodeMessage(int code, QString &msg){

    switch(-code - 9100){
        case ERR_ORIPOS:
            msg = "Current location is not origin";
            break;

        case ERR_STATIONNO:
            msg = "Station number error";
            break;

        case ERR_SLOTNO:
            msg = "Slot number error";
            break;

        case ERR_HANDTYPE:
            msg = "Hand type error";
            break;

        case ERR_PICKVAC:
            msg = "Vaccum adsorption failed on Pick";
            break;

        case ERR_PICKONHAND:
            msg = "Panel detection error on Pick";
            break;

        case ERR_PLACEONHAND:
            msg = "Panel detection error on Place";
            break;

        case ERR_PLACEVAC:
            msg = "Vaccum release failed on Place";
            break;

        case ERR_COMMMATCH:
            msg = "Command condition not match";
            break;

        case ERR_ALINEFNONE:
            msg = "Front/Rear alignment sensing failed";
            break;

        case ERR_ALINESNONE:
            msg = "Left/Right alignment sensing failed";
            break;

        case ERR_ALINEFRANGE:
            msg = "Front/Rear alignment data is out of range";
            break;

        case ERR_ALINETRANGE:
            msg = "Theta alignment data is out of range";
            break;

        case ERR_ALINESRANGE:
            msg = "Left/Right alignment data is out of range";
            break;

        case ERR_ENTERINTERLOCK:
            msg = "Extend interlock signal OFF";
            break;

        case ERR_BSTATION:
            msg = "Station number condition error";
            break;

        case ERR_BSLOT:
            msg = "Slot number condition error";
            break;

        case ERR_ARMMODE:
            msg = "Arm mode error";
            break;

        case ERR_MOTION:
            msg = "Motion mode error";
            break;

        case ERR_STATION:
            msg = "Station number error";
            break;

        case ERR_PARAMETER:
            msg = "Command parameter error";
            break;

        case ERR_COMMONMOVE:
            msg = "Command on robot moving";
            break;

        case ERR_COMMONALARM:
            msg = "Command on alarm state";
            break;

        case ERR_COMMNONSERVO:
            msg = "Command on servo off";
            break;

        case ERR_POSMATCH:
            msg = "Current position not appropriate";
            break;

        case ERR_VACONMOVE:
            msg = "Vacuum fail on moving";
            break;

        case ERR_SIZE:
            msg = "Panel size error";
            break;

        case ERR_PROTRUSION:
            msg = "Panel protrusion error";
            break;

        case ERR_UNDEFINED:
            msg = "Undefined error";
            break;

        case ERR_NOPANEL:
            msg = "Panel not detected error";
            break;

        case ERR_VACONFAIL:
            msg = "Vacuum on failed";
            break;

        case ERR_VACOFFFAIL:
            msg = "Vacuum off failed";
            break;

        case ERR_HOLDFAIL:
            msg = "Robot hold failed";
            break;

        case ERR_SERVOFAIL:
            msg = "Servo on failed";
            break;

        case ERR_ROBOTMODE:
            msg = "Command on not remote mode";
            break;

        case ERR_SLIDE:
            msg = "Panel sliding detected";
            break;

        case ERR_EMS:
            msg = "Robot on EMS state";
            break;

        case ERR_ROBOTPOS:
            msg = "Position error";
            break;

        case ERR_RESETFAIL:
            msg = "Clear error failed";
            break;

        case ERR_DRIVERFAIL:
            msg = "Motor driver failed";
            break;

        case ERR_MACROFAIL:
            msg = "Job macro error";
            break;

        case ERR_AUTOHOMEFAIL:
            msg = "Auto homing failed";
            break;

        case ERR_COREVALUE:
            msg = "Value data error";
            break;

        case ERR_CORESYSTEM:
            msg = "System error";
            break;

        case ERR_SOL_SENSOR:
            msg = "Sensor solenoid valve control failed";
            break;            
//////////////////////////////////////////
        case ERR_WAFER_EXIST_L:
            msg = "Wafer is exist in Lower hand";
            break;

        case ERR_WAFER_EXIST_U:
            msg = "Wafer is exist in Upper hand";
            break;

        case ERR_WAFER_NOEXIST_L:
            msg = "Wafer is not exist in Lower hand";
            break;

        case ERR_WAFER_NOEXIST_U:
            msg = "Wafer is not exist in Upper hand";
            break;

        case ERR_WAFER_EXIST_ONMOVING_L:
            msg = "Wafer is exist in Lower hand on Moving";
            break;

        case ERR_WAFER_EXIST_ONMOVING_U:
            msg = "Wafer is exist in Upper hand on Moving";
            break;

        case ERR_WAFER_NOEXIST_ONMOVING_L:
            msg = "Wafer is not exist in Lower hand on Moving";
            break;

        case ERR_WAFER_NOEXIST_ONMOVING_U:
            msg = "Wafer is not exist in Upper hand on Moving";
            break;
//////////////////////////////////////////            
        case ERR_WAFER_EXIST_LL:
            msg = "Wafer is exist in Lower Left hand";
            break;

        case ERR_WAFER_EXIST_LR:
            msg = "Wafer is exist in Lower Right hand";
            break;

        case ERR_WAFER_EXIST_UL:
            msg = "Wafer is exist in Upper Left hand";
            break;

        case ERR_WAFER_EXIST_UR:
            msg = "Wafer is exist in Upper Right hand";
            break;

        case ERR_WAFER_NOEXIST_LL:
            msg = "Wafer is not exist in Lower Left hand";
            break;

        case ERR_WAFER_NOEXIST_LR:
            msg = "Wafer is not exist in Lower Right hand";
            break;

        case ERR_WAFER_NOEXIST_UL:
            msg = "Wafer is not exist in Upper Left hand";
            break;

        case ERR_WAFER_NOEXIST_UR:
            msg = "Wafer is not exist in Upper Right hand";
            break;

        case ERR_WAFER_EXIST_ONMOVING_LL:
            msg = "Wafer is exist in Lower Left hand on Moving";
            break;

        case ERR_WAFER_EXIST_ONMOVING_LR:
            msg = "Wafer is exist in Lower Right hand on Moving";
            break;

        case ERR_WAFER_EXIST_ONMOVING_UL:
            msg = "Wafer is exist in Upper Left hand on Moving";
            break;

        case ERR_WAFER_EXIST_ONMOVING_UR:
            msg = "Wafer is exist in Upper Right hand on Moving";
            break;

        case ERR_WAFER_NOEXIST_ONMOVING_LL:
            msg = "Wafer is not exist in Lower Left hand on Moving";
            break;

        case ERR_WAFER_NOEXIST_ONMOVING_LR:
            msg = "Wafer is not exist in Lower Right hand on Moving";
            break;

        case ERR_WAFER_NOEXIST_ONMOVING_UL:
            msg = "Wafer is not exist in Upper Left hand on Moving";
            break;

        case ERR_WAFER_NOEXIST_ONMOVING_UR:
            msg = "Wafer is not exist in Upper Right hand on Moving";
            break;
//////////////////////////////////////////

        case ERR_UNGRIP_FAIL_L:
            msg = "Ungrip failed in Lower hand";
            break;

        case ERR_UNGRIP_FAIL_U:
            msg = "Ungrip failed in Upper hand";
            break;

        case ERR_GRIP_TIMEOUT:
            msg = "Grip Status Detection Time out";
            break;

        case ERR_SENSNIGLIMIT_X:
            msg = "Align Sensing dX Limit Excess";
            break;

        case ERR_SENSNIGLIMIT_Y:
            msg = "Align Sensing dY Limit Excess";
            break;

        case ERR_SENSNIGFALE_EXT:
            msg = "Align Sensing Failed on Extend";
            break;

        case ERR_SENSNIGFALE_RET:
            msg = "Align Sensing Failed on Retract";
            break;

        case ERR_DELTAPICK_OFFSETLIMIT_X:
            msg = "Delta Pick X offset Limit is Excess";
            break;

        case ERR_DELTAPICK_OFFSETLIMIT_Y:
            msg = "Delta Pick Y offset Limit is Excess";
            break;

        case ERR_DELTAPICK_OFFSETLIMIT_Z:
            msg = "Delta Pick Z offset Limit is Excess";
            break;
/*
        case ERR_WAFEREXIST_ING:
            msg = "Wafer Exist on Pick Extend or Place Retract";
            break;

        case ERR_WAFERNONEXIST_ING:
            msg = "Wafer Not Exist on Pick Retract or Place Extend";
            break;

        case ERR_WAFEREXIST_START:
            msg = "Wafer Exist on pick";
            break;

        case ERR_WAFERNONEXIST_START:
            msg = "Wafer Not Exist on Place";
            break;
*/
        case ERR_WCHECKNOTTEACH:
            msg = "Not Teached Wafer Check Station";
            break;

        case ERR_AWC_CALCULATION:
            msg = "3 points are on the same line";
            break;

        case ERR_MAP_SEN:
            msg = "ERROR : Mapping Sensor FAIL";
            break;

        case ERR_MAP_UNSAFE:
            msg = "ERROR : Wafer is unsafe position";
            break;
        case ERR_MAP_CAL_FAIL:
            msg = "ERROR : MAPPING CALIBRATION FAIL";
            break;

        default :
            break;
    }
}
