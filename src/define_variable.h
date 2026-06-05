
//#include "define_default.h"

#ifndef DEFINE_VARIABLE
#define DEFINE_VARIABLE

// Variable name List

#define DEF_VAL_PROGNO              "prog_no"
#define DEF_VAL_PROGNAME            "$prog_name"
#define DEF_VAL_INTERLOCK           "lock_mode"
#define DEF_VAL_ISHOME              "is_home"
#define DEF_VAL_INITVALUE           "init_values"
#define DEF_VAL_GOTOSTEP            "goto_step"
#define DEF_VAL_ROBOTNAME           "$robot_name"
#define DEF_VAL_HAND_GAP            "hand_gap"
#define DEF_VAL_IS_PANEL            "ispanel"
#define DEF_VAL_VAC_STATE           "cur_vac_state"
#define DEF_VAL_VAC_REQ             "vac_req_mode"
#define DEF_VAL_VAC_CK_MODE         "vac_ck_mode"
#define DEF_VAL_PANEL_CK_MODE       "panel_ck_mode"
#define DEF_VAL_SLIDE_CK_MODE       "sliding_ck_mode"
#define DEF_VAR_IS_UPWAFER          "isupwafer"

//2024_06_13_shha ATRA-SV
#define DEF_VAR_IS_UPWAFER_2         "isupwafer_2"
#define DEF_VAR_IS_UPWAFER_3         "isupwafer_3"
#define DEF_VAR_IS_UPWAFER_4         "isupwafer_4"
//end 2024_06_13_shha ATRA-SV

#define DEF_VAR_IS_LOWWAFER         "islowwafer"
#define DEF_VAR_IS_LEFT_LOWWAFER    "is_wafer_ll"
#define DEF_VAR_IS_RIGHT_LOWWAFER   "is_wafer_lr"
#define DEF_VAR_IS_LEFT_UPWAFER     "is_wafer_ul"
#define DEF_VAR_IS_RIGHT_UPWAFER    "is_wafer_ur"
#define DEF_VAR_AWCXPOS             "awcxpos"
#define DEF_VAR_AWCYPOS             "awcypos"
#define DEF_VAR_IS_EXTAWCXCOR       "ext_awcxpos"
#define DEF_VAR_IS_EXTAWCYCOR       "ext_awcypos"
#define DEF_VAR_IS_RETAWCXCOR       "ret_awcxpos"
#define DEF_VAR_IS_RETAWCYCOR       "ret_awcypos"
#define DEF_VAR_IS_EXTAWCRADIUS     "ext_radius"
#define DEF_VAR_IS_RETAWCRADIUS     "ret_radius"
#define DEF_VAR_IS_EXTAWCNOTCH      "ext_notch"
#define DEF_VAR_IS_RETAWCNOTCH      "ret_notch"
#define DEF_VAR_RUNTIMEM            "runtime_m"
#define DEF_VAR_RUNTIMEH            "runtime_h"
#define DEF_VAR_RUNTIMED            "runtime_d"
#define DEF_VAL_DRIVERSERIAL        "driver_serial[%1]"
#define DEF_VAL_NONEWAFERSPD        "spd_nonewafer"
#define DEF_VAL_ONWAFERSPD          "spd_onwafer"
#define DEF_VAL_HOMEPSD             "spd_home"
#define DEF_VAL_UPDOWNSPD           "spd_onoff"

#define DEF_VAR_IS_AWC_LIMIT_XSPEC  "awc_limit_xspec"
#define DEF_VAR_IS_AWC_LIMIT_YSPEC  "awc_limit_yspec"

#define DEF_VAL_POSISRELIABLE       "pos_is_reliable"
#define DEF_VAL_SYS_SAFE            "sys_is_safepose"
#define DEF_VAL_SYS_EMS             "sys_is_ems"
#define DEF_VAL_SYS_SERVO           "sys_is_servo"

#define DEF_VAL_ZAXISCOUNT          "count_z"
#define DEF_VAL_TAXISCOUNT          "count_t"
#define DEF_VAL_RAXISCOUNT          "count_r"
#define DEF_VAL_ZAXISCOUNT_OVERFLOW "ovf_count_z"
#define DEF_VAL_TAXISCOUNT_OVERFLOW "ovf_count_t"
#define DEF_VAL_RAXISCOUNT_OVERFLOW "ovf_count_r"

#define DEF_VAL_DELTA_PICK_X_OFFSET "pick_ofst_x"

#define DEF_VAL_DELTA_PICK_Y_OFFSET "pick_ofst_y"

#define DEF_VAL_IS_GOTO_COMMAND     "is_move_goto"


//STATION PARAMETER ///==============================

#define VAR_STNPARAM_STATION_SAVE_FLAG "rq_bl_stn_save"
#define VAR_STNPARAM_STATION_NUMBER_BG "rq_n_stn_save"

#define VAR_STNPARAM_STNNO          "stnno"
#define VAR_MAX_SLOT_NUM            "max_slot_num"
#define VAR_STNPARAM_LOCA           "stn_initloca[%1]"
#define VAR_STNPARAM_LOCA1          "stn_initloca1[%1]"
#define VAR_STNPARAM_LOCA2          "stn_initloca2[%1]"
#define VAR_STNPARAM_JLOCA          "#stn_jloca[%1]"
#define VAR_STNPARAM_JLOCA1         "#stn_jloca1[%1]"
#define VAR_STNPARAM_JLOCA2         "#stn_jloca2[%1]"
#define VAR_STNPARAM_NUMSLOT        "stn_numslot[%1]"
#define VAR_STNPARAM_SPEED          "stn_speed[%1]"
#define VAR_STNPARAM_PITCH          "stn_pitch[%1]"
#define VAR_STNPARAM_DOWN_OFFSET    "ui_stn_down_offset[%1]"    //240610 mskim DOWN OFFSET ADD
#define VAR_STNPARAM_UP_STR         "stn_up_str[%1]"
#define VAR_STNPARAM_DOWN_STR       "stn_down_str[%1]"
#define VAR_STNPARAM_DOORIN         "stn_doorin[%1]"
#define VAR_STNPARAM_DOOROUT        "stn_doorout[%1]"
#define VAR_STNPARAM_UPSPEED        "stn_up_speed[%1]"
#define VAR_STNPARAM_DOWNSPEED      "stn_down_speed[%1]"
#define VAR_STNPARAM_AWCONOFF       "stn_awc_onoff[%1]"
#define VAR_STNPARAM_RETDTN         "stn_rtcdtn[%1]"
#define VAR_STNPARAM_SENDTN         "stn_sendtn[%1]"
#define VAR_STNPARAM_DISTSENS       "awc_distsens[%1]"
#define VAR_STNPARAM_AWCLIMX        "stn_awc_lim_x[%1]"
#define VAR_STNPARAM_AWCLIMY        "stn_awc_lim_y[%1]"
#define VAR_STNPARAM_AWCLIMT        "stn_awc_lim_t[%1]"
#define VAR_STNPARAM_AWCLIM_MIN_X   "stn_awc_lim_min_x[%1]"
#define VAR_STNPARAM_AWCLIM_MIN_Y   "stn_awc_lim_min_y[%1]"
#define VAR_STNPARAM_AWCLIM_MAX_X   "stn_awc_lim_max_x[%1]"
#define VAR_STNPARAM_AWCLIM_MAX_Y   "stn_awc_lim_max_y[%1]"
#define VAR_STNPARAM_SIZECHECK      "stn_ck_size[%1]"
#define VAR_STNPARAM_SIZEDIFFLIM    "stn_size_lim[%1]"
#define VAR_STNPARAM_POSCHECK       "stn_ck_finpos[%1]"
#define VAR_STNPARAM_POSDIFFLIM     "stn_finpos_lim[%1]"
#define VAR_STNPARAM_UPOFFSET       "stn_up_offset[%1]"
#define VAR_STNPARAM_DOWNOFFSET     "stn_down_offset[%1]"
#define VAR_STNPARAM_TEACHOFFET_F   "stn_extdr_f[%1]"
#define VAR_STNPARAM_TEACHOFFET_R   "stn_extdr_b[%1]"
#define VAR_STNPARAM_TEACHOFFET_D   "stn_put_downstr[%1]"
#define VAR_STNPARAM_STNTYPE        "stn_kind[%1]"
#define VAR_STNPARAM_VACSTABLE      "vac_stable[%1]"
#define VAR_STNPARAM_AWCSENCHANNEL  "stn_awc_senchnl[%1]"
#define VAR_STNPARAM_STATIONNTYPE   "stn_type[%1]"

//GY 21.07.19 Vactra-Q stnparam add ==============
#define VAR_STNPARAM_DUALARMOFFSET  "stn_dualoffset[%1]"

//sb 03.02 dualscara stnparam add
//DUAL SCARA PARAMS ADD ///==============================
#define VAR_STNPARAM_RTCDTC         "n_stn_rtc_dtc[%1]"
#define VAR_STNPARAM_RTCDEGREE      "n_stn_rtc_deg[%1]"
#define VAR_STNPARAM_MOTION         "stn_motion[%1]"
#define VAR_STNPARAM_ELBOW          "n_stn_elbow[%1]"
#define VAR_STNPARAM_WRIST          "n_stn_wrist[%1]"
#define VAR_STNPARAM_WAITOFFSET     "stn_waitoffset[%1]"
#define VAR_STNPARAM_ISREAR         "stn_is_rear[%1]"
#define VAR_STNPARAM_REAROFFSET     "stn_rearoffset[%1]"
#define VAR_STNPARAM_ISREAR_2         "stn_is_rear_2[%1]"
#define VAR_STNPARAM_REAROFFSET_2     "stn_rearoffset_2[%1]"


#define VAR_STNPARAM_INTER_OFFSET_X "stn_inter_ofst_x[%1]"
#define VAR_STNPARAM_INTER_OFFSET_Y "stn_inter_ofst_y[%1]"

//2024_06_27_shha
#define VAR_STNPARAM_EDGE_IDT           "ui_edge_idt[%1]"
#define VAR_STNPARAM_ELEVATOR_OFFSET    "ui_elevator_offset[%1]"
#define VAR_STNPARAM_PLACE_OFFSET       "ui_place_offset[%1]"
#define VAR_STNPARAM_GRIP_DETECT_CHECK_TIME "ui_grp_detct_chk_tm[%1]"
#define VAR_STNPARAM_WAFER_DETECT_CHECK_TIME "ui_wf_detct_chk_tm[%1]"
//end 2024_06_27_shha

//2024_07_29_shha GripRetryCount ui_grp_retry_count
#define VAR_STNPARAM_GRIP_RETRY_COUNT   "ui_grp_retry_count[%1]"

#define VAR_STNPARAM_HINT           "n_stn_hint[%1]"
#define VAR_STNPARAM_TEACHEDARM     "stn_teached_arm[%1]"
#define VAR_STNPARAM_INTERMEDIATE   "stn_inter_onoff[%1]"
#define VAR_GRIP_CUR_CK_ARM         "cur_ck_grip_arm"
#define VAR_GRIP_CUR_CK_DUAL        "cur_ck_grip_dual"
#define VAR_GRIP_CK_MODE            "grip_ck_mode"
#define VAR_DPICK_OFFSET_X          "pick_ofst_x"
#define VAR_DPICK_OFFSET_Y          "pick_ofst_y"

//=======================================================

#define VAR_DEBUG_SEN1ON            "awc_tching_sen1on"
#define VAR_DEBUG_SEN1OFF           "awc_tching_sen1off"
#define VAR_DEBUG_SEN2ON            "awc_tching_sen2on"
#define VAR_DEBUG_SEN2OFF           "awc_tching_sen2off"
#define VAR_DEBUG_ARM_SEN1          "TP_ARMLen_Sensor[0]"
#define VAR_DEBUG_ARM_SEN2          "TP_ARMLen_Sensor[1]"
#define VAR_DEBUG_ARM_SEN3          "TP_ARMLen_Sensor[2]"
#define VAR_DEBUG_ARM_SEN4          "TP_ARMLen_Sensor[3]"
#define VAR_DEBUG_EXT_SEN1ON        "ext_sen1_on[%1]"
#define VAR_DEBUG_EXT_SEN1OFF       "ext_sen1_off[%1]"
#define VAR_DEBUG_EXT_SEN2ON        "ext_sen2_on[%1]"
#define VAR_DEBUG_EXT_SEN2OFF       "ext_sen2_off[%1]"
#define VAR_DEBUG_ARM_PSEN1         "P_ArmLen_Sensor[0]"
#define VAR_DEBUG_ARM_PSEN2         "P_ArmLen_Sensor[1]"
#define VAR_DEBUG_ARM_PSEN3         "P_ArmLen_Sensor[2]"
#define VAR_DEBUG_ARM_PSEN4         "P_ArmLen_Sensor[3]"
#define VAR_DEBUG_CURPOSX           "P_Curposition_x"
#define VAR_DEBUG_CURPOSY           "P_Curposition_y"
#define VAR_DEBUG_GOALPOSX          "P_GoalPosition_x"
#define VAR_DEBUG_GOALPOSY          "P_GoalPosition_y"

//DUAL SCARA MAPPING OPERATION ///======================================


//#define VAR_MAP_WAFER_THRESHOLD     "map_thold_wafer"

#define VAR_MAP_WAFER_MAX_THRESHOLD "max_thick_wafer"
#define VAR_MAP_WAFER_MIN_THRESHOLD "min_thick_wafer"

#define VAR_MAP_Z_UP_MARGIN         "map_margin_z_up"
#define VAR_MAP_Z_DOWN_MARGIN       "map_margin_z_down"

#define VAR_MAP_MAPED_SLOTS         "map_cur_maxslot"
#define VAR_MAP_WAFER_STATUS        "map_station_stat[%1]"  //[slot]
#define VAR_MAP_WAFER_THICKNESS     "map_thickness[%1]"     //[slot]

#define VAR_MAP_DISTANCE_OFFSET     "mapdist_safe_ofs"
#define VAR_MAP_DISTANCE_REFERENCE  "mapdist_safe_ref"
#define VAR_MAP_DISTANCE            "mapdist_safe"

#define VAR_MAP_ARM                 "map_arm"
#define VAR_MAP_DUAL                "map_dual"
#define VAR_MAP_CMD                 "map"
#define VAR_MAP_SAFE_OPTION         "map_opt_safe"
#define VAR_MAP_TEACH_OPTION        "is_map_teaching"

//======================================================

#define VAR_AWCTEACH_CURCOUNT       "awc_cnt"
#define VAR_AWCTEACH_COUNT          "awc_tch_cnt"
#define VAR_AWCTEACH_LEFT           "awc_tch_left[%1]"
#define VAR_AWCTEACH_RIGHT          "awc_tch_right[%1]"

//SCARA AWC DATA ///======================================

#define VAR_AWC_PRO1POINT           "stn_awc_pr1pt[%1]"
#define VAR_AWC_PRO2POINT           "stn_awc_pr2pt[%1]"
#define VAR_AWCTEACH_LEFTDISTANCE   "stn_awc_lftdis[%1]"
#define VAR_AWCTEACH_RIGHTDISTANCE  "stn_awc_rgtdis[%1]"

#define VAR_AWC_DX                  "awc_dist_x"
#define VAR_AWC_DY                  "awc_dist_y"
#define VAR_AWC_THETA               "awc_theta"

//VACTRA2.0SP AWC DATA ///=======================================

#define VAR_AWC_UPPER_EXT_SEN1_ON        "stn_awc_uex_sn1on[%1]"
#define VAR_AWC_UPPER_EXT_SEN1_OFF       "stn_awc_uex_sn1off[%1]"
#define VAR_AWC_UPPER_EXT_SEN2_ON        "stn_awc_uex_sn2on[%1]"
#define VAR_AWC_UPPER_EXT_SEN2_OFF       "stn_awc_uex_sn2off[%1]"

#define VAR_AWC_LOWER_EXT_SEN1_ON        "stn_awc_lex_sn1on[%1]"
#define VAR_AWC_LOWER_EXT_SEN1_OFF       "stn_awc_lex_sn1off[%1]"
#define VAR_AWC_LOWER_EXT_SEN2_ON        "stn_awc_lex_sn2on[%1]"
#define VAR_AWC_LOWER_EXT_SEN2_OFF       "stn_awc_lex_sn2off[%1]"

#define VAR_AWC_UPPER_RET_SEN1_ON        "stn_awc_ure_sn1on[%1]"
#define VAR_AWC_UPPER_RET_SEN1_OFF       "stn_awc_ure_sn1off[%1]"
#define VAR_AWC_UPPER_RET_SEN2_ON        "stn_awc_ure_sn2on[%1]"
#define VAR_AWC_UPPER_RET_SEN2_OFF       "stn_awc_ure_sn2off[%1]"

#define VAR_AWC_LOWER_RET_SEN1_ON        "stn_awc_lre_sn1on[%1]"
#define VAR_AWC_LOWER_RET_SEN1_OFF       "stn_awc_lre_sn1off[%1]"
#define VAR_AWC_LOWER_RET_SEN2_ON        "stn_awc_lre_sn2on[%1]"
#define VAR_AWC_LOWER_RET_SEN2_OFF       "stn_awc_lre_sn2off[%1]"

//VTR AWC DATA ///=================================================

#define VAR_AWC_LOWER_LEFT_SEN1_ON        "stn_awc_ll_sen1on[%1]"
#define VAR_AWC_LOWER_LEFT_SEN1_OFF       "stn_awc_ll_sen1off[%1]"
#define VAR_AWC_LOWER_LEFT_SEN2_ON        "stn_awc_ll_sen2on[%1]"
#define VAR_AWC_LOWER_LEFT_SEN2_OFF       "stn_awc_ll_sen2off[%1]"

#define VAR_AWC_LOWER_RIGHT_SEN1_ON       "stn_awc_lr_sen1on[%1]"
#define VAR_AWC_LOWER_RIGHT_SEN1_OFF      "stn_awc_lr_sen1off[%1]"
#define VAR_AWC_LOWER_RIGHT_SEN2_ON       "stn_awc_lr_sen2on[%1]"
#define VAR_AWC_LOWER_RIGHT_SEN2_OFF      "stn_awc_lr_sen2off[%1]"

#define VAR_AWC_UPPER_LEFT_SEN1_ON        "stn_awc_ul_sen1on[%1]"
#define VAR_AWC_UPPER_LEFT_SEN1_OFF       "stn_awc_ul_sen1off[%1]"
#define VAR_AWC_UPPER_LEFT_SEN2_ON        "stn_awc_ul_sen2on[%1]"
#define VAR_AWC_UPPER_LEFT_SEN2_OFF       "stn_awc_ul_sen2off[%1]"

#define VAR_AWC_UPPER_RIGHT_SEN1_ON       "stn_awc_ur_sen1on[%1]"
#define VAR_AWC_UPPER_RIGHT_SEN1_OFF      "stn_awc_ur_sen1off[%1]"
#define VAR_AWC_UPPER_RIGHT_SEN2_ON       "stn_awc_ur_sen2on[%1]"
#define VAR_AWC_UPPER_RIGHT_SEN2_OFF      "stn_awc_ur_sen2off[%1]"

//DS AWC DATA ///============================================

#define VAR_AWC_TEACHING_EXT_ATOB          "awc_ext_atob[%1]"
#define VAR_AWC_TEACHING_EXT_CTOD          "awc_ext_ctod[%1]"
#define VAR_AWC_TEACHING_EXT_APLUSB        "awc_ext_aplusb[%1]"
#define VAR_AWC_TEACHING_EXT_CPLUSD        "awc_ext_cplusd[%1]"

#define VAR_AWC_TEACHING_EXT_ATOB_AVR      "awc_ext_atob_avr"
#define VAR_AWC_TEACHING_EXT_CTOD_AVR      "awc_ext_ctod_avr"
#define VAR_AWC_TEACHING_EXT_APLUSB_AVR    "awc_ext_aplusb_avr"
#define VAR_AWC_TEACHING_EXT_CPLUSD_AVR    "awc_ext_cplusd_avr"

#define VAR_AWC_TEACHING_RET_ATOB_AVR      "awc_ret_atob_avr"
#define VAR_AWC_TEACHING_RET_CTOD_AVR      "awc_ret_ctod_avr"
#define VAR_AWC_TEACHING_RET_APLUSB_AVR    "awc_ret_aplusb_avr"
#define VAR_AWC_TEACHING_RET_CPLUSD_AVR    "awc_ret_cplusd_avr"

#define VAR_AWC_DS_EXT_DIS_ATOB_LOW        "stn_awc_ext_atob_l[%1]"
#define VAR_AWC_DS_EXT_DIS_CTOD_LOW        "stn_awc_ext_ctod_l[%1]"
#define VAR_AWC_DS_EXT_ADD_ANB_LOW         "stn_awc_ext_aplusb_l[%1]"
#define VAR_AWC_DS_EXT_ADD_CND_LOW         "stn_awc_ext_cplusd_l[%1]"

#define VAR_AWC_DS_EXT_DIS_ATOB_UP        "stn_awc_ext_atob_u[%1]"
#define VAR_AWC_DS_EXT_DIS_CTOD_UP        "stn_awc_ext_ctod_u[%1]"
#define VAR_AWC_DS_EXT_ADD_ANB_UP         "stn_awc_ext_aplusb_u[%1]"
#define VAR_AWC_DS_EXT_ADD_CND_UP         "stn_awc_ext_cplusd_u[%1]"

#define VAR_AWC_DS_RET_DIS_ATOB_LOW        "stn_awc_ret_atob_l[%1]"
#define VAR_AWC_DS_RET_DIS_CTOD_LOW        "stn_awc_ret_ctod_l[%1]"
#define VAR_AWC_DS_RET_ADD_ANB_LOW         "stn_awc_ret_aplusb_l[%1]"
#define VAR_AWC_DS_RET_ADD_CND_LOW         "stn_awc_ret_cplusd_l[%1]"

#define VAR_AWC_DS_RET_DIS_ATOB_UP        "stn_awc_ret_atob_u[%1]"
#define VAR_AWC_DS_RET_DIS_CTOD_UP        "stn_awc_ret_ctod_u[%1]"
#define VAR_AWC_DS_RET_ADD_ANB_UP         "stn_awc_ret_aplusb_u[%1]"
#define VAR_AWC_DS_RET_ADD_CND_UP         "stn_awc_ret_cplusd_u[%1]"

//VACTRA-Q AWC DATA ///============================================

#define VAR_AWC_TEACHING_EXT_ATOB_L          "awc_ext_atob_l[%1]"
#define VAR_AWC_TEACHING_EXT_CTOD_L          "awc_ext_ctod_l[%1]"
#define VAR_AWC_TEACHING_EXT_APLUSB_L        "awc_ext_aplusb_l[%1]"
#define VAR_AWC_TEACHING_EXT_CPLUSD_L        "awc_ext_cplusd_l[%1]"

#define VAR_AWC_TEACHING_EXT_ATOB_AVR_L      "awc_ext_atob_avr_l"
#define VAR_AWC_TEACHING_EXT_CTOD_AVR_L      "awc_ext_ctod_avr_l"
#define VAR_AWC_TEACHING_EXT_APLUSB_AVR_L    "awc_ext_aplusb_avr_l"
#define VAR_AWC_TEACHING_EXT_CPLUSD_AVR_L    "awc_ext_cplusd_avr_l"

#define VAR_AWC_TEACHING_RET_ATOB_AVR_L      "awc_ret_atob_avr_l"
#define VAR_AWC_TEACHING_RET_CTOD_AVR_L      "awc_ret_ctod_avr_l"
#define VAR_AWC_TEACHING_RET_APLUSB_AVR_L    "awc_ret_aplusb_avr_l"
#define VAR_AWC_TEACHING_RET_CPLUSD_AVR_L    "awc_ret_cplusd_avr_l"

#define VAR_AWC_TEACHING_EXT_ATOB_R          "awc_ext_atob_r[%1]"
#define VAR_AWC_TEACHING_EXT_CTOD_R          "awc_ext_ctod_r[%1]"
#define VAR_AWC_TEACHING_EXT_APLUSB_R        "awc_ext_aplusb_r[%1]"
#define VAR_AWC_TEACHING_EXT_CPLUSD_R        "awc_ext_cplusd_r[%1]"

#define VAR_AWC_TEACHING_EXT_ATOB_AVR_R      "awc_ext_atob_avr_r"
#define VAR_AWC_TEACHING_EXT_CTOD_AVR_R      "awc_ext_ctod_avr_r"
#define VAR_AWC_TEACHING_EXT_APLUSB_AVR_R    "awc_ext_aplusb_avr_r"
#define VAR_AWC_TEACHING_EXT_CPLUSD_AVR_R    "awc_ext_cplusd_avr_r"

#define VAR_AWC_TEACHING_RET_ATOB_AVR_R      "awc_ret_atob_avr_r"
#define VAR_AWC_TEACHING_RET_CTOD_AVR_R      "awc_ret_ctod_avr_r"
#define VAR_AWC_TEACHING_RET_APLUSB_AVR_R    "awc_ret_aplusb_avr_r"
#define VAR_AWC_TEACHING_RET_CPLUSD_AVR_R    "awc_ret_cplusd_avr_r"

#define VAR_AWC_EXT_DIS_ATOB_LL        "stn_awc_ext_atob_ll[%1]"
#define VAR_AWC_EXT_DIS_CTOD_LL        "stn_awc_ext_ctod_ll[%1]"
#define VAR_AWC_EXT_ADD_ANB_LL         "stn_awc_ext_aplusb_ll[%1]"
#define VAR_AWC_EXT_ADD_CND_LL         "stn_awc_ext_cplusd_ll[%1]"
#define VAR_AWC_EXT_DIS_ATOB_LR        "stn_awc_ext_atob_lr[%1]"
#define VAR_AWC_EXT_DIS_CTOD_LR        "stn_awc_ext_ctod_lr[%1]"
#define VAR_AWC_EXT_ADD_ANB_LR         "stn_awc_ext_aplusb_lr[%1]"
#define VAR_AWC_EXT_ADD_CND_LR         "stn_awc_ext_cplusd_lr[%1]"
#define VAR_AWC_EXT_DIS_ATOB_UL        "stn_awc_ext_atob_ul[%1]"
#define VAR_AWC_EXT_DIS_CTOD_UL        "stn_awc_ext_ctod_ul[%1]"
#define VAR_AWC_EXT_ADD_ANB_UL         "stn_awc_ext_aplusb_ul[%1]"
#define VAR_AWC_EXT_ADD_CND_UL         "stn_awc_ext_cplusd_ul[%1]"
#define VAR_AWC_EXT_DIS_ATOB_UR        "stn_awc_ext_atob_ur[%1]"
#define VAR_AWC_EXT_DIS_CTOD_UR        "stn_awc_ext_ctod_ur[%1]"
#define VAR_AWC_EXT_ADD_ANB_UR         "stn_awc_ext_aplusb_ur[%1]"
#define VAR_AWC_EXT_ADD_CND_UR         "stn_awc_ext_cplusd_ur[%1]"

#define VAR_AWC_RET_DIS_ATOB_LL        "stn_awc_ret_atob_ll[%1]"
#define VAR_AWC_RET_DIS_CTOD_LL        "stn_awc_ret_ctod_ll[%1]"
#define VAR_AWC_RET_ADD_ANB_LL         "stn_awc_ret_aplusb_ll[%1]"
#define VAR_AWC_RET_ADD_CND_LL         "stn_awc_ret_cplusd_ll[%1]"
#define VAR_AWC_RET_DIS_ATOB_LR        "stn_awc_ret_atob_lr[%1]"
#define VAR_AWC_RET_DIS_CTOD_LR        "stn_awc_ret_ctod_lr[%1]"
#define VAR_AWC_RET_ADD_ANB_LR         "stn_awc_ret_aplusb_lr[%1]"
#define VAR_AWC_RET_ADD_CND_LR         "stn_awc_ret_cplusd_lr[%1]"
#define VAR_AWC_RET_DIS_ATOB_UL        "stn_awc_ret_atob_ul[%1]"
#define VAR_AWC_RET_DIS_CTOD_UL        "stn_awc_ret_ctod_ul[%1]"
#define VAR_AWC_RET_ADD_ANB_UL         "stn_awc_ret_aplusb_ul[%1]"
#define VAR_AWC_RET_ADD_CND_UL         "stn_awc_ret_cplusd_ul[%1]"
#define VAR_AWC_RET_DIS_ATOB_UR        "stn_awc_ret_atob_ur[%1]"
#define VAR_AWC_RET_DIS_CTOD_UR        "stn_awc_ret_ctod_ur[%1]"
#define VAR_AWC_RET_ADD_ANB_UR         "stn_awc_ret_aplusb_ur[%1]"
#define VAR_AWC_RET_ADD_CND_UR         "stn_awc_ret_cplusd_ur[%1]"

// Vactra2.0 Debug Point ===========================================

#define VAR_AWC_TEACHING_SEN1_ON        "awc_tching_sen1on"
#define VAR_AWC_TEACHING_SEN1_OFF       "awc_tching_sen1off"
#define VAR_AWC_TEACHING_SEN2_ON        "awc_tching_sen2on"
#define VAR_AWC_TEACHING_SEN2_OFF       "awc_tching_sen2off"
#define VAR_AWC_EXT_SEN1_ON             "ext_sen1_on[%1]"
#define VAR_AWC_EXT_SEN1_OFF            "ext_sen1_off[%1]"
#define VAR_AWC_EXT_SEN2_ON             "ext_sen2_on[%1]"
#define VAR_AWC_EXT_SEN2_OFF            "ext_sen2_off[%1]"
#define VAR_AWC_P_DX                    "P_dx"
#define VAR_AWC_P_DY                    "P_dy"
#define VAR_PCURPOSITION_X              "P_CurPosition_x"
#define VAR_PCURPOSITION_Y              "P_CurPosition_y"
#define VAR_GOALPOSITION_X              "P_GoalPosition_x"
#define VAR_GOALPOSITION_Y              "P_GoalPosition_y"
#define VAR_AWC_P_DL                    "P_dL"
#define VAR_AWC_P_DTHETA                "P_dTheta"
#define VAR_STN_ARM_TP                  "stn_arm_tp"
#define VAR_STN_THETA                   "stn_theta"
#define VAR_RTN_P_LEN                   "Rtn_P_Len"
#define VAR_RTN_P_THETA                 "Rtn_P_Theta"

#define VAR_AWC_EXTENDDIST          "awc_extdist[%1]"
#define VAR_AWC_EXTENDSPD           "awc_extspd[%1]"
#define VAR_AWC_SIDESPD             "awc_sidespd[%1]"
#define VAR_AWC_LEFTDIST            "awc_leftdist[%1]"
#define VAR_AWC_RIGHTDIST           "awc_rightdist[%1]"

#define VAL_MOTION_CURRENTARM       "cur_arm"
#define VAR_MOTION_CURRENTDUAL      "cur_dual"
#define VAR_MOTION_CURRENTCMD       "cur_cmd"
#define VAR_MOTION_CURRENTEXTCMD    "cur_ext_cmd"
#define VAR_MOTION_CURSTEP          "cur_step"
#define VAR_MOTION_PROGSTEP         "prog_step"
#define VAR_MOTION_SLOTNUM          "slotno"
#define VAR_MOTION_ISPICK           "ispick"
#define VAR_MOTION_ISALIGN          "isalign"
#define VAR_MOTION_ISLOWHAND        "islowhand"
#define VAR_MOTION_GOTOFLAG         "is_move_goto"
#define VAR_MOTION_HANDKIND         "hand_kind"
#define VAR_MOTION_MASTERARM        "masterarm"
#define VAR_MOTION_HINT             "armhint"
#define VAR_MOTION_READYRMR         "rmrhint"

#define VAR_GOTOMOTN_DEST_JOINT     "#goto_joint"
#define VAR_GOTOMOTN_DEST_TRANS     "goto_trans"

#define VAR_MAIN_SPEED              "main_speed"
#define VAR_MOVE_ACCURACY           "move_accuracy"

//240216 jylee DiagonalMotion add
#define VAL_STNPARAM_DIAGONAL_MOTION_ON_OFF  "stn_diagonal_onoff[%1]"

//240502 jylee Pick/Place 2Step Mode
#define VAL_STNPARAM_MOTION_Z_2STEP_ENABLE  "stn_z2step_enable[%1]"

//240502 jylee dPitchSensorDelayTime
#define VAL_STNPARAM_PITCH_SENSOR_DELAY_TIME  "stn_pitch_sen_delay[%1]"

// 240529 jylee PitchMotionEnable
#define VAL_STNPARAM_PITCH_MOTION_ENABLE  "stn_pitch_motion[%1]"

// 2024_06_07_shha WaferDetectDelayTime
// 2024_06_10_mskim variable name change
#define VAL_STNPARAM_WAFER_DETECT_DELAY_TIME  "ui_stn_wfr_ck_delay[%1]"


//2024_06_13_shha ATRA-SV
#define VAR_SET_WAFER_HANDLING_NUM              "ui_wfr_handling_num"

#define VAR_STNPARAM_MAP_SPEED               "ui_map_speed[%1]"
#define VAR_STNPARAM_THICKNESS_OFFSET1            "ui_map_thick_ofst[%1]"
#define VAR_STNPARAM_THICKNESS_OFFSET2           "ui_map_thick_ofst1[%1]"
#define VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_UP "ui_wfr_area_up[%1]"
#define VAR_STNPARAM_WAFER_CENTER_AREA_OFFSET_DN "ui_wfr_area_dn[%1]"

#define VAR_STNPARAM_MAP_SAFE_COUNT              "ui_map_safe_count[%1]"
#define VAR_STNPARAM_MAP_DIST_DETECT             "ui_map_dist_detect[%1]"
#define VAR_STNPARAM_MAP_SAFE1_DIST              "ui_map_dist_safe1[%1]"
#define VAR_STNPARAM_MAP_SAFE2_DIST              "ui_map_dist_safe2[%1]"
#define VAR_STNPARAM_MAP_OFFSET_Z_UP            "ui_stn_map_ofst_z_u[%1]"
#define VAR_STNPARAM_MAP_OFFSET_Z_DOWN          "ui_stn_map_ofst_z_d[%1]"

#define VAR_STN_MAP_TOP_WAFER_UP_POS            "map_top_wfr_uppos[%1]"
#define VAR_STN_MAP_TOP_WAFER_DN_POS            "map_top_wfr_dnpos[%1]"
#define VAR_STN_MAP_TOP_WAFER_THICK             "map_top_wfr_thick[%1]"
#define VAR_STN_MAP_TOP_WAFER_CENTER            "map_top_wfr_center[%1]"

#define VAR_STN_MAP_MID_WAFER_UP_POS            "map_mid_wfr_uppos[%1]"
#define VAR_STN_MAP_MID_WAFER_DN_POS            "map_mid_wfr_dnpos[%1]"
#define VAR_STN_MAP_MID_WAFER_THICK             "map_mid_wfr_thick[%1]"
#define VAR_STN_MAP_MID_WAFER_CENTER            "map_mid_wfr_center[%1]"

#define VAR_STN_MAP_BOTTOM_WAFER_UP_POS         "map_bot_wfr_uppos[%1]"
#define VAR_STN_MAP_BOTTOM_WAFER_DN_POS         "map_bot_wfr_dnpos[%1]"
#define VAR_STN_MAP_BOTTOM_WAFER_THICK          "map_bot_wfr_thick[%1]"
#define VAR_STN_MAP_BOTTOM_WAFER_CENTER         "map_bot_wfr_center[%1]"

#define VAR_MAP_WAFER_CENTER                    "ui_map_wfr_center[%1]" //mapping search data[slot]
#define VAR_MAP_WAFER_WTOW                      "ui_map_wfr_wtow[%1]"   //mapping search data[slot]
#define DEF_VAL_PROGRAMVER                      "$macro_ver"
//end 2024_06_13_shha ATRA-SV

//2024_08_20_shha param8
#define VAR_STNPARAM_STATION_MAP_USE_FLAG       "ui_map_use[%1]"        //mapping sensor
#define VAR_STNPARAM_STATION_MAP_ALARM_USE      "ui_map_alarm_use[%1]"  //mapping alarm occur flag

//2024_09_05_shha awc_sensor_select
#define VAR_WAFER_DETECT_MODE       "stn_wf_det_mode[%1]"

#define VAR_ARM_POS_STATUS  "ui_arm_pos_status" //2 : extend, 1:retract
#define VAR_Z_POS_STATUS    "ui_z_pos_status"   //2 : up, 1 : down

#define VAR_WAFER_EXIST_UP "g_wfr_exist_u"
#define VAR_WAFER_EXIST_LOW "g_wfr_exist_l"

//2024_11_18_shha
#define DEF_VAL_IS_SAFE_POSE               "is_safe_pose"
#define VAR_STNPARAM_STATION_USE_FLAG      "ui_station_use[%1]"

#define VAR_STNPARAM_MAP_WTOW_MIN               "ui_map_wtow_min[%1]"
#define VAR_STNPARAM_MAP_WTOW_MAX               "ui_map_wtow_max[%1]"

#define VAR_STNPARAM_MAP_PAD_TO_SENSOR          "ui_map_dist_pad2sens[%1]"
#define VAR_STNPARAM_MAP_WAFER_THICKNESS_MIN    "ui_map_ofst_thick_min[%1]"
#define VAR_STNPARAM_MAP_WAFER_THICKNESS_MAX    "ui_map_ofst_thick_max[%1]"

/* 2024_12_06_mksim*/
#define DEF_MACRO_VISION                "measure_vision"
#define VAR_GENERAL_FIX_Z_FLAG              "ui_general_fix_z_flag"
#define VAR_GENERAL_FIX_Z_VALUE             "ui_general_fix_z_value"

#endif // DEFINE_VARIABLE

