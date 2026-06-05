#ifndef __CRBAPI_H__
#define __CRBAPI_H__	1

#ifdef X86VC
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT __attribute__ ((visibility ("default")))
#endif
#include "crbtype.h"

class DLL_EXPORT  crbapi
{
public:
    crbapi();

    static int version;

    static int get_axis_count();
    static int get_ctl_mode();


    static void get_cur_joint(int id, float* joint);
    static void get_cmd_joint(int id, float* joint);
    static void get_cur_enc(int id, long* enc);
    static void get_cmd_enc(int id, long* enc);

    static int calc_foward_kinematics(int id, float* ang, crmatrix* trans);
    static int calc_inverse_kinematics(int id, crmatrix* trans, float* oldang, float* newang, CrConstraint *conf);

    static int get_cur_tool(int id, crmatrix* tftool, float* weight);
    static int get_cur_base(int id, crmatrix* base);

    static int get_cycletime_ms();

    // servo user pdo
    static int get_user_input1(int id, long* input1, int naxis);
    static int get_user_input2(int id, long* input1, int naxis);
    static int get_user_input3(int id, long* input1, int naxis);
    static int get_user_input4(int id, long* input1, int naxis);
    static int get_user_input5(int id, long* input1, int naxis);


    static int set_user_output1(int id, long *output1, int naxis);
    static int set_user_output2(int id, long *output2, int naxis);
    static int set_user_output3(int id, long *output2, int naxis);
    static int set_user_output4(int id, long *output2, int naxis);
    static int set_user_output5(int id, long *output2, int naxis);

    static int get_cur_torque(int id, short* tor);
    static int get_ref_torque(int id, short* tor);

    // user slave

    static int get_user_cur_status_word(int id, long* status, int naxis); //status
    static int get_user_cur_mode_of_operation(int id, long* op, int naxis); //cur op mode
    static int get_user_cur_position(int id, long* pos, int naxis); //cur encoder
    static int get_user_cur_velocity(int id, long* vel, int naxis); //cur velocity
    static int get_user_cur_torque(int id, short int *tor, int naxis); //cur torque
    static int get_user_cur_error_code(int id, short *error, int naxis); //error


    static int set_user_target_control_word(int id, long* control, int naxis); //control
    static int set_user_target_mode_of_operation(int id, long* op, int naxis); //op mode
    static int set_user_target_position(int id, long* pos, int naxis); //target encoder
    static int set_user_target_velocity(int id, long* vel, int naxis); //target velocity
    static int set_user_target_torque(int id, short* tor, int naxis); //target torque

    static int get_override_speed(int id, int speed);

    static int get_cur_uc(int id, crmatrix* out);
    static int get_cmd_uc(int id, crmatrix* out);

    static int set_collision_detect(int id, int value);
    static int set_cmd_tor(int id, int naxis, short* tor);

    static int get_run_done_status();

    static int get_ftsensor_force(int* value, int index); /*value -> force x,y,z, index means sensor index */
    static int get_ftsensor_torque(int* value, int index); /*value -> torque rx,ry,rz, index means sensor index*/

    static int get_current_first_encoder(int id, long* value, int naxis);
    static int get_current_second_encoder(int id, long* value, int naxis);

    static int get_cur_velocity(int id, long* value, int naxis);

    static int set_cmd_joint(int id, float* joint);

    static int set_rs485_pdo_communication(int value); // 0 == stop , 1 == communication start
    static int get_rs485_pdo_communication();  // 0 == stop , 1 == communication start

    static int set_control_mode(int value);
    static int get_control_mode();

    static int set_control_coordinate(int value);
    static int get_control_coordinate();
    static int get_ltp_operation();

    static int set_user_error(int,int,char*);

    static int get_joint_torque(int index, short* value);
    static float get_ftsensor_threshold(int index);
    static bool get_LTP_jointsensor_enable();


    static int get_cur_position(int id, long *pos, int naxis);
    static int set_cur_position(int id, long *pos, int naxis);
    static int get_target_position(int id, long *pos, int naxis);
    static int set_target_position(int id, long *pos, int naxis);
    static int get_target_mode_of_operation(int id, long *op, int naxis);
    static int set_target_mode_of_operation(int id, long *op, int naxis);

    static int set_cur_torque(int id, short *tor, int naxis);
    static int get_target_torque(int id, short *tor, int naxis);

    static int get_status_word(int id, int *val, int naxis);
    static int get_control_word(int id, int *val, int naxis);
    static int set_control_word(int id, long *val, int naxis);

    static int get_enc_reset();
    static int set_enc_reset(int val);

    static int get_Mode_Of_Operation(int axis, int* val);
    static int set_Mode_Of_Operation(int axis, int val);


    static long get_JTSensor_Init_Value(int axis);

    static float get_JTSensor_Scale(int axis);
    static float get_JTSensor_Threshold(int axis);
    static float get_JTSensor_Inertia_Ratio(int axis);
    static float get_JTSensor_Damp_Ratio(int axis);
    static int get_JTSensor_Collision_Enable();
    static float get_JTSensor_Collision_Threshold(int axis);

};

#endif
