#include "boot.h"
#include "candsp.h"
#include "bootApp.h"
#include "LED.h"

__interrupt void cpuTimer0ISR(void);


void main(void)
{
    Uint8 reson;
    Uint8 dspState = 0;
    reson= isBootLoadNeed();
    frameNum = 0;

//    JumpToBoot();
    if(!reson){
        JumpToApp();
    }

    Device_init();
    Device_initGPIO();

    Interrupt_initModule();
    Interrupt_initVectorTable();

    EINT;
    ERTM;


    DSP_initBasic();
    BootApp_init();
    eraseAppFlashSectors();
    LEDinit();
    can_dspInit(0);

    if(reson == BOOT_NO_APP){
        dspState = BOOT_WAITTING;
        bootState = BOOT_SM_IDLE;
        BootApp_setDspState(dspState);
    }

    if(reson == BOOT_APP_REQ){
        dspState = BOOT_UPDATING;
        bootState = BOOT_SM_LOADING;
        BootApp_replay(0);
    }

    while(1){
        if(recvFlag == 1){
            recvFlag= 0;
            BootApp_recievePro((BootFrame *)receiveImfor.data);
        }
        BootApp_SM();
    }
}

__interrupt void cpuTimer0ISR(void)
{
    CpuTimer0.InterruptCount++;

    LEDCtrl();
    //
    // Acknowledge this interrupt to receive more interrupts from group 1
    //
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;
}

























