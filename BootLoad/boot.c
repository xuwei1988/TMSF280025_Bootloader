#include "boot.h"
#include "bootApp.h"

__interrupt void cpuTimer0ISR(void);


//Uint16 isBootLoadNeed(void)
//{
//    Uint16 *appFlagAdr = (Uint16 *)APP_FLAG_ADD;
//    if(*appFlagAdr == APP_FLAG){
//        //判断是否被应用程序置位
//        if(bootData.isNeed == REQURE_FLAG)
//              return BOOT_APP_REQ;
//         else
//             return 0;
////             return BOOT_APP_REQ;
//    }else {
//         return BOOT_NO_APP;
//    }
//}


Uint16 isBootLoadNeed(void)
{
    Uint16 *appFlagAdr = (Uint16 *)APP_FLAG_ADD;
    if(*appFlagAdr == APP_FLAG){
        //判断是否被应用程序置位
        if(CanaRegs.CAN_GLB_INT_EN.all)
              return BOOT_APP_REQ;
         else
             return 0;
//             return BOOT_APP_REQ;
    }else {
         return BOOT_NO_APP;
    }
}

void BootComplete(void){
    bootData.isNeed = 0x00000000;
}

#ifdef __cplusplus
#pragma CODE_SECTION(".TI.ramfunc");
#else
#pragma CODE_SECTION(eraseAppFlashSectors, ".TI.ramfunc");
#endif
void eraseAppFlashSectors(void){
    Fapi_StatusType oReturnCheck;
    Fapi_FlashStatusType  oFlashStatus;
    Fapi_FlashStatusWordType  oFlashStatusWord;

    Flash_initModule(FLASH0CTRL_BASE, FLASH0ECC_BASE, 4);
    oReturnCheck= Fapi_initializeAPI(F021_CPU0_BASE_ADDRESS,
                                          DEVICE_SYSCLK_FREQ/1000000U);
    if(oReturnCheck != Fapi_Status_Success)
    {
        error(oReturnCheck);
    }

    oReturnCheck = Fapi_setActiveFlashBank(Fapi_FlashBank0);
    if(oReturnCheck != Fapi_Status_Success)
    {
        error(oReturnCheck);
    }

    //erase sector 4 ~ 15
    Uint32 *dst = (Uint32 *)Bzero_Sector4_start;
    Uint8 i;
    for( i = 4; i < 15; i++) {
        oReturnCheck = Fapi_issueAsyncCommandWithAddress(Fapi_EraseSector, dst);
        while (Fapi_checkFsmForReady() != Fapi_Status_FsmReady){}
        if(oReturnCheck != Fapi_Status_Success)
        {
            error(oReturnCheck);
        }

        oFlashStatus = Fapi_getFsmStatus();
        if(oFlashStatus != 0){
            error(0);
        }

        oReturnCheck = Fapi_doBlankCheck(dst, Sector8KB_u32length, &oFlashStatusWord);

        if(oReturnCheck != Fapi_Status_Success)
        {
          error(oReturnCheck);
        }
        dst += Sector8KB_u32length;
    }
}

void DSP_initBasic(void) {
    //
    // Initialize device clock and peripherals
    //
    InitSysCtrl();

    //
    // Initialize GPIO
    //
    InitGpio();
    GPIO_SetupPinMux(31U, GPIO_MUX_CPU1, 0);
    GPIO_SetupPinOptions(31U, GPIO_OUTPUT, GPIO_PUSHPULL);

    //
    // Disable CPU interrupts
    //
    DINT;

    //
    // Initialize the PIE control registers to their default state.
    // The default state is all PIE interrupts disabled and flags
    // are cleared.
    //
    InitPieCtrl();

    //
    // Disable CPU interrupts and clear all CPU interrupt flags
    //
    IER = 0x0000;
    IFR = 0x0000;

    InitPieVectTable();

    EALLOW;
    PieVectTable.TIMER0_INT = &cpuTimer0ISR;
    EDIS;

    InitCpuTimers();
    ConfigCpuTimer(&CpuTimer0, 100, 20000);
    CpuTimer0Regs.TCR.all = 0x4000;

    IER |= M_INT1;
    PieCtrlRegs.PIEIER1.bit.INTx7 = 1;
    EINT;
    ERTM;
}





































/* Flash API调用错误入口函数 －－*/
#pragma CODE_SECTION(error, "ramfuncs");
void error(Uint16 Status){
    asm(" ESTOP0");
    asm(" SB 0, UNC");
}
