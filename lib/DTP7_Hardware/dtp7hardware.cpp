#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <sys/time.h>
#include <termios.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/input.h>
#include <QDebug>

#include "dtp7hardware.h"
#include "dtp7-etc.h"

Dtp7Hardware* Dtp7Hardware::instance = 0;

Dtp7Hardware::Dtp7Hardware(QObject* parent) : QObject(parent){
    setLedState(0xFFFF);
    setBuzzerOff();
    devKey = open(DEVICE_FILENAME2, (O_RDWR | O_NDELAY));
}

Dtp7Hardware* Dtp7Hardware::getInstance(){
    if(instance == 0){
        instance = new Dtp7Hardware();
    }

    return instance;
}

bool Dtp7Hardware::setLedState(int ledFlag){
    dtp7_etc_arg ctrlArgs;

    int device = open(DEVICE_FILENAME, (O_RDWR | O_NDELAY));

    if(device >= 0){
        flagLed = ledFlag;

        ctrlArgs.arg[0] = SET_LED_ONOFF;
        ctrlArgs.arg[1] = 0xFF & flagLed;
        ctrlArgs.arg[2] = 0xFF & (flagLed >> 8);

        ioctl(device, ETC_IOCTL_IO, &ctrlArgs);

        close(device);

        return true;
    }

    close(device);

    return false;
}

bool Dtp7Hardware::setBuzzerState(bool buzzerFlag){
    dtp7_etc_arg ctrlArgs;

    int device = open(DEVICE_FILENAME, (O_RDWR | O_NDELAY));

    if(device >= 0){
        flagBuzzer = buzzerFlag;

        ctrlArgs.arg[0] = SET_BUZZER;
        ctrlArgs.arg[1] = flagBuzzer ? 0x01 : 0x00;
        ctrlArgs.arg[2] = 0x00;

        ioctl(device, ETC_IOCTL_IO, &ctrlArgs);

        close(device);

        return true;
    }

    close(device);

    return false;
}

bool Dtp7Hardware::setLedOn(int ledFlag){
    return setLedState(flagLed & ~ledFlag);
}

bool Dtp7Hardware::setLedOff(int ledFlag){
    return setLedState(flagLed | ledFlag);
}

int Dtp7Hardware::getLedFlag(){
    return flagLed;
}

bool Dtp7Hardware::setBuzzerOn(){
    return setBuzzerState(true);
}

bool Dtp7Hardware::setBuzzerOff(){
    return setBuzzerState(false);
}

bool Dtp7Hardware::getBuzzerFlag(){
    return flagBuzzer;
}

ENUM_KEYPAD Dtp7Hardware::ckKeyPad(){
    ENUM_KEYPAD retVal = KEYPAD_NONE;

    if(devKey >= 0){
        int size = sizeof(struct input_event);
        struct input_event ie;

        read(devKey, &ie, size);

        if(ie.type == EV_KEY){
            switch(ie.code){
                case KEYPAD_UP:
                case KEYPAD_DOWN:
                case KEYPAD_LEFT:
                case KEYPAD_RIGHT:
                case KEYPAD_F6:
                case KEYPAD_F7:
                case KEYPAD_F8:
                case KEYPAD_A:
                case KEYPAD_B:
                case KEYPAD_C:
                case KEYPAD_D:
                case KEYPAD_E:
                case KEYPAD_F:
                case KEYPAD_G:
                case KEYPAD_H:
                case KEYPAD_I:
                case KEYPAD_J:
                case KEYPAD_K:
                case KEYPAD_L:
                    retVal = (ENUM_KEYPAD)ie.code;
                    break;

                default:
                    retVal = KEYPAD_UNKOWN;
            }                       

//            qDebug() << "ie.code : " << ie.code;
//            qDebug() << "retVal : " << retVal;

            emit keyEvent(retVal, (int)ie.value);
        }
    }

    return retVal;
}

