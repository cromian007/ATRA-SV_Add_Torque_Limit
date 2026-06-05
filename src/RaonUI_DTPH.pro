#-------------------------------------------------
#
# Project created by QtCreator 2021-06-18T17:43:08
#
#-------------------------------------------------

QT       += core gui xml

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets network

TARGET = RaonUI
TEMPLATE = app

target.path=/mnt/mtd5
INSTALLS += target

# cnrobo library name
CONFIG(debug, release | debug) {
        BUILD_TYPE = "DEBUG"
        LCNROBO = cnrobo_d
}else{
        LCNROBO = cnrobo
        BUILD_TYPE = "RELEASE"
}

COREDEV_DIR = $$PWD/../coreDev
INCLUDEPATH += $$COREDEV_DIR/include

LIB_PATH = $$PWD/../lib

include($$LIB_PATH/MotorDriver/MotorDriver.pri)
include($$LIB_PATH/DTP7_Hardware/DTP7_Hardware.pri)

# cnrobo library folder :
CNROBO_LIB_ROOT_DIR = $$COREDEV_DIR/lib

# local lib directory
win32 {
        DEFINES += DEV_PCWIN

        msvc{
                message("UI for MSVC.")

                CNROBO_LIB_DIR = $$shell_path($${CNROBO_LIB_ROOT_DIR}/msvc)

                LIBS += -L$$CNROBO_LIB_DIR $${LCNROBO}.lib ws2_32.lib
        }
        gcc{
                message("UI for MinGW.")

                CNROBO_LIB_DIR = $${CNROBO_LIB_ROOT_DIR}/mingw

                LIBS += -L$$CNROBO_LIB_DIR -l$${LCNROBO} -lws2_32
        }
}

unix {
        message("UI " $$BUILD_TYPE " build for DTP7L.")
        DEFINES += DEV_DTP7
        CNROBO_LIB_DIR = $$CNROBO_LIB_ROOT_DIR/linuxarm

        LIBS += -L$$CNROBO_LIB_DIR -l$$LCNROBO

#        cg3300 | cg3300_dbg {
#                message("UI " $$BUILD_TYPE " build for DTP7L.")
#                DEFINES += DEV_DTP7
#                CNROBO_LIB_DIR = $$CNROBO_LIB_ROOT_DIR/linuxarm
#        }else{
#                message("UI " $$BUILD_TYPE " build for PC-Linux.")
#                DEFINES += DEV_PCLINUX
#                CNROBO_LIB_DIR = $$CNROBO_LIB_ROOT_DIR/linux86
#        }

#        LIBS += -L$$CNROBO_LIB_DIR -l$$LCNROBO
}

android {
        message("UI for Android.")
        DEFINES += DEV_ANDROID
        CNROBO_LIB_DIR = $${CNROBO_LIB_ROOT_DIR}/android

        LIBS += -L$$CNROBO_LIB_DIR -l$${LCNROBO}
}

# deploy css file
mypackage.files = styles/
mypackage.path = /mnt/mtd5
INSTALLS += mypackage

win32{
    CONFIG(debug, debug|release) {
        message("$$shell_path($$OUT_PWD/debug)")
        copydata.commands = $(COPY_FILE) "$$shell_path($$PWD/styles/blue.css)" "$$shell_path($$OUT_PWD/debug)"
    } else {
        message("$$shell_path($$OUT_PWD/release)")
        copydata.commands = $(COPY_FILE) "$$shell_path($$PWD/styles/blue.css)" "$$shell_path($$OUT_PWD/release)"
    }
}

unix{
    copydata.commands = $(COPY_FILE) $$PWD/styles/blue.css $$OUT_PWD
}

first.depends = $(first) copydata
export(first.depends)
export(copydata.commands)


QMAKE_EXTRA_TARGETS += first copydata

SOURCES += main.cpp \
    mainwindow.cpp \
    axismonitor.cpp \
    clickablewidgets.cpp \
    comm_log.cpp \
    comm_errorcode_msg.cpp \
    comm_host_tcpip.cpp \
    comm_version_01.cpp \
#    comm_version_02.cpp \
#    comm_version1.cpp \
#    comm_version2.cpp \
    corerobotdefine.cpp \
    dlg_iomanager.cpp \
    dlg_keyboard.cpp \
    dlg_login.cpp \
    dlg_messagebox.cpp \
    dlg_number.cpp \
    dlg_program.cpp \
    dlginfomation.cpp \
    dtpkeyfunction.cpp \
    form_job.cpp \
    form_monitor.cpp \
    form_parameter.cpp \
    form_setup.cpp \
    formsubmenu.cpp \
    job_jobeditor.cpp \
    job_teach.cpp \
    job_teach_data.cpp \
    job_teach_program.cpp \
    job_test.cpp \
    job_test_run.cpp \
    monaxisfollowerr.cpp \
    monitor_axis.cpp \
    monitor_axis_speed.cpp \
    monitor_axis_torque.cpp \
    monitor_axis_overload.cpp \
    monitor_log.cpp \
    monitor_log_error.cpp \
    monitor_log_system.cpp \
    monitordio.cpp \
    monitordriver.cpp \
    monitorios.cpp \
    multiturn_reset.cpp \
    para_robotpara.cpp \
    para_servo_torquetable.cpp \
    passwordedit.cpp \
    servoparatable.cpp \
    setup_device.cpp \
    setup_device_time.cpp \
    setupcommserver.cpp \
    setuphostmanager.cpp \
    setupiomanager.cpp \
    setupjogaxis.cpp \
    setuprobot.cpp \
    setupsystem.cpp \
    setuptorquelimit.cpp \
    userparamter.cpp \
    setup_zeroing.cpp \
    setup_device_client.cpp \
    setup_sysio_manager.cpp \
    setup_driver_serial.cpp \
    setup_device_actualtime.cpp \
    systemstatus.cpp \
    monitor_sdo_data.cpp \
    monitor_axis_count.cpp \
    monitor_driver_error.cpp \
    dtphkeyfunction.cpp \
    job_teach_mapping.cpp \
    Raon/Manager/CManagerINIWidget.cpp \
    Raon/Manager/CManagerRobot.cpp \
    Raon/Manager/CManagerINI.cpp \
    Raon/Manager/CManagerPath.cpp \
    Raon/Include/CTackTimeClock.cpp \
    datatabwidget_robo.cpp \
    datamanager_robo.cpp \
    json_base.cpp \
    aligncombobox.cpp \
    boolpushbutton.cpp \
    dlg_numpad.cpp \
    dlg_motion_select.cpp \
    dlg_open.cpp \
    dlg_save.cpp \
    generalmotion.cpp \
    Raon/Manager/mediator.cpp \
    monitor_axis_rpm.cpp \
    setup_robot_torque_limit.cpp \
    dlg_auto_setting_torque_limit.cpp


HEADERS += $$COREDEV_DIR/include/cnrobo.h \
        $$COREDEV_DIR/include/cntype.h \
        $$COREDEV_DIR/include/cnerror.h \
    mainwindow.h \
    axismonitor.h \
    clickablewidgets.h \
    comm_log.h \
    comm_interface.h \
    comm_errorcode_msg.h \
    comm_host_tcpip.h \
    comm_version_01.h \
#    comm_version_02.h \
#    comm_version1.h \
#    comm_version2.h \
    corerobotdefine.h \
    dlg_iomanager.h \
    dlg_keyboard.h \
    dlg_login.h \
    dlg_messagebox.h \
    dlg_number.h \
    dlg_program.h \
    dlginfomation.h \
    dtpkeyfunction.h \
    form_job.h \
    form_monitor.h \
    form_parameter.h \
    form_setup.h \
    formsubmenu.h \
    job_jobeditor.h \
    job_teach.h \
    job_teach_data.h \
    job_teach_program.h \
    job_test.h \
    job_test_run.h \
    monaxisfollowerr.h \
    monitor_axis.h \
    monitor_axis_speed.h \
    monitor_axis_torque.h \
    monitor_axis_overload.h \
    monitor_log.h \
    monitor_log_error.h \
    monitor_log_system.h \
    monitordio.h \
    monitordriver.h \
    monitorios.h \
    multiturn_reset.h \
    para_robotpara.h \
    para_servo_torquetable.h \
    passwordedit.h \
    servoparatable.h \
    setup_device.h \
    setup_device_time.h \
    setupcommserver.h \
    setuphostmanager.h \
    setupiomanager.h \
    setupjogaxis.h \
    setuprobot.h \
    setupsystem.h \
    setuptorquelimit.h \
    userparamter.h \
    setup_zeroing.h \
    setup_device_client.h \
    define_default.h \
    define_robotconfig.h \
    define_macro.h \
    define_variable.h \
    setup_sysio_manager.h \
    setup_driver_serial.h \
    setup_device_actualtime.h \
    systemstatus.h \
    monitor_sdo_data.h \
    monitor_axis_count.h \
    monitor_driver_error.h \
    dtphkeyfunction.h \
    Raon/Include/VersionHistory.h \
    job_teach_mapping.h \
    Raon/Manager/CManagerINIWidget.h \
    Raon/Manager/CManagerRobot.h \
    Raon/Manager/CManagerINI.h \
    Raon/Manager/CManagerPath.h \
    Raon/Include/CTackTimeClock.h \
    datatabwidget_robo.h \
    define_struct.h \
    datamanager_robo.h \
    json_base.h \
    aligncombobox.h \
    boolpushbutton.h \
    dlg_numpad.h \
    dlg_motion_select.h \
    dlg_open.h \
    dlg_save.h \
    generalmotion.h \
    Raon/Manager/mediator.h \
    monitor_axis_rpm.h \
    Raon/Include/doxygen_format.h \
    setup_robot_torque_limit.h \
    dlg_auto_setting_torque_limit.h


FORMS += mainwindow.ui \
         form_job.ui \
    axismonitor.ui \
    comm_log.ui \
    comm_host_tcpip.ui \
    dlg_iomanager.ui \
    dlg_keyboard.ui \
    dlg_login.ui \
    dlg_messagebox.ui \
    dlg_number.ui \
    dlg_program.ui \
    dlginfomation.ui \
    form_monitor.ui \
    job_teach_data.ui \
    job_teach_program.ui \
    job_test_run.ui \
    monitor_axis_speed.ui \
    monitor_axis_torque.ui \
    monitor_axis_overload.ui \
    monitor_extio.ui \
    monitor_log_system.ui \
    multiturn_reset.ui \
    para_robotpara.ui \
    para_servo_torquetable.ui \
    passwordedit.ui \
    setup_device.ui \
    setup_device_client.ui \
    setup_device_time.ui \
    setupcommserver.ui \
    setupiomanager.ui \
    setup_zeroing.ui \
    setup_sysio_manager.ui \
    setup_driver_serial.ui \
    setup_device_actualtime.ui \
    monitor_axis_count.ui \
    monitor_driver_error.ui \
    job_teach_mapping.ui \
    Raon/Manager/CManagerINIWidget.ui \
    dlg_numpad.ui \
    dlg_motion_select.ui \
    dlg_open.ui \
    dlg_save.ui \
    generalmotion.ui \
    #monitor_axis_rpm.ui
    setup_robot_torque_limit.ui \
    dlg_auto_setting_torque_limit.ui

RESOURCES += $$PWD/resource.qrc

true{
        DEFINES += DEF_TYPE_LIB
        TEMPLATE = lib
        TARGET = customui
        CONFIG += plugin
        target.path = /mnt/mtd5
        INSTALLS = target mypackage
        INCLUDEPATH += $$COREDEV_DIR/cui/include
        HEADERS -= $$COREDEV_DIR/include/cnrobo.h
        HEADERS += $$COREDEV_DIR/cui/include/cuiapi.h \
                        $$COREDEV_DIR/cui/include/cuifunc.h \
                        $$COREDEV_DIR/cui/include/cuiecat.h
        LIBS =
}

DISTFILES += \
    ../programs/01_WTR-SD-300_G/b_door_open \
    ../programs/01_WTR-SD-300_G/b_ing_state \
    ../programs/01_WTR-SD-300_G/b_station_save \
    ../programs/01_WTR-SD-300_G/background \
    ../programs/01_WTR-SD-300_G/ck_stn \
    ../programs/01_WTR-SD-300_G/ck_slvarm_offset \
    ../programs/01_WTR-SD-300_G/down \
    ../programs/01_WTR-SD-300_G/exchange \
    ../programs/01_WTR-SD-300_G/extend \
    ../programs/01_WTR-SD-300_G/home \
    ../programs/01_WTR-SD-300_G/init_station_save \
    ../programs/01_WTR-SD-300_G/pick \
    ../programs/01_WTR-SD-300_G/place \
    ../programs/01_WTR-SD-300_G/ptop_joint \
    ../programs/01_WTR-SD-300_G/ptop_trans \
    ../programs/01_WTR-SD-300_G/retract \
    ../programs/01_WTR-SD-300_G/rmr_ready \
    ../programs/01_WTR-SD-300_G/m_goto_joint \
    ../programs/01_WTR-SD-300_G/m_goto_trans \
    ../programs/01_WTR-SD-300_G/safe_pose \
    ../programs/01_WTR-SD-300_G/set_cvtjoint_args \
    ../programs/01_WTR-SD-300_G/set_hint \
    ../programs/01_WTR-SD-300_G/set_init_vals \
    ../programs/01_WTR-SD-300_G/set_master_arm \
    ../programs/01_WTR-SD-300_G/set_motion_linear \
    ../programs/01_WTR-SD-300_G/set_motion_offset \
    ../programs/01_WTR-SD-300_G/set_motion_raxis \
    ../programs/01_WTR-SD-300_G/set_point_data \
    ../programs/01_WTR-SD-300_G/set_running_state \
    ../programs/01_WTR-SD-300_G/up \
    ../programs/01_WTR-SD-300_G/wait_pos \
    ../programs/01_WTR-SD-300_G/ck_hand_out \
    ../programs/01_WTR-SD-300_G/ck_ingcondition \
    ../programs/01_WTR-SD-300_G/ck_grip \
    ../programs/01_WTR-SD-300_G/grip \
    ../programs/01_WTR-SD-300_G/ungrip \
    ../programs/01_WTR-SD-300_G/up_hand_edge \
    ../programs/01_WTR-SD-300_G/b_ck_grip \
    ../programs/01_WTR-SD-300_G/b_fan \
    ../programs/01_WTR-SD-300_G/b_retract \
    ../programs/01_WTR-SD-300_G/get_grip_state \
    ../programs/01_WTR-SD-300_G/get_grip_time \
    ../programs/01_WTR-SD-300_G/hand_swap \
    ../programs/01_WTR-SD-300_G/move_motion \
    ../programs/01_WTR-SD-300_G/delta_pick \
    ../programs/01_WTR-SD-300_G/set_safe_pram1 \
    ../programs/01_WTR-SD-300_G/awc_correction \
    ../programs/01_WTR-SD-300_G/awc_extend \
    ../programs/01_WTR-SD-300_G/awc_get_align_point \
    ../programs/01_WTR-SD-300_G/awc_retract \
    ../programs/01_WTR-SD-300_G/awc_select \
    ../programs/01_WTR-SD-300_G/awc_teaching \
    ../programs/02_WTR-SD-300_P/up \
    ../programs/02_WTR-SD-300_P/wait_pos \
    ../programs/02_WTR-SD-300_P/up_hand_edge \
    ../programs/02_WTR-SD-300_P/set_safe_pram1 \
    ../programs/02_WTR-SD-300_P/set_running_state \
    ../programs/02_WTR-SD-300_P/set_point_data \
    ../programs/02_WTR-SD-300_P/set_motion_raxis \
    ../programs/02_WTR-SD-300_P/set_motion_offset \
    ../programs/02_WTR-SD-300_P/set_motion_linear \
    ../programs/02_WTR-SD-300_P/set_master_arm \
    ../programs/02_WTR-SD-300_P/set_init_vals \
    ../programs/02_WTR-SD-300_P/set_hint \
    ../programs/02_WTR-SD-300_P/set_cvtjoint_args \
    ../programs/02_WTR-SD-300_P/safe_pose \
    ../programs/02_WTR-SD-300_P/rmr_ready \
    ../programs/02_WTR-SD-300_P/retract \
    ../programs/02_WTR-SD-300_P/ptop_trans \
    ../programs/02_WTR-SD-300_P/ptop_joint \
    ../programs/02_WTR-SD-300_P/place \
    ../programs/02_WTR-SD-300_P/pick \
    ../programs/02_WTR-SD-300_P/m_goto_trans \
    ../programs/02_WTR-SD-300_P/m_goto_joint \
    ../programs/02_WTR-SD-300_P/init_station_save \
    ../programs/02_WTR-SD-300_P/home \
    ../programs/02_WTR-SD-300_P/hand_swap \
    ../programs/02_WTR-SD-300_P/extend \
    ../programs/02_WTR-SD-300_P/down \
    ../programs/02_WTR-SD-300_P/delta_pick \
    ../programs/02_WTR-SD-300_P/ck_wafer \
    ../programs/02_WTR-SD-300_P/ck_stn \
    ../programs/02_WTR-SD-300_P/ck_ingcondition \
    ../programs/02_WTR-SD-300_P/ck_hand_out \
    ../programs/02_WTR-SD-300_P/b_station_save \
    ../programs/02_WTR-SD-300_P/b_retract \
    ../programs/02_WTR-SD-300_P/b_iswafer \
    ../programs/02_WTR-SD-300_P/b_ing_state \
    ../programs/02_WTR-SD-300_P/b_fan \
    ../programs/02_WTR-SD-300_P/b_door_open \
    ../programs/02_WTR-SD-300_P/background \
    ../programs/02_WTR-SD-300_P/awc_teaching \
    ../programs/02_WTR-SD-300_P/awc_select \
    ../programs/02_WTR-SD-300_P/awc_retract \
    ../programs/02_WTR-SD-300_P/awc_get_align_point \
    ../programs/02_WTR-SD-300_P/awc_extend \
    ../programs/02_WTR-SD-300_P/awc_correction \
    ../programs/02_WTR-SD-300_P/arm_select \
    ../programs/02_WTR-SD-300_P/ck_slvarm_offset \
    ../programs/02_WTR-SD-300_P/map \
    ../programs/02_WTR-SD-300_P/move_stop \
    ../programs/02_WTR-SD-300_P/map_move_stop \
    ../programs/02_WTR-SD-300_P/move_motion \
    ../programs/03_VACTRA-SP-300/awc_correction \
    ../programs/03_VACTRA-SP-300/awc_teaching \
    ../programs/03_VACTRA-SP-300/awc_extend \
    ../programs/03_VACTRA-SP-300/awc_get_align_point \
    ../programs/03_VACTRA-SP-300/awc_retract \
    ../programs/03_VACTRA-SP-300/awc_select \
    ../programs/03_VACTRA-SP-300/background \
    ../programs/03_VACTRA-SP-300/b_door_open \
    ../programs/03_VACTRA-SP-300/b_iswafer \
    ../programs/03_VACTRA-SP-300/b_retract \
    ../programs/03_VACTRA-SP-300/b_fan \
    ../programs/03_VACTRA-SP-300/ck_stn \
    ../programs/03_VACTRA-SP-300/ck_issingular \
    ../programs/03_VACTRA-SP-300/ck_cur_condition \
    ../programs/03_VACTRA-SP-300/ck_hand_out \
    ../programs/03_VACTRA-SP-300/ck_safe_pose \
    ../programs/03_VACTRA-SP-300/down \
    ../programs/03_VACTRA-SP-300/extend \
    ../programs/03_VACTRA-SP-300/home \
    ../programs/03_VACTRA-SP-300/hand_swap \
    ../programs/03_VACTRA-SP-300/m_goto_joint \
    ../programs/03_VACTRA-SP-300/m_goto_trans \
    ../programs/03_VACTRA-SP-300/move_singular \
    ../programs/03_VACTRA-SP-300/pick \
    ../programs/03_VACTRA-SP-300/place \
    ../programs/03_VACTRA-SP-300/ptop_joint \
    ../programs/03_VACTRA-SP-300/ptop_trans \
    ../programs/03_VACTRA-SP-300/retract \
    ../programs/03_VACTRA-SP-300/safe_pose \
    ../programs/03_VACTRA-SP-300/set_init_vals \
    ../programs/03_VACTRA-SP-300/set_hint \
    ../programs/03_VACTRA-SP-300/set_master_arm \
    ../programs/03_VACTRA-SP-300/set_motion_linear \
    ../programs/03_VACTRA-SP-300/set_motion_raxis \
    ../programs/03_VACTRA-SP-300/set_point_data \
    ../programs/03_VACTRA-SP-300/set_running_state \
    ../programs/03_VACTRA-SP-300/b_station_save \
    ../programs/03_VACTRA-SP-300/up \
    ../programs/03_VACTRA-SP-300/up_hand_edge \
    ../programs/03_VACTRA-SP-300/wait_pos \
    ../programs/04_VACTRA_Q/background \
    ../programs/04_VACTRA_Q/set_init_vals \
    ../programs/04_VACTRA_Q/home \
    ../programs/04_VACTRA_Q/safe_pose \
    ../programs/04_VACTRA_Q/clr_flags \
    ../programs/04_VACTRA_Q/b_station_save \
    ../programs/04_VACTRA_Q/b_door_open \
    ../programs/04_VACTRA_Q/b_fan \
    ../programs/04_VACTRA_Q/b_iswafer \
    ../programs/04_VACTRA_Q/b_retract \
    ../programs/04_VACTRA_Q/ck_iswafer \
    ../programs/04_VACTRA_Q/step_wait_pos \
    ../programs/04_VACTRA_Q/step_extend \
    ../programs/04_VACTRA_Q/step_up \
    ../programs/04_VACTRA_Q/step_down \
    ../programs/04_VACTRA_Q/step_retract \
    ../programs/04_VACTRA_Q/pick \
    ../programs/04_VACTRA_Q/place \
    ../programs/04_VACTRA_Q/set_point_data \
    ../programs/04_VACTRA_Q/set_running_state \
    ../programs/04_VACTRA_Q/ptop_joint \
    ../programs/04_VACTRA_Q/ck_cur_condition \
    ../programs/04_VACTRA_Q/awc_teaching \
    ../programs/04_VACTRA_Q/awc_extend \
    ../programs/04_VACTRA_Q/awc_retract \
    ../programs/04_VACTRA_Q/set_init_stn_vals \
    ../programs/04_VACTRA_Q/awc_select \
    ../programs/04_VACTRA_Q/awc_correction \
    ../programs/04_VACTRA_Q/awc_get_align_point \
    ../programs/02_WTR-SD-300_P/ck_jump_wait_sub \
    ../programs/01_WTR-SD-300_G/ck_jump_wait_sub

    DISTRIBU_DIR = $$PWD/distribution/10_ATRA  #ATRA Series (ATRA-SC, ATRA-SV)
#    DISTRIBU_DIR = $$PWD/distribution/01_WTR-SD-300_G
#    DISTRIBU_DIR = $$PWD/distribution/02_WTR-SD-300_P
#    DISTRIBU_DIR = $$PWD/distribution/03_VACTRA-SP-300
#    DISTRIBU_DIR = $$PWD/distribution/04_VACTRA_Q
#    DISTRIBU_DIR = $$PWD/distribution/10_WTR-SD-300_G_3P  #ATRA-SC (Grip + Passive)
#    DISTRIBU_DIR = $$PWD/distribution/11_WTR-SD-300_P_EX #ATRA-SV (Variable hand)//2024_06_07_shha

INCLUDEPATH += $$DISTRIBU_DIR

#common
SOURCES += $$DISTRIBU_DIR/form_main.cpp \
    $$DISTRIBU_DIR/goto_point.cpp \
    $$DISTRIBU_DIR/job_teach_jointcoordi.cpp \
    $$DISTRIBU_DIR/job_test_generalmotion.cpp \
    $$DISTRIBU_DIR/job_test_motion.cpp \
    $$DISTRIBU_DIR/job_test_ptop.cpp \
    $$DISTRIBU_DIR/job_test_station.cpp \
    $$DISTRIBU_DIR/setup_interlock.cpp \
    $$DISTRIBU_DIR/dlg_motionset.cpp\
    $$DISTRIBU_DIR/dlg_stn_param_copy.cpp \
    $$DISTRIBU_DIR/dlg_speed_select.cpp \
    $$DISTRIBU_DIR/dlg_arm_select.cpp \   ## DUAL_SCARA CASE



HEADERS += $$DISTRIBU_DIR/form_main.h \
    $$DISTRIBU_DIR/goto_point.h \
    $$DISTRIBU_DIR/job_teach_jointcoordi.h \
    $$DISTRIBU_DIR/job_test_generalmotion.h \
    $$DISTRIBU_DIR/job_test_motion.h \
    $$DISTRIBU_DIR/job_test_ptop.h \
    $$DISTRIBU_DIR/job_test_station.h \
    $$DISTRIBU_DIR/setup_interlock.h \
    $$DISTRIBU_DIR/dlg_motionset.h\
    $$DISTRIBU_DIR/dlg_stn_param_copy.h \
    $$DISTRIBU_DIR/dlg_speed_select.h \
    $$DISTRIBU_DIR/dlg_arm_select.h \## DUAL_SCARA CASE



FORMS += $$DISTRIBU_DIR/form_main.ui \
    $$DISTRIBU_DIR/goto_point.ui \
    $$DISTRIBU_DIR/job_teach_jointcoordi.ui \
    $$DISTRIBU_DIR/job_test_generalmotion.ui \
    $$DISTRIBU_DIR/job_test_motion.ui \
    $$DISTRIBU_DIR/job_test_ptop.ui \
    $$DISTRIBU_DIR/job_test_station.ui \
    $$DISTRIBU_DIR/dlg_motionset.ui\
    $$DISTRIBU_DIR/dlg_stn_param_copy.ui \
    $$DISTRIBU_DIR/dlg_speed_select.ui \
    $$DISTRIBU_DIR/dlg_arm_select.ui \## DUAL_SCARA CASE


#AWC

SOURCES +=  $$DISTRIBU_DIR/awc_teaching_data.cpp \
    $$DISTRIBU_DIR/dlg_awcteach_static.cpp \
    $$DISTRIBU_DIR/monitor_awc.cpp
HEADERS += $$DISTRIBU_DIR/awc_teaching_data.h \
    $$DISTRIBU_DIR/dlg_awcteach_static.h \
    $$DISTRIBU_DIR/monitor_awc.h
FORMS += $$DISTRIBU_DIR/awc_teaching_data.ui \
    $$DISTRIBU_DIR/dlg_awcteach_static.ui \
    $$DISTRIBU_DIR/monitor_awc.ui


#rapidJson

    JSON_DIR = $$PWD/Raon/rapidjson
    INCLUDEPATH += $$JSON_DIR

HEADERS += $$JSON_DIR/allocators.h \
    $$JSON_DIR/cursorstreamwrapper.h \
    $$JSON_DIR/document.h \
    $$JSON_DIR/encodedstream.h \
    $$JSON_DIR/encodings.h \
    $$JSON_DIR/filereadstream.h \
    $$JSON_DIR/filewritestream.h \
    $$JSON_DIR/fwd.h \
    $$JSON_DIR/istreamwrapper.h \
    $$JSON_DIR/memorybuffer.h \
    $$JSON_DIR/memorystream.h \
    $$JSON_DIR/ostreamwrapper.h \
    $$JSON_DIR/pointer.h \
    $$JSON_DIR/prettywriter.h \
    $$JSON_DIR/rapidjson.h \
    $$JSON_DIR/reader.h \
    $$JSON_DIR/schema.h \
    $$JSON_DIR/stream.h \
    $$JSON_DIR/stringbuffer.h \
    $$JSON_DIR/uri.h \
    $$JSON_DIR/writer.h \
    $$JSON_DIR/error/en.h \
    $$JSON_DIR/error/error.h \
    $$JSON_DIR/internal/biginteger.h \
    $$JSON_DIR/internal/clzll.h \
    $$JSON_DIR/internal/diyfp.h \
    $$JSON_DIR/internal/dtoa.h \
    $$JSON_DIR/internal/ieee754.h \
    $$JSON_DIR/internal/itoa.h \
    $$JSON_DIR/internal/meta.h \
    $$JSON_DIR/internal/pow10.h \
    $$JSON_DIR/internal/regex.h \
    $$JSON_DIR/internal/stack.h \
    $$JSON_DIR/internal/strfunc.h \
    $$JSON_DIR/internal/strtod.h \
    $$JSON_DIR/internal/swap.h \
    $$JSON_DIR/msinttypes/inttypes.h \
    $$JSON_DIR/msinttypes/stdint.h
