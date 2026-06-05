#ifndef DTP7HARDWARE_H
#define DTP7HARDWARE_H

#include <QObject>
#include <QWidget>

#define DEVICE_FILENAME     "/dev/dtp7-etc"
#define DEVICE_FILENAME2    "/dev/input/event0"

#define DEF_LED_RR_RED          0x0001
#define DEF_LED_RR_BLUE         0x0002
#define DEF_LED_RM_RED          0x0004
#define DEF_LED_RM_BLUE         0x0008
#define DEF_LED_RL_RED          0x0010
#define DEF_LED_RL_BLUE         0x0020
#define DEF_LED_LU_RED          0x0100
#define DEF_LED_LU_BLUE         0x0200
#define DEF_LED_LM_RED          0x0400
#define DEF_LED_LM_BLUE         0x0800
#define DEF_LED_LL_RED          0x1000
#define DEF_LED_LL_BLUE         0x2000

enum ENUM_KEYPAD{
    KEYPAD_NONE = 0,
    KEYPAD_UP =	103,
    KEYPAD_DOWN	= 108,
    KEYPAD_LEFT = 105,
    KEYPAD_RIGHT = 106,
    KEYPAD_F6 = 64,
    KEYPAD_F7 = 65,
    KEYPAD_F8 = 66,
    KEYPAD_A = 30,
    KEYPAD_B = 48,
    KEYPAD_C = 46,
    KEYPAD_D = 32,
    KEYPAD_E = 18,
    KEYPAD_F = 33,
    KEYPAD_G = 34,
    KEYPAD_H = 35,
    KEYPAD_I = 23,
    KEYPAD_J = 36,
    KEYPAD_K = 37,
    KEYPAD_L = 38,
    KEYPAD_UNKOWN
};

class Dtp7Hardware : public QObject{
    Q_OBJECT

private:
    static Dtp7Hardware* instance;
    int flagLed;
    bool flagBuzzer;
    int devKey;

private:
    Dtp7Hardware(QObject *parent = 0);
    bool setLedState(int ledFlag);
    bool setBuzzerState(bool buzzerFlag);

public:
    static Dtp7Hardware* getInstance();
    bool setLedOn(int ledFlag);
    bool setLedOff(int ledFlag);
    int getLedFlag();
    bool setBuzzerOn();
    bool setBuzzerOff();
    bool getBuzzerFlag();
    ENUM_KEYPAD ckKeyPad();

signals:
    void keyEvent(const ENUM_KEYPAD &key, const int &mode);
};

#endif // DTP7HARDWARE_H
