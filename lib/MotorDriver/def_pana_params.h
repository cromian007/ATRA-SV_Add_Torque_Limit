#ifndef DEFPANAPARAMS
#define DEFPANAPARAMS

#define DEF_UNIT_TYPE_SIZE  (4 * 4)
#define DEF_UNIT_TYPE       0x0FFF
#define DEF_UNIT_NUM_SIZE   (4 * 1)
#define DEF_UNIT_NUM        (0xF << DEF_UNIT_TYPE_SIZE)
#define DEF_UNIT_SIZE       (DEF_UNIT_TYPE_SIZE + DEF_UNIT_NUM_SIZE)

#define DEF_PROBE_EN        0x01
#define DEF_PROBE_CONTINUE  0x02
#define DEF_PROBE_INPUT     0x04
#define DEF_PROBE_POSITIVE  0x10
#define DEF_PROBE_NEGATIVE  0x20
#define DEF_PROBE_GAB       8

#define DEF_PROBE_ISEN          0x1
#define DEF_PROBE_ISPOS_STORED  0x2
#define DEF_PROBE_ISNEG_STORED  0x4

enum ENUM_UNIT{
    UNIT_NONE =         0x0000,
    UNIT_PERSENT =      0x0001,
    UNIT_PULSE =        0x0002,
    UNIT_COMMAND =      0x0004,
    UNIT_S =            0x0008,
    UNIT_MS =           0x0010,
    UNIT_HZ =           0x0020,
    UNIT_R =            0x0040,
    UNIT_MIN =          0x0080,
    UNIT_1000R_MIN =    0x0100,
    UNIT_ROTATION =     0x0200,
    UNIT_TIME =         0x0400,
    UNIT_MA =           0x0800,
    UNIT_MNM =          0x1000,
    UNIT_MV =           0x2000,
    UNIT_S2 =           0x4000,
    UNIT_S3 =           0x8000,

    UNIT_1 =        (0x1 << DEF_UNIT_TYPE_SIZE),
    UNIT_01 =       (0x2 << DEF_UNIT_TYPE_SIZE),
    UNIT_001 =      (0x4 << DEF_UNIT_TYPE_SIZE),
    UNIT_100 =      (0x8 << DEF_UNIT_TYPE_SIZE),

    UNIT_01PER =            UNIT_01 | UNIT_PERSENT,
    UNIT_01_S =             UNIT_01 | (UNIT_S << DEF_UNIT_SIZE),
    UNIT_1MS =              UNIT_1 | UNIT_MS,
    UNIT_01MS =             UNIT_01 | UNIT_MS,
    UNIT_001MS =            UNIT_001 | UNIT_MS,
    UNIT_100MS =            UNIT_100 | UNIT_MS,
    UNIT_01HZ =             UNIT_01 | UNIT_HZ,
    UNIT_PULSE_R =          UNIT_PULSE | (UNIT_R << DEF_UNIT_SIZE),
    UNIT_1MS_1000R_MIN =    UNIT_1MS | (UNIT_1000R_MIN << DEF_UNIT_SIZE),
    UNIT_R_MIN =            UNIT_R | (UNIT_MIN << DEF_UNIT_SIZE),
    UNIT_01ROTATION =       UNIT_01 | UNIT_ROTATION,
    UNIT_01PER_1000R_MIN =  UNIT_01PER | (UNIT_1000R_MIN << DEF_UNIT_SIZE),
    UNIT_COMMAND_S =        UNIT_COMMAND | (UNIT_S << DEF_UNIT_SIZE),
    UNIT_COMMAND_S2 =       UNIT_COMMAND | (UNIT_S2 << DEF_UNIT_SIZE),
    UNIT_COMMAND_S3 =       UNIT_COMMAND | (UNIT_S3 << DEF_UNIT_SIZE),
    UNIT_01PER_S =          UNIT_01PER | (UNIT_S << DEF_UNIT_SIZE)
};

enum ENUM_DATATYPE{
    TYPE_I8,    TYPE_U8,    TYPE_I16,    TYPE_U16,    TYPE_I32,     TYPE_U32
};

enum ENUM_ACCESS{
    ACCESS_NONE =   0,
    ACCESS_RO =     0x1,
    ACCESS_WO =     0x2,
    ACCESS_RW =     ACCESS_RO | ACCESS_WO
};

struct STRUCT_PANA{
    /**
     * @brief index : Index of parameter
     */
    int index;
    /**
     * @brief subIndex : Sub index of parameter
     */
    int subIndex;
    /**
     * @brief name : Name of parameter
     */
    char name[100];
    /**
     * @brief unit : Unit of parameter
     */
    ENUM_UNIT unit;
    /**
     * @brief lRange : Lower range(limit) of parameter
     */
    long long lRange;
    /**
     * @brief uRange : Upper range(limit) of parameter
     */
    long long uRange;
    /**
     * @brief dataType : Data type of parameter
     */
    ENUM_DATATYPE dataType;
    /**
     * @brief access : Data access of parameter
     */
    ENUM_ACCESS access;
};


#endif // DEFPANAPARAMS

