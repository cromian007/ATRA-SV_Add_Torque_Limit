#include <QDebug>

#include "motordriver.h"

STRUCT_PANA servoParams[] = {

    //  Category 0 : Basic configuration

    {0x3000,    0x00,   "For manufacturer's use",
        UNIT_NONE,          0,      1,          TYPE_I16,   ACCESS_RW},
    {0x3001,    0x00,   "Control mode setup",
        UNIT_NONE,          0,      6,          TYPE_I16,   ACCESS_RW},
    {0x3002,    0x00,   "Real-time auto-gain tuning setup",
        UNIT_NONE,          0,      6,          TYPE_I16,   ACCESS_RW},
    {0x3003,    0x00,   "Real-time auto-tuning machine stiffness setup",
        UNIT_NONE,          0,      31,         TYPE_I16,   ACCESS_RW},
    {0x3004,    0x00,   "Inertia ratio",
        UNIT_PERSENT,       0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3011,    0x00,
        "Number of output pulses per motor revolution (Not supported)",
        UNIT_PULSE_R,       1,      262144,     TYPE_I32,   ACCESS_RW},
    {0x3012,    0x00,   "Reversal of pulse output logic (Not supported)",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3013,    0x00,   "1st torque limit",
        UNIT_PERSENT,       0,      500,        TYPE_I16,   ACCESS_RW},
    {0x3014,    0x00,   "Position deviation excess setup",
        UNIT_COMMAND,       0,      134217728,  TYPE_I32,   ACCESS_RW},
    {0x3015,    0x00,   "Absolute encoder setup",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3016,    0x00,   "External regenerative resistor setup",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3017,    0x00,
        "Selection of load factor for external regenerative resistor",
        UNIT_NONE,          0,      4,          TYPE_I16,   ACCESS_RW},

    //  Category 1 : Gain tuning

    {0x3100,    0x00,   "1st gain of position loop",
        UNIT_01_S,          0,      30000,      TYPE_I16,   ACCESS_RW},
    {0x3101,    0x00,   "1st velocity loop gain",
        UNIT_01HZ,          1,      32767,      TYPE_I16,   ACCESS_RW},
    {0x3102,    0x00,   "1st velocity loop integration time constant",
        UNIT_01MS,          1,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3103,    0x00,   "1st filter of velocity detection",
        UNIT_NONE,          0,      5,          TYPE_I16,   ACCESS_RW},
    {0x3104,    0x00,   "1st torque filter time constant",
        UNIT_001MS,         0,      2500,       TYPE_I16,   ACCESS_RW},
    {0x3105,    0x00,   "2nd gain of position loop",
        UNIT_01_S,          0,      30000,      TYPE_I16,   ACCESS_RW},
    {0x3106,    0x00,   "2nd velocity loop gain",
        UNIT_01HZ,          1,      32767,      TYPE_I16,   ACCESS_RW},
    {0x3107,    0x00,   "2nd velocity loop integration time constant",
        UNIT_01MS,          1,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3108,    0x00,   "2nd filter of velocity detection",
        UNIT_NONE,          0,      5,          TYPE_I16,   ACCESS_RW},
    {0x3109,    0x00,   "2nd torque filter time constant",
        UNIT_001MS,         0,      2500,      TYPE_I16,   ACCESS_RW},
    {0x3110,    0x00,   "Velocity feed forward gain",
        UNIT_01PER,         0,      1000,      TYPE_I16,   ACCESS_RW},
    {0x3111,    0x00,   "Velocity feed forward filter",
        UNIT_001MS,         0,      6400,       TYPE_I16,   ACCESS_RW},
    {0x3112,    0x00,   "Torque feed forward gain",
        UNIT_01PER,         0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3113,    0x00,   "Torque feed forward filter",
        UNIT_001MS,         0,      6400,       TYPE_I16,   ACCESS_RW},
    {0x3114,    0x00,   "2nd gain setup",
        UNIT_NONE,          0,      1,          TYPE_I16,   ACCESS_RW},
    {0x3115,    0x00,   "Mode of position control switching",
        UNIT_NONE,          0,      10,         TYPE_I16,   ACCESS_RW},
    {0x3116,    0x00,   "Delay time of position control switching",
        UNIT_01MS,          0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3117,    0x00,   "Level of position control switching",
        UNIT_NONE,          0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3118,    0x00,   "Hysteresis at position control switching",
        UNIT_NONE,          0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3119,    0x00,   "Position gain switching time",
        UNIT_01MS,          0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3120,    0x00,   "Mode of velocity control switching",
        UNIT_NONE,          0,      5,          TYPE_I16,   ACCESS_RW},
    {0x3121,    0x00,   "Delay time of velocity control switching",
        UNIT_01MS,          0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3122,    0x00,   "Level of velocity control switching",
        UNIT_NONE,          0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3123,    0x00,   "Hysteresis at velocity control switching",
        UNIT_NONE,          0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3124,    0x00,   "Mode of torque control switching",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3125,    0x00,   "Delay time of torque control",
        UNIT_01MS,          0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3126,    0x00,   "Level of torque control switching",
        UNIT_NONE,          0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3127,    0x00,   "Hysteresis at torque control switching",
        UNIT_NONE,          0,      20000,      TYPE_I16,   ACCESS_RW},

    //  Category 2 : Anti-vibration filter

    {0x3200,    0x00,   "Adaptive filter mode setup",
        UNIT_NONE,          0,      4,          TYPE_I16,   ACCESS_RW},
    {0x3201,    0x00,   "1st notch frequency",
        UNIT_HZ,            50,     5000,       TYPE_I16,   ACCESS_RW},
    {0x3202,    0x00,   "1st notch width selection",
        UNIT_NONE,          0,      20,         TYPE_I16,   ACCESS_RW},
    {0x3203,    0x00,   "1st notch depth selection",
        UNIT_NONE,          0,      99,         TYPE_I16,   ACCESS_RW},
    {0x3204,    0x00,   "2nd notch frequency",
        UNIT_HZ,            50,     5000,       TYPE_I16,   ACCESS_RW},
    {0x3205,    0x00,   "2nd notch width selection",
        UNIT_NONE,          0,      20,         TYPE_I16,   ACCESS_RW},
    {0x3206,    0x00,   "2nd notch depth selection",
        UNIT_NONE,          0,      99,         TYPE_I16,   ACCESS_RW},
    {0x3207,    0x00,   "3rd notch frequency",
        UNIT_HZ,            50,     5000,       TYPE_I16,   ACCESS_RW},
    {0x3208,    0x00,   "3rd notch width selection",
        UNIT_NONE,          0,      20,         TYPE_I16,   ACCESS_RW},
    {0x3209,    0x00,   "3rd notch depth selection",
        UNIT_NONE,          0,      99,         TYPE_I16,   ACCESS_RW},
    {0x3210,    0x00,   "4th notch frequency",
        UNIT_HZ,            50,     5000,       TYPE_I16,   ACCESS_RW},
    {0x3211,    0x00,   "4th notch width selection",
        UNIT_NONE,          0,      20,         TYPE_I16,   ACCESS_RW},
    {0x3212,    0x00,   "4th notch depth selection",
        UNIT_NONE,          0,      99,         TYPE_I16,   ACCESS_RW},
    {0x3213,    0x00,   "Selection of damping filter switching",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3214,    0x00,   "1st damping freqency",
        UNIT_01HZ,          0,      2000,       TYPE_I16,   ACCESS_RW},
    {0x3215,    0x00,   "1st damping filter setup",
        UNIT_01HZ,          0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3216,    0x00,   "2nd damping freqency",
        UNIT_01HZ,          0,      2000,       TYPE_I16,   ACCESS_RW},
    {0x3217,    0x00,   "2nd damping filter setup",
        UNIT_01HZ,          0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3218,    0x00,   "3rd damping freqency",
        UNIT_01HZ,          0,      2000,       TYPE_I16,   ACCESS_RW},
    {0x3219,    0x00,   "3rd damping filter setup",
        UNIT_01HZ,          0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3220,    0x00,   "4th damping freqency",
        UNIT_01HZ,          0,      2000,       TYPE_I16,   ACCESS_RW},
    {0x3221,    0x00,   "4th damping filter setup",
        UNIT_01HZ,          0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3222,    0x00,   "Positional command smoothing filter",
        UNIT_01MS,          0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3223,    0x00,   "Positional command FIR filter",
        UNIT_01MS,          0,      10000,      TYPE_I16,   ACCESS_RW},

    //  Category 3 : Velocity, torque, and full-closed controls

    {0x3312,    0x00,   "Acceleration time setup",
        UNIT_1MS_1000R_MIN, 0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3313,    0x00,   "Deceleration time setup",
        UNIT_1MS_1000R_MIN, 0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3314,    0x00,   "Sigmoid acceleration/decleration time setup",
        UNIT_1MS,           0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3317,    0x00,   "Selection of speed limit",
        UNIT_NONE,          2,      2,          TYPE_I16,   ACCESS_RW},
    {0x3323,    0x00,   "External scale selection (Not supported)",
        UNIT_NONE,          0,      2,          TYPE_I16,   ACCESS_RW},
    {0x3324,    0x00,   "Number of external scale division (Not supported)",
        UNIT_NONE,          0,      1048576,    TYPE_I32,   ACCESS_RW},
    {0x3325,    0x00,   "Denominator of external scale division (Not supported)",
        UNIT_NONE,          1,      1048576,    TYPE_I32,   ACCESS_RW},
    {0x3326,    0x00,   "Reversal of direction of external scale",
        UNIT_NONE,          0,      1,          TYPE_I16,   ACCESS_RW},
    {0x3327,    0x00,
        "External scale Z pahse disconnection detection disable (Not supported)",
        UNIT_NONE,          0,      1,          TYPE_I16,   ACCESS_RW},
    {0x3328,    0x00,   "Hybrid deviation excess setup (Not supported)",
        UNIT_COMMAND,       1,      134217728,  TYPE_I32,   ACCESS_RW},
    {0x3329,    0x00,   "Hybrid deviation clear setup (Not supported)",
        UNIT_ROTATION,      0,      100,        TYPE_I16,   ACCESS_RW},

    //  Category 4 : I.O monitor

    {0x3400,    0x00,   "SI1 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3401,    0x00,   "SI2 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3402,    0x00,   "SI3 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3403,    0x00,   "SI4 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3404,    0x00,   "SI5 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3405,    0x00,   "SI6 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3406,    0x00,   "SI7 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3407,    0x00,   "SI8 input selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3410,    0x00,   "SO1 output selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3411,    0x00,   "SO2 output selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3412,    0x00,   "SO3 output selection",
        UNIT_NONE,          0,      16777215,   TYPE_I32,   ACCESS_RW},
    {0x3416,    0x00,   "Type of analog monitor 1",
        UNIT_NONE,          0,      24,         TYPE_I16,   ACCESS_RW},
    {0x3417,    0x00,   "Analog monitor 1 output gain",
        UNIT_NONE,          0,      214748364,  TYPE_I32,   ACCESS_RW},
    {0x3418,    0x00,   "Type of analog monitor 2",
        UNIT_NONE,          0,      24,         TYPE_I16,   ACCESS_RW},
    {0x3419,    0x00,   "Analog monitor 2 output gain",
        UNIT_NONE,          0,      214748364,  TYPE_I32,   ACCESS_RW},
    {0x3421,    0x00,   "Analog monitor output setup",
        UNIT_NONE,          0,      2,          TYPE_I16,   ACCESS_RW},
    {0x3431,    0x00,   "Positioning complete (In-position)range",
        UNIT_COMMAND,       0,      262144,     TYPE_I32,   ACCESS_RW},
    {0x3432,    0x00,   "Positioning complete (In-position)output range",
        UNIT_NONE,          0,      4,          TYPE_I16,   ACCESS_RW},
    {0x3433,    0x00,   "INP hold time",
        UNIT_1MS,           0,      30000,      TYPE_I16,   ACCESS_RW},
    {0x3434,    0x00,   "Zero-speed",
        UNIT_R_MIN,         10,     20000,      TYPE_I16,   ACCESS_RW},
    {0x3435,    0x00,   "Speed coincidence range",
        UNIT_R_MIN,         10,     20000,      TYPE_I16,   ACCESS_RW},
    {0x3436,    0x00,   "At-speed (Speed arrival)",
        UNIT_R_MIN,         10,     20000,      TYPE_I16,   ACCESS_RW},
    {0x3437,    0x00,   "Mechanical brake action at stalling setup",
        UNIT_1MS,           0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3438,    0x00,   "Mechanical brake action at running setup",
        UNIT_1MS,           0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3439,    0x00,   "Brake release speed setup",
        UNIT_R_MIN,         30,     3000,       TYPE_I16,   ACCESS_RW},
    {0x3440,    0x00,   "Selection of alarm output 1",
        UNIT_NONE,          0,      14,         TYPE_I16,   ACCESS_RW},
    {0x3441,    0x00,   "Selection of alarm output 2",
        UNIT_NONE,          0,      14,         TYPE_I16,   ACCESS_RW},
    {0x3442,    0x00,   "Positioning complete (In-position)range 2",
        UNIT_COMMAND,       0,      262144,     TYPE_I32,   ACCESS_RW},

    //  Category 5 : Extended configuration

    {0x3503,    0x00,   "Denominator of pulse output division (Not supported)",
        UNIT_NONE,          0,      1048576,    TYPE_I32,   ACCESS_RW},
    {0x3504,    0x00,   "Over-travel inhibit input setup",
        UNIT_NONE,          0,      2,          TYPE_I16,   ACCESS_RW},
    {0x3505,    0x00,   "Sequence at over-travel inhibit",
        UNIT_NONE,          0,      2,          TYPE_I16,   ACCESS_RW},
    {0x3506,    0x00,   "Sequence at Servo-Off",
        UNIT_NONE,          0,      9,          TYPE_I16,   ACCESS_RW},
    {0x3507,    0x00,   "Sequence upon main power off",
        UNIT_NONE,          0,      9,          TYPE_I16,   ACCESS_RW},
    {0x3508,    0x00,   "L/V trip selection upon main power off",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3509,    0x00,   "Detection time of main power off",
        UNIT_1MS,           70,     2000,       TYPE_I16,   ACCESS_RW},
    {0x3510,    0x00,   "Sequence at alarm",
        UNIT_NONE,          0,      7,          TYPE_I16,   ACCESS_RW},
    {0x3511,    0x00,   "Torque setup for emergncy stop",
        UNIT_PERSENT,       0,      500,        TYPE_I16,   ACCESS_RW},
    {0x3512,    0x00,   "Over-load level setup",
        UNIT_PERSENT,       0,      500,        TYPE_I16,   ACCESS_RW},
    {0x3513,    0x00,   "Over-speed level setup",
        UNIT_R_MIN,         0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3514,    0x00,   "Motor working range setup",
        UNIT_01ROTATION,    0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3515,    0x00,   "Control input signal reading setup",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3521,    0x00,   "Selection of torque limit",
        UNIT_NONE,          1,      4,          TYPE_I16,   ACCESS_RW},
    {0x3522,    0x00,   "2nd torque limit",
        UNIT_PERSENT,       0,      500,        TYPE_I16,   ACCESS_RW},
    {0x3531,    0x00,   "USB axis address",
        UNIT_NONE,          0,      127,        TYPE_I16,   ACCESS_RW},
    {0x3533,    0x00,   "Pulse regenerative output limit setup (Not supported)",
        UNIT_NONE,          0,      1,          TYPE_I16,   ACCESS_RW},

    //  Category 6 : Specific configuration

    {0x3602,    0x00,   "Speed deviation excess setup",
        UNIT_R_MIN,         0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3605,    0x00,   "Position 3rd gain valid time",
        UNIT_01MS,          0,      10000,      TYPE_I16,   ACCESS_RW},
    {0x3606,    0x00,   "Position 3rd gain scale factor",
        UNIT_PERSENT,       50,     1000,       TYPE_I16,   ACCESS_RW},
    {0x3607,    0x00,   "Torque command additional value",
        UNIT_PERSENT,       -100,   100,        TYPE_I16,   ACCESS_RW},
    {0x3608,    0x00,   "Positive direction torque compensation value",
        UNIT_PERSENT,       -100,   100,        TYPE_I16,   ACCESS_RW},
    {0x3609,    0x00,   "Negative direction torque compensation value",
        UNIT_PERSENT,       -100,   100,        TYPE_I16,   ACCESS_RW},
    {0x3610,    0x00,   "Function expansion setup",
        UNIT_NONE,          0,      2047,       TYPE_I16,   ACCESS_RW},
    {0x3611,    0x00,   "Current response setup",
        UNIT_PERSENT,       50,     100,        TYPE_I16,   ACCESS_RW},
    {0x3614,    0x00,   "Emergency stop time at alarm",
        UNIT_1MS,           0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3615,    0x00,   "2nd over-speed level setup",
        UNIT_R_MIN,         0,      20000,      TYPE_I16,   ACCESS_RW},
    {0x3618,    0x00,   "Power-up wait time",
        UNIT_100MS,         0,      100,        TYPE_I16,   ACCESS_RW},
    {0x3622,    0x00,
        "AB phase external scale pulse outputting method selection",
        UNIT_NONE,          0,      1,          TYPE_I16,   ACCESS_RW},
    {0x3623,    0x00,   "Disturbance torque compensating gain",
        UNIT_PERSENT,       -100,   100,        TYPE_I16,   ACCESS_RW},
    {0x3624,    0x00,   "Disturbance observer filter",
        UNIT_001MS,         10,     2500,       TYPE_I16,   ACCESS_RW},
    {0x3627,    0x00,   "Warning latch state setup",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3631,    0x00,   "Real time auto tuning estimation speed",
        UNIT_NONE,          0,      3,          TYPE_I16,   ACCESS_RW},
    {0x3632,    0x00,   "Real time auto tuning custom setup",
        UNIT_NONE,          -32768, 32767,      TYPE_I16,   ACCESS_RW},
    {0x3634,    0x00,   "Hybrid vibration suppression gain",
        UNIT_01_S,          0,      30000,      TYPE_I16,   ACCESS_RW},
    {0x3635,    0x00,   "Hybrid vibration suppression filter",
        UNIT_001MS,         0,      6400,       TYPE_I16,   ACCESS_RW},
    {0x3637,    0x00,   "Oscillation detecting level",
        UNIT_01PER,         0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3638,    0x00,   "Alarm mask setup",
        UNIT_NONE,          -32768, 32767,      TYPE_I16,   ACCESS_RW},
    {0x3641,    0x00,   "1st damping depth",
        UNIT_NONE,          0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3642,    0x00,   "2-stage torque filter time constant",
        UNIT_001MS,         0,      2500,       TYPE_I16,   ACCESS_RW},
    {0x3643,    0x00,   "2-stage torque filter attenuation term",
        UNIT_NONE,          0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3647,    0x00,   "Function expansion setup 2",
        UNIT_NONE,          0,      15,         TYPE_I16,   ACCESS_RW},
    {0x3648,    0x00,   "Tuning filter",
        UNIT_01MS,          0,      2000,       TYPE_I16,   ACCESS_RW},
    {0x3649,    0x00,   "Command / tuning filter damping",
        UNIT_NONE,          0,      99,         TYPE_I16,   ACCESS_RW},
    {0x3650,    0x00,   "Viscous friction compensating gain",
        UNIT_01PER_1000R_MIN,   0,  10000,      TYPE_I16,   ACCESS_RW},
    {0x3651,    0x00,   "Wait time for emergency stop",
        UNIT_MS,            0,      10000,      TYPE_I16,   ACCESS_RW},

    //  Category 7 : Specific configuration 2

    {0x3700,    0x00,   "Display on LED",
        UNIT_NONE,          0,      32767,      TYPE_I16,   ACCESS_RW},
    {0x3701,    0x00,   "Display time setup upon power-up",
        UNIT_100MS,         0,      1000,       TYPE_I16,   ACCESS_RW},
    {0x3703,    0x00,   "Output setup dureing torque limit",
        UNIT_NONE,          0,      1,          TYPE_I16,   ACCESS_RW},
    {0x3714,    0x00,   "Main power off warning detection time",
        UNIT_1MS,           0,      2000,       TYPE_I16,   ACCESS_RW},
    {0x3716,    0x00,   "Torque saturation error protection frequency",
        UNIT_TIME,          0,      30000,      TYPE_I16,   ACCESS_RW},
    {0x3722,    0x00,   "Communication function extended setup 1",
        UNIT_NONE,          -32768, 32767,      TYPE_I16,   ACCESS_RW},
    {0x3723,    0x00,   "Communication function extended setup 2",
        UNIT_NONE,          -32768, 32767,      TYPE_I16,   ACCESS_RW},
    {0x3724,    0x00,   "Communication function extended setup 3",
        UNIT_NONE,          -32768, 32767,      TYPE_I16,   ACCESS_RW},
    {0x3740,    0x00,   "Station Alias setup(high)",
        UNIT_NONE,          0,      255,        TYPE_I16,   ACCESS_RW},
    {0x3741,    0x00,   "Station Alias selection",
        UNIT_NONE,          0,      2,          TYPE_I16,   ACCESS_RW},
    {0x3742,    0x00,   "Maximum continuation communication error",
        UNIT_NONE,          -32768, 32767,      TYPE_I16,   ACCESS_RW},
    {0x3743,    0x00,   "Lost link detection time",
        UNIT_MS,            0,      32767,      TYPE_I16,   ACCESS_RW},
    {0x3744,    0x00,   "Software version",
        UNIT_NONE,  -2147483648LL,    2147483647LL, TYPE_I32,   ACCESS_RO},
    {0x3793,    0x00,   "Homing return speed limit value",
        UNIT_R_MIN,         0,      20000,      TYPE_I16,   ACCESS_RW}
};

STRUCT_PANA driveProfile[] = {
    {0x6007,    0x00,   "Abort connection option code",
        UNIT_NONE,          0,          3,              TYPE_I16,   ACCESS_RW},
    {0x603F,    0x00,   "Error code",
        UNIT_NONE,          0,          65535,          TYPE_U16,   ACCESS_RO},
    {0x6040,    0x00,   "Controlword",
        UNIT_NONE,          0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x6041,    0x00,   "Statusword",
        UNIT_NONE,          0,          65535,          TYPE_U16,   ACCESS_RO},
    {0x605A,    0x00,   "Quick stop option code",
        UNIT_NONE,          0,          7,              TYPE_I16,   ACCESS_RW},
    {0x605B,    0x00,   "Shutdown option code",
        UNIT_NONE,          0,          1,              TYPE_I16,   ACCESS_RW},
    {0x605C,    0x00,   "Disable operation option code",
        UNIT_NONE,          0,          1,              TYPE_I16,   ACCESS_RW},
    {0x605D,    0x00,   "Halt option code",
        UNIT_NONE,          1,          3,              TYPE_I16,   ACCESS_RW},
    {0x605E,    0x00,   "Fault reaction option code",
        UNIT_NONE,          0,          2,              TYPE_I16,   ACCESS_RW},
    {0x6060,    0x00,   "Modes of operation",
        UNIT_NONE,          -128,       127,            TYPE_I8,    ACCESS_RW},
    {0x6061,    0x00,   "Modes of operation display",
        UNIT_NONE,          -128,       127,            TYPE_I8,    ACCESS_RO},
    {0x6062,    0x00,   "Position demand value",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x6063,    0x00,   "Position actual internal value",
        UNIT_PULSE,     -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x6064,    0x00,   "Position actual value",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x6065,    0x00,   "Following error window",
        UNIT_COMMAND,       0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6066,    0x00,   "Following error time out",
        UNIT_1MS,           0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x6067,    0x00,   "Position window",
        UNIT_COMMAND,       0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6068,    0x00,   "Position window time",
        UNIT_1MS,           0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x6069,    0x00,   "Velocity sensor actual value",
        UNIT_NONE,      -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x606A,    0x00,   "Sensor selection code",
        UNIT_NONE,          -32768,     32767,          TYPE_I16,   ACCESS_RO},
    {0x606B,    0x00,   "Velocity demand value",
        UNIT_COMMAND_S, -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x606C,    0x00,   "Velocity actual value",
        UNIT_COMMAND_S, -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x606D,    0x00,   "Velocity window",
        UNIT_COMMAND_S,     0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x606E,    0x00,   "Velocity window time",
        UNIT_1MS,           0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x606F,    0x00,   "Velocity threshold",
        UNIT_COMMAND_S,     0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x6070,    0x00,   "Velocity threshold time",
        UNIT_1MS,           0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x6071,    0x00,   "Target torque",
        UNIT_01PER,         -32768,     32767,          TYPE_I16,   ACCESS_RW},
    {0x6072,    0x00,   "Max torque",
        UNIT_01PER,         0,          65535,          TYPE_U16,   ACCESS_RW},
    {0x6073,    0x00,   "Max current",
        UNIT_01PER,         0,          65535,          TYPE_U16,   ACCESS_RO},
    {0x6074,    0x00,   "Torque demand",
        UNIT_01PER,         -32768,     32767,          TYPE_I16,   ACCESS_RO},
    {0x6075,    0x00,   "Motor rated current",
        UNIT_MA,            0,          4294967295ULL,  TYPE_U32,   ACCESS_RO},
    {0x6076,    0x00,   "Motor rated torque",
        UNIT_MNM,           0,          4294967295ULL,  TYPE_U32,   ACCESS_RO},
    {0x6077,    0x00,   "Torque actual value",
        UNIT_01PER,         -32768,     32767,          TYPE_I16,   ACCESS_RO},
    {0x6078,    0x00,   "Current actual value",
        UNIT_01PER,         -32768,     32767,          TYPE_I16,   ACCESS_RO},
    {0x6079,    0x00,   "DC link circuit voltage",
        UNIT_MV,            0,          4294967295ULL,  TYPE_U32,   ACCESS_RO},
    {0x607A,    0x00,   "Target position",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    // 0x607B : Position range limit
    {0x607B,    0x00,   "Highest sub-index supported",
        UNIT_NONE,          2,          2,              TYPE_U8,    ACCESS_RO},
    {0x607B,    0x01,   "Min position range limit",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    {0x607B,    0x02,   "Max position range limit",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    {0x607C,    0x00,   "Home offset",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    // 0x607D : Software position limit
    {0x607D,    0x00,   "Number of entries",
        UNIT_NONE,          2,          2,              TYPE_U8,    ACCESS_RO},
    {0x607D,    0x01,   "Min position limit",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    {0x607D,    0x02,   "Max position limit",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    {0x607E,    0x00,   "Polarity",
        UNIT_NONE,          0,          255,            TYPE_U8,    ACCESS_RW},
    {0x607F,    0x00,   "Max profile velocity",
        UNIT_COMMAND_S,     0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6080,    0x00,   "Max motor speed",
        UNIT_R_MIN,         0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6081,    0x00,   "Profile velocity",
        UNIT_COMMAND_S,     0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6082,    0x00,   "End velocity",
        UNIT_COMMAND_S,     0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6083,    0x00,   "Profile acceleration",
        UNIT_COMMAND_S2,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6084,    0x00,   "Profile deceleration",
        UNIT_COMMAND_S2,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6085,    0x00,   "Quick stop deceleration",
        UNIT_COMMAND_S2,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6086,    0x00,   "Motion profile type",
        UNIT_NONE,          -32768,     32767,          TYPE_I16,   ACCESS_RW},
    {0x6087,    0x00,   "Torque slope",
        UNIT_01PER_S,       0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6088,    0x00,   "Torque profile type",
        UNIT_NONE,          -32768,     32767,          TYPE_I16,   ACCESS_RW},
    // 0x608F : Position encoder resolution
    {0x608F,    0x00,   "Highest sub-index suported",
        UNIT_NONE,          2,          2,              TYPE_U8,    ACCESS_RO},
    {0x608F,    0x01,   "Encoder increments",
        UNIT_PULSE,         1,          4294967295ULL,  TYPE_U32,   ACCESS_RO},
    {0x608F,    0x02,   "Motor revolutions",
        UNIT_R,             1,          4294967295ULL,  TYPE_U32,   ACCESS_RO},
    // 0x6091 : Gear ratio
    {0x6091,    0x00,   "Number of entries",
        UNIT_NONE,          2,          2,              TYPE_U8,    ACCESS_RO},
    {0x6091,    0x01,   "Motor revolutions",
        UNIT_R,             1,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6091,    0x02,   "Shaft revolutions",
        UNIT_R,             1,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    // 0x6092 : Feed constant
    {0x6092,    0x00,   "Highest sub-index supported",
        UNIT_NONE,          2,          2,              TYPE_U8,    ACCESS_RO},
    {0x6092,    0x01,   "Feed",
        UNIT_COMMAND,       1,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6092,    0x02,   "Shaft revolutions",
        UNIT_R,             1,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6098,    0x00,   "Homming method",
        UNIT_NONE,          -128,       127,            TYPE_I8,    ACCESS_RW},
    // 0x6099 : Homing speeds
    {0x6099,    0x00,   "Number of entries",
        UNIT_NONE,          2,          2,              TYPE_U8,    ACCESS_RO},
    {0x6099,    0x01,   "Speed during search for switch",
        UNIT_COMMAND_S,     0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x6099,    0x02,   "Speed during search for zero",
        UNIT_COMMAND_S,     0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x609A,    0x00,   "Homing acceleration",
        UNIT_COMMAND_S2,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60A3,    0x00,   "Profile jerk use",
        UNIT_NONE,          1,          255,            TYPE_U8,    ACCESS_RW},
    // 0x60A4 : Profile jerk
    {0x60A4,    0x00,   "Highest sub-index supported",
        UNIT_NONE,          1,          2,              TYPE_U8,    ACCESS_RO},
    {0x60A4,    0x01,   "Profile jerk 1",
        UNIT_COMMAND_S3,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60A4,    0x02,   "Profile jerk 2",
        UNIT_COMMAND_S3,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60B0,    0x00,   "Positon offset",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    {0x60B1,    0x00,   "Velocity offset",
        UNIT_COMMAND_S, -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    {0x60B2,    0x00,   "Torque offset",
        UNIT_01PER,         -32768,     32767,          TYPE_I16,   ACCESS_RW},
    {0x60B8,    0x00,   "Touch probe function",
        UNIT_NONE,          0,      65535,              TYPE_U16,   ACCESS_RW},
    {0x60B9,    0x00,   "Touch probe status",
        UNIT_NONE,          0,      65535,              TYPE_U16,   ACCESS_RO},
    {0x60BA,    0x00,   "Touch probe pos1 pos value",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x60BB,    0x00,   "Touch probe pos1 neg value",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x60BC,    0x00,   "Touch probe pos2 pos value",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x60BD,    0x00,   "Touch probe pos2 neg value",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x60C0,    0x00,   "Interpolation sub mode select",
        UNIT_NONE,      0,              0,              TYPE_I16,   ACCESS_RW},
    // 0x60C1 : Interpolated data record
    {0x60C1,    0x00,   "Highest sub-index supported",
        UNIT_NONE,      1,              254,            TYPE_U8,    ACCESS_RO},
    {0x60C1,    0x01,   "1st set-point",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
        // 0x01 ~ 0xFE
    {0x60C1,    0xFE,   "254th set-point",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    // 0x60C2 : Interpolation time period
    {0x60C2,    0x00,   "Highest sub-index supported",
        UNIT_NONE,      2,              2,              TYPE_U8,    ACCESS_RO},
    {0x60C2,    0x01,   "Interpolation time period value",
        UNIT_NONE,      0,              255,            TYPE_U8,    ACCESS_RW},
    {0x60C2,    0x02,   "Interpolation time index",
        UNIT_NONE,      -128,           63,             TYPE_I8,    ACCESS_RW},
    // 0x60C4 : Interpolation data configuration
    {0x60C4,    0x00,   "Highest sub-index supported",
        UNIT_NONE,      6,              6,              TYPE_U8,    ACCESS_RO},
    {0x60C4,    0x01,   "Maximum buffer size",
        UNIT_NONE,      0,              4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60C4,    0x02,   "Actual buffer size",
        UNIT_NONE,      0,              4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60C4,    0x03,   "Buffer organisation",
        UNIT_NONE,      0,              1,              TYPE_U8,    ACCESS_RW},
    {0x60C4,    0x04,   "Buffer position",
        UNIT_NONE,      0,              32767,          TYPE_U16,   ACCESS_RW},
    {0x60C4,    0x05,   "Size of data record",
        UNIT_NONE,      1,              254,            TYPE_U8,    ACCESS_WO},
    {0x60C4,    0x06,   "Buffer clear",
        UNIT_NONE,      0,              1,              TYPE_U8,    ACCESS_WO},
    {0x60C5,    0x00,   "Max acceleration",
        UNIT_COMMAND_S2,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60C6,    0x00,   "Max deceleration",
        UNIT_COMMAND_S2,    0,          4294967295ULL,  TYPE_U32,   ACCESS_RW},
    // 0x60E3 : Supported homing method
    {0x60E3,    0x00,   "Number of entries",
        UNIT_NONE,      32,             32,             TYPE_U8,    ACCESS_RO},
    {0x60E3,    0x01,   "1st supported homing method",
        UNIT_NONE,      0,              32767,          TYPE_U16,   ACCESS_RO},
        // 0x01 ~ 0x20
    {0x60E3,    0x20,   "32nd supported homing method",
        UNIT_NONE,      0,              32767,          TYPE_U16,   ACCESS_RO},
    {0x60F2,    0x00,   "Positioning option code",
        UNIT_NONE,      0,              32767,          TYPE_U16,   ACCESS_RW},
    {0x60F4,    0x00,   "Following error actual value",
        UNIT_COMMAND,   -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x60FA,    0x00,   "Control effort",
        UNIT_COMMAND_S, -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x60FC,    0x00,   "Position demand internal value",
        UNIT_PULSE,     -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RO},
    {0x60FD,    0x00,   "Digital inputs",
        UNIT_NONE,      0,              4294967295ULL,  TYPE_U32,   ACCESS_RO},
    // 0x60FE : Digital outputs
    {0x60FE,    0x00,   "Number of entries",
        UNIT_NONE,      2,              2,              TYPE_U8,    ACCESS_RO},
    {0x60FE,    0x01,   "Physical outputs",
        UNIT_NONE,      0,              4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60FE,    0x02,   "Bit mask",
        UNIT_NONE,      0,              4294967295ULL,  TYPE_U32,   ACCESS_RW},
    {0x60FF,    0x00,   "Target velocity",
        UNIT_COMMAND_S, -2147483648LL,  2147483647LL,   TYPE_I32,   ACCESS_RW},
    {0x6502,    0x00,   "Supported drive modes",
        UNIT_NONE,      0,              4294967295ULL,  TYPE_U32,   ACCESS_RO}
};

MotorDriver* MotorDriver::instance = NULL;

MotorDriver::MotorDriver(QObject *parent) : QObject(parent){

}

MotorDriver* MotorDriver::getInstance(){
    if(instance == NULL){
        instance = new MotorDriver();
    }

    return instance;
}

QString MotorDriver::uintToHexString(unsigned int intNum, unsigned int length){
    QString retVal;

    retVal = QString::number(intNum, 16).toUpper();

    if(length > 1){
        retVal = retVal.rightJustified(length, '0');
    }

    retVal = tr("0x%1").arg(retVal);

    return retVal;
}

QString MotorDriver::unitToString(unsigned int unit){
    QString retVal;

    switch(unit & DEF_UNIT_NUM){
        case UNIT_1:
            retVal.append("1 ");
            break;

        case UNIT_01:
            retVal.append("0.1 ");
            break;

        case UNIT_001:
            retVal.append("0.01 ");
            break;

        case UNIT_100:
            retVal.append("100 ");
            break;

        default:
            break;
    }

    switch(unit & DEF_UNIT_TYPE){
        case UNIT_NONE:
            break;

        case UNIT_PERSENT:
            retVal.append("%");
            break;

        case UNIT_PULSE:
            retVal.append("purse");
            break;

        case UNIT_COMMAND:
            return "Command";

        case UNIT_S:
            retVal.append("s");
            break;

        case UNIT_MS:
            retVal.append("ms");
            break;

        case UNIT_HZ:
            retVal.append("Hz");
            break;

        case UNIT_R:
            retVal.append("r");
            break;

        case UNIT_MIN:
            retVal.append("min");
            break;

        case UNIT_1000R_MIN:
            retVal.append("(1000r/min)");
            break;

        case UNIT_ROTATION:
            retVal.append("rotation");
            break;

        case UNIT_TIME:
            retVal.append("time");
            break;

        case UNIT_MA:
            retVal.append("mA");
            break;

        case UNIT_MNM:
            retVal.append("mN*m");
            break;

        case UNIT_MV:
            retVal.append("mV");
            break;

        case UNIT_S2:
            retVal.append("s\u00B2");
            break;

        case UNIT_S3:
            retVal.append("s\u00B3");
            break;

        default:
            return "?";
    }

    if(unit >> DEF_UNIT_SIZE){
        if(!(unit & DEF_UNIT_NUM)){
            retVal.append(" ");
        }
        retVal.append("/ ");
        retVal.append(unitToString(unit >> DEF_UNIT_SIZE));
    }

    return retVal;
}

QString MotorDriver::dataTypeToString(ENUM_DATATYPE dataType){
    QString retVal;

    switch(dataType){
        case TYPE_I8:
            retVal = "i8";
            break;

        case TYPE_U8:
            retVal = "u8";
            break;

        case TYPE_I16:
            retVal = "i16";
            break;

        case TYPE_U16:
            retVal = "u16";
            break;

        case TYPE_I32:
            retVal = "i32";
            break;

        case TYPE_U32:
            retVal = "u32";
            break;

        default:
            retVal = "undefined";
    }

    return retVal;
}

unsigned int MotorDriver::dataTypeToFlag(ENUM_DATATYPE dataType){
    unsigned int retVal;

    switch(dataType){
        case TYPE_I8:
        case TYPE_U8:
            retVal = 8;
            break;

        case TYPE_I16:
        case TYPE_U16:
            retVal = 16;
            break;

        case TYPE_I32:
        case TYPE_U32:
            retVal = 32;
            break;

        default:
            retVal = 0;
    }

    return retVal;
}

QString MotorDriver::accessToString(ENUM_ACCESS access){
    QString retVal;

    switch(access){
        case ACCESS_NONE:
            retVal = "-";
            break;

        case ACCESS_RO:
            retVal = "ro";
            break;

        case ACCESS_WO:
            retVal = "wo";
            break;

        case ACCESS_RW:
            retVal = "rw";
            break;

        default:
            retVal = "undefined";
    }

    return retVal;
}

QMap<QString, QString> MotorDriver::structToMap(STRUCT_PANA stPana){
    QMap<QString, QString> retVal;

    retVal.insert("index", uintToHexString(stPana.index));
    retVal.insert("subIndex", uintToHexString(stPana.subIndex, 2));
    retVal.insert("name", stPana.name);
    retVal.insert("unit", unitToString(stPana.unit));
    retVal.insert("range", tr("%1 - %2").arg(stPana.lRange).arg(stPana.uRange));
    retVal.insert("dataType", dataTypeToString(stPana.dataType));
    retVal.insert("access", accessToString(stPana.access));

    return retVal;
}

void MotorDriver::enNegEdgeFlag(unsigned int *probeFuncFlag){
    unsigned int flag = DEF_PROBE_EN | DEF_PROBE_NEGATIVE;

    *probeFuncFlag = flag | (flag << DEF_PROBE_GAB);
}

void MotorDriver::enPosEdgeFlag(unsigned int *probeFuncFlag){
    unsigned int flag = DEF_PROBE_EN | DEF_PROBE_POSITIVE;

    *probeFuncFlag = flag | (flag << DEF_PROBE_GAB);
}

void MotorDriver::disProbFlag(unsigned int *probeFuncFlag){
    *probeFuncFlag = 0;
}

bool MotorDriver::isNegValStored(unsigned long dataFlag){
    unsigned long flag = DEF_PROBE_ISEN | DEF_PROBE_ISNEG_STORED;
    flag |= (flag << DEF_PROBE_GAB);

    if((dataFlag & flag) == flag){
        return true;
    }

    return false;
}

bool MotorDriver::isPosValStored(unsigned long dataFlag){
    unsigned long flag = DEF_PROBE_ISEN | DEF_PROBE_ISPOS_STORED;
    flag |= (flag << DEF_PROBE_GAB);

    if((dataFlag & flag) == flag){
        return true;
    }

    return false;
}

QList<STRUCT_PANA> MotorDriver::getServoParamList(){
    QList<STRUCT_PANA> retVal;
    int size = sizeof(servoParams) / sizeof(STRUCT_PANA);

    for(int i=0; i<size; i++){
        retVal.append(servoParams[i]);
    }

    return retVal;
}

QList<STRUCT_PANA> MotorDriver::getDriverProfileList(){
    QList<STRUCT_PANA> retVal;
    int size = sizeof(driveProfile) / sizeof(STRUCT_PANA);

    for(int i=0; i<size; i++){
        retVal.append(driveProfile[i]);
    }

    return retVal;
}

int MotorDriver::getSdoFlag(STRUCT_PANA stPana){
    unsigned int retVal = stPana.index << 16;

    retVal |= stPana.subIndex << 8;
    retVal |= dataTypeToFlag(stPana.dataType);

    return retVal;
}

bool MotorDriver::findByIndex(int index, int subIndex,
                    QList<STRUCT_PANA> input, STRUCT_PANA &output){
    bool retVal = false;

    foreach(STRUCT_PANA param, input){
        if((param.index == index) && (param.subIndex == subIndex)){
            output = param;
            return true;
        }
    }

    return retVal;
}

bool MotorDriver::findByIndex(QString indexStr, QList<STRUCT_PANA> input,
                                                        STRUCT_PANA &output){
    bool retVal = false;
    bool isInt;
    int index = indexStr.mid(0, 4).toInt(&isInt, 16);

    if(isInt){
        int subIndex = indexStr.mid(4, 2).toInt(&isInt, 16);

        if(isInt){
            retVal = findByIndex(index, subIndex, input, output);
        }
    }

    return retVal;
}

bool MotorDriver::findByIndex(int index, int subIndex, STRUCT_PANA *input,
                        int inputSize, STRUCT_PANA &output){
    bool retVal = false;

    for(int i=0; i<inputSize; i++){
        if((input[i].index == index) && (input[i].subIndex == subIndex)){
            output = input[i];
            return true;
        }
    }

    return retVal;
}

unsigned long MotorDriver::StringDataToULong(QString data, ENUM_DATATYPE type){
    unsigned long retVal;

    switch(type){
        case TYPE_I8:
            retVal = (unsigned long)((__int8_t)data.toShort());
            break;

        case TYPE_U8:
            retVal = (unsigned long)((__uint8_t)data.toUShort());
            break;

        case TYPE_I16:
            retVal = (unsigned long)data.toShort();
            break;

        case TYPE_U16:
            retVal = (unsigned long)data.toUShort();
            break;

        case TYPE_I32:
            retVal = (unsigned long)data.toInt();
            break;

        case TYPE_U32:
            retVal = (unsigned long)data.toUInt();
            break;

        default:
            retVal = data.toULong();
            break;
    }

    return retVal;
}

unsigned long MotorDriver::StringDataToULong(QString data, STRUCT_PANA stPana){
    return StringDataToULong(data, stPana.dataType);
}

QString MotorDriver::uLongDataToString(unsigned long data, ENUM_DATATYPE type){
    QString retVal;

    switch(type){
        case TYPE_I8:
            retVal = tr("%1").arg((__int8_t)data);
            break;

        case TYPE_U8:
            retVal = tr("%1").arg((__uint8_t)data);
            break;

        case TYPE_I16:
            retVal = tr("%1").arg((__int16_t)data);
            break;

        case TYPE_U16:
            retVal = tr("%1").arg((__uint16_t)data);
            break;

        case TYPE_I32:
            retVal = tr("%1").arg((__int32_t)data);
            break;

        case TYPE_U32:
            retVal = tr("%1").arg((__uint32_t)data);
            break;

        default:
            retVal = tr("%1").arg(data);
            break;
    }

    return retVal;
}

QString MotorDriver::uLongDataToString(unsigned long data, STRUCT_PANA stPana){
    return uLongDataToString(data, stPana.dataType);
}

