#ifndef BOOTLOAD_BOOTAPP_H_
#define BOOTLOAD_BOOTAPP_H_

#include "basic.h"
#include "boot.h"
#include "candriver.h"
#include "candsp.h"

/* BootLoad 通信类型 */
#define BOOT_SCI                        0x01
#define BOOT_CAN                        0x02
#define BOOT_SPI                        0x03
#define BOOT_INTERNET                   0x04

/* BootLoad类型选择 */
#define BOOT_MODE                       BOOT_CAN

#if(BOOT_MODE == BOOT_CAN)
//#include"candsp.h"
#include"canmsgblock.h"
#endif

#define BOOTAPP_ERR                     1
#define BOOTAPP_OK                      0

#define BOOTAPP_DSPFUNCTION_MASTER      0
#define BOOTAPP_DSPFUNCTION_INV         1
#define BOOTAPP_DSPFUNCTION_REC         2

#define BOOT_WORKING                    0
#define BOOT_FREE                       1
#define BOOT_WAITTING                   2
#define BOOT_UPDATING                   3

#define BOOT_SM_IDLE                    0x00
#define BOOT_SM_LOADING                 0x01

#define BOOT_NO_APP                     0x01
#define BOOT_APP_REQ                    0x02

/* BootLoad协议代码 */
#define BOOTLOAD_PROTOCOL               0x09

#define BOOT_MCU_REQUIRE                1                           //MCU -> DSP 閿涘牐顕Ч渚盨P閸楀洨楠囬敍锟�
#define BOOT_MCU_DATA                   2                           //MCU -> DSP 閿涘湣CU娴肩娀锟界紒姗燬P閻ㄥ嫮婀″锝嗘殶閹诡噯绱�
#define BOOT_DSP_REPLY                  3                           //DSP -> MCU 閿涘湒SP鐎佃甯撮弨璺哄煂BOOT_MCU_DATA閻ㄥ嫬绨茬粵鏃撶礆
#define BOOT_MCU_END                    4                           //MCU -> DSP 閿涘湣CU闁氨鐓SP閺佺増宓侀崣鎴︼拷鐎瑰本鐦敍锟�
#define BOOT_DSP_RECV                   5                           //DSP -> MCU 閿涘湒SP闁氨鐓CU瀹歌尙绮￠幒銉︽暪閸掔檱OOT_MCU_DETECT 濞戝牊浼呴敍锟�
#define BOOT_MCU_DETECT                 6

#define BOOT_REPLY_OK                   0                           //MCU娴肩娀锟界紒姗燬P閻ㄥ嫮婀″锝嗘殶閹诡喛顫﹀锝呯埗婢跺嫮鎮�
#define BOOT_REPLY_DATAERR              1

#define BOOT_DETECT_ALL                 1                           //鐠囬攱鐪癉SP閻ㄥ嫭澧嶉張澶嬫殶閹癸拷閿涘牆婀＃鏍偧鏉╃偞甯存稉顓濆▏閻㈩煉绱�
#define BOOT_DETECT_STATE               2

/* BootLoad  程序跳转地址及条件 */
#define BOOT_NEED_FLAG                  0x55555555
#define JumpToBoot()                    asm(" LB #0x080000")
#define JumpToApp()                     asm(" LB #0x084000")


typedef struct{
    Uint32 isNeed;
}BootData;

typedef struct{
    Uint16 type;
    Uint16 len;
    Uint16 data[100];
}BootFrame;

typedef struct{
    char DSPSeries[12];
    char tips[25];
    Uint32 softVersion;
    Uint8 function;
    Uint8 isBusy;
}DSPImfor;

typedef struct{
    Uint32 blkBeginAdd;
    Uint32 blkCurrAdd;
    Uint32 blkTotSize;
    Uint32 blkLeftSize;
    Uint32 blkLineNume;
}BurnImfor;

/* BootApp 接口函数 */
void BootApp_init(void);
void BootApp_handle(void);
void BootApp_SM(void);
void BootApp_recievePro(BootFrame *bf);
Uint16 BootApp_replay(Uint16 res);

Uint8 BootApp_setDspSeries(char *s);
Uint8 BootApp_setDspTips(char *s);
void BootApp_setDspVersion(Uint32 version);
void BootApp_setDspFunction(Uint8 function);
void BootApp_setDspState(Uint8 isbusy);


extern BootData bootData;
extern Uint8 bootState;

extern Uint32 frameNum;

#endif /* BOOTLOAD_BOOTAPP_H_ */
