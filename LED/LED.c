#include "f28002x_device.h"
#include "f28002x_examples.h"
#include "LED.h"
#include "bootApp.h"

#define LED_1HZ_BY_20ms     50
#define LED_3HZ_BY_20ms     15
#define LED_5HZ_BY_20ms     10

uint16 SystemTime = 0;

enum
{
    eLED_R, //0 LED 0
    eLED_G, //1 LED 1
    eLED_B, //2 LED 2
//    eLED_D, //3 LED 3
    eLedEnd //4
};

const Uint16 uiLedPin[eLedEnd]={GpioRedLed,GpioGreenLed,GpioBlueLed};
Uint16 uiLedT[eLedEnd]={100,100,100};
Uint16 uiLedTon[eLedEnd]={100,100,100};
Uint16 uiTmsCnt[eLedEnd];


void ledLogic(Uint8 id, LED_ONOFF_TYPE on_off_type) {
    switch(on_off_type) {
        case LED_ON:        {uiLedT[id]=100;uiLedTon[id] = 100;}break;
        case LED_OFF:       {uiLedT[id]=100;uiLedTon[id] = 0;  }break;
        case LED_BLINK_1HZ: {uiLedT[id]=100;uiLedTon[id] = 50; }break;
        case LED_BLINK_3HZ: {uiLedT[id]=30;uiLedTon[id] = 15;  }break;
        case LED_BLINK_10HZ: {uiLedT[id]=10;uiLedTon[id] = 5;  }break;
        default:    break;
    }

    uiTmsCnt[id] = (SystemTime+0)%uiLedT[id];

    if(uiTmsCnt[id] < uiLedTon[id])
    {
        if(id==eLED_R)mRedLedOnCtrl();
        if(id==eLED_G)mGreenLedOnCtrl();
        if(id==eLED_B)mBlueLedOnCtrl();
//        if(id==eLED_D)mDugLedOnCtrl();
    }else
    {
        if(id==eLED_R)mRedLedOffCtrl();
        if(id==eLED_G)mGreenLedOffCtrl();
        if(id==eLED_B)mBlueLedOffCtrl();
//        if(id==eLED_D)mDugLedOffCtrl();
    }
}

void LEDinit(void) {
    GPIO_SetupPinMux(GpioBlueLed, GPIO_MUX_CPU1, 0);
    GPIO_SetupPinOptions(GpioBlueLed, GPIO_OUTPUT, GPIO_PUSHPULL);
    GPIO_WritePin(GpioBlueLed, 0);

    GPIO_SetupPinMux(GpioGreenLed, GPIO_MUX_CPU1, 0);
    GPIO_SetupPinOptions(GpioGreenLed, GPIO_OUTPUT, GPIO_PUSHPULL);
    GPIO_WritePin(GpioGreenLed, 0);

    GPIO_SetupPinMux(GpioRedLed, GPIO_MUX_CPU1, 0);
    GPIO_SetupPinOptions(GpioRedLed, GPIO_OUTPUT, GPIO_PUSHPULL);
    GPIO_WritePin(GpioRedLed, 0);
}

void LEDCtrl(void) {
    SystemTime++;

    //LED Logic
    if(bootState == BOOT_SM_IDLE){
        ledLogic(eLED_R, LED_BLINK_3HZ);
        ledLogic(eLED_G, LED_BLINK_3HZ);
        ledLogic(eLED_B, LED_BLINK_3HZ);
    }

    if(bootState == BOOT_SM_LOADING) {
        ledLogic(eLED_R, LED_BLINK_10HZ);
        ledLogic(eLED_G, LED_BLINK_10HZ);
        ledLogic(eLED_B, LED_BLINK_10HZ);
    }
}
























