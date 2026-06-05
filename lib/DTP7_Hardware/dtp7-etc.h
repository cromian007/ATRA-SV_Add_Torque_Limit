
#ifndef _DTP7_BASE_ETC_H_
#define _DTP7_BASE_ETC_H_

typedef struct
{
    unsigned char arg[3];
} __attribute__((packed)) dtp7_etc_arg;
 
#define DTP7_BASE_ETC_DEV    0xDC
 
#define ETC_IOCTL_IO    _IOWR(DTP7_BASE_ETC_DEV,0,dtp7_etc_arg)
 
#define SET_LED_ONOFF                 1
#define GET_LED_ONOFF                 2
#define SET_BUZZER                    4

#define DTP7_ETC_DEV	0xDC

#endif

