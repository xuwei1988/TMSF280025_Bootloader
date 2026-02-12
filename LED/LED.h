#ifndef LED_LED_H_
#define LED_LED_H_

#define GpioRedLed             7
#define mRedLedOnCtrl()        (GpioDataRegs.GPASET.bit.GPIO7 = 1)
#define mRedLedOffCtrl()       (GpioDataRegs.GPACLEAR.bit.GPIO7 = 1)
#define mRedLedToggleCtrl()    (GpioDataRegs.GPATOGGLE.bit.GPIO7 = 1)

#define GpioGreenLed           16
#define mGreenLedOnCtrl()      (GpioDataRegs.GPASET.bit.GPIO16 = 1)
#define mGreenLedOffCtrl()     (GpioDataRegs.GPACLEAR.bit.GPIO16 = 1)
#define mGreenLedToggleCtrl()  (GpioDataRegs.GPATOGGLE.bit.GPIO16 = 1)

#define GpioBlueLed          33
#define mBlueLedOnCtrl()     (GpioDataRegs.GPBSET.bit.GPIO33 = 1)
#define mBlueLedOffCtrl()    (GpioDataRegs.GPBCLEAR.bit.GPIO33 = 1)
#define mBlueLedToggleCtrl() (GpioDataRegs.GPBTOGGLE.bit.GPIO33 = 1)

typedef enum {
    LED_ON = 0,
    LED_OFF,
    LED_BLINK_1HZ,
    LED_BLINK_3HZ,
    LED_BLINK_5HZ,
    LED_BLINK_10HZ
}LED_ONOFF_TYPE;

extern void LEDinit(void);
extern void LEDCtrl(void);



#endif /* LED_LED_H_ */
