#include "bootApp.h"

/* 2024.02.25为AutoECC算法定制的buff环形缓存-------------------- */
typedef struct {
    Uint8 head;
    Uint8 rear;
    Uint8 totLen;
    Uint8 lftLen;
}BuffHelper;

BuffHelper bHelper;

#define BOOT_BUFF_LEN               30
Uint16 buff[BOOT_BUFF_LEN];

void Buff_init(void){
    bHelper.head = 0;
    bHelper.rear = 0;
    bHelper.totLen = BOOT_BUFF_LEN;
    bHelper.lftLen = BOOT_BUFF_LEN;
}

Uint8 Buff_input(Uint16 *pdata, Uint8 len){
    if(bHelper.lftLen < len)
        return 0;
    if(len == 0)
        return 1;
    if(BOOT_BUFF_LEN - bHelper.rear >= len){
        memcpy(&buff[bHelper.rear], pdata, len);
        bHelper.rear += len;
    }
    else{
        Uint8 fnum = BOOT_BUFF_LEN - bHelper.rear;
        memcpy(&buff[bHelper.rear], pdata, fnum);
        memcpy(buff, pdata + fnum, len - fnum);
        bHelper.rear = len - fnum;
    }
    bHelper.lftLen -= len;
    return 1;
}

Uint8 Buff_output(Uint16 *pdst, Uint8 len){
    if((bHelper.totLen - bHelper.lftLen) < len)
        return 0;
    if(BOOT_BUFF_LEN - bHelper.head >= len){
        memcpy(pdst, &buff[bHelper.head], len);
        bHelper.head += len;
    }else{
        Uint8 fnum = BOOT_BUFF_LEN - bHelper.head;
        memcpy(pdst, &buff[bHelper.head], fnum);
        memcpy(pdst + fnum, buff, len - fnum);
        bHelper.head = len - fnum;
    }
    bHelper.lftLen += len;
    return 1;
}

Uint8 Buff_left(void){
    return BOOT_BUFF_LEN - bHelper.lftLen;
}

/* End --------------------------------------------------------*/

Uint32 crc_table[256];
static void init_crc_table(void);
static Uint32 crc32(Uint32 crc, unsigned char *buffer, unsigned int size);

static void init_crc_table(void) {
    Uint32 c;
    Uint32 i, j;

    for (i = 0; i < 256; i++) {
        c = (Uint32)i;
        for (j = 0; j < 8; j++) {
            if (c & 1)
                c = 0xedb88320L ^ (c >> 1);
            else
                c = c >> 1;
        }
        crc_table[i] = c;
    }
}

static Uint32 crc32(Uint32 crc, unsigned char *buffer, unsigned int size) {
    unsigned int i;
    for (i = 0; i < size; i++) {
        crc = crc_table[(crc ^ buffer[i]) & 0xff] ^ (crc >> 8);
    }
    //return (crc ^ 0xffffffff);
    return (crc);
}

Uint8 bootState = 0;
#pragma DATA_SECTION(bootData, "GlobalData");
BootData bootData;

static DSPImfor     dspImfor;
static Uint8        isDspConnected = 0;
static Uint8        isDspRequired = 0;

static BurnImfor    burnImfor;

/* 2024.02.20 Flash 状态 */
//static FLASH_ST FlashStatus;
Fapi_StatusType  oReturnCheck;
Fapi_FlashStatusType  oFlashStatus;
Fapi_FlashStatusWordType  oFlashStatusWord;

static void Boot_DetectPro(BootFrame *bf);
static void Boot_RequirePro(BootFrame *bf);
static void Boot_DataPro(BootFrame *bf);
static void Boot_endPro(BootFrame *bf);

static Uint16 Boot_programFlash(Uint32 add, Uint16 *pdata, Uint16 len);
void Boot_FlashErr(Fapi_StatusType status);

void BootApp_init(void){
    isDspConnected = 0;
    isDspRequired = 0;
    bzero((Uint8 *)&burnImfor, sizeof(burnImfor));
    bzero((Uint8 *)&dspImfor, sizeof(dspImfor));

    Buff_init();

    init_crc_table();
}

Uint8 BootApp_setDspSeries(char *s){
    int i = 0;
    int len = sizeof(dspImfor.DSPSeries);
    while(*s){
        dspImfor.DSPSeries[i++] = *s++;
        if(i >= len - 1)
            return BOOTAPP_ERR;
    }
    dspImfor.DSPSeries[i] = '\0';
    return BOOTAPP_OK;
}

Uint8 BootApp_setDspTips(char *s){
    int i = 0;
    int len = sizeof(dspImfor.tips);
    while(*s){
        dspImfor.tips[i++] = *s++;
        if(i >= len - 1)
            return BOOTAPP_ERR;
    }
    dspImfor.tips[i] = '\0';
    return BOOTAPP_OK;
}

void BootApp_setDspVersion(Uint32 version){
    dspImfor.softVersion = version;
}

void BootApp_setDspFunction(Uint8 function){
    dspImfor.function = function;
}

void BootApp_setDspState(Uint8 isbusy){
    dspImfor.isBusy = isbusy;
}

void BootApp_handle(void){
    if(isDspConnected && isDspRequired){
        isDspConnected = 0;
        isDspRequired = 0;
        bootState = BOOT_SM_LOADING;
        BootApp_replay(0);
    }
}

void BootApp_SM(void){
    switch(bootState){
        case BOOT_SM_IDLE:{
            BootApp_handle();
            break;
        }
        case BOOT_SM_LOADING:{

            break;
        }
    }
}

void BootApp_recievePro(BootFrame *bf){
    switch(bf->type){
        case BOOT_MCU_DETECT:{
            Boot_DetectPro(bf);
            break;
        }
        case BOOT_MCU_REQUIRE:{
            Boot_RequirePro(bf);
            break;
        }
        case BOOT_MCU_DATA:{
            Boot_DataPro(bf);
            break;
        }
        case BOOT_MCU_END:{
            Boot_endPro(bf);
            break;
        }
        default:
            break;

    }
}

Uint16 BootApp_replay(Uint16 res){
    BootFrame bf;
    bf.type = BOOT_DSP_REPLY;
    bf.len = 1;
    bf.data[0] = res;
    SendImfor imfor;
    Can_CommandSendToMonitor(&imfor, 0, BOOTLOAD_PROTOCOL, (Uint32)(&bf.data[bf.len]) - (Uint32)(&bf));
    return Can_post(&imfor, &bf);

}

static void Boot_DetectPro(BootFrame *bf){
    BootFrame sf;
    SendImfor imfor;
    sf.type = BOOT_DSP_RECV;
    if(bf->data[0] == BOOT_DETECT_ALL){
        isDspConnected = 1;
        sf.len = sizeof(dspImfor);
        memcpy(sf.data, &dspImfor, sf.len);
    }
    if(bf->data[0] == BOOT_DETECT_STATE){
        sf.len = 1;
        sf.data[0] = dspImfor.isBusy;
    }

    Can_CommandSendToMonitor(&imfor, 0, BOOTLOAD_PROTOCOL, (Uint32)(&sf.data[sf.len]) - (Uint32)(&sf));
    Can_post(&imfor, &sf);
}

static void Boot_RequirePro(BootFrame *bf){
    isDspRequired = 1;
    /* 2019.09.23 为Qt版Bootload 加入的代码*/
    isDspConnected = 1;
}

Uint32 chksum = 0;
Uint32 chkres = 0xFFFFFFFF;
static Uint8 addZeroCnt = 0;
Uint32 frameNum = 0;
Uint8 isEnded = 0;
#pragma DATA_SECTION(frameNum, "GlobalData1");
static void Boot_DataPro(BootFrame *bf) {
    Uint16 *pdata;
    Uint16 len = 0;
    Uint16 res = 0;

    if(1) {
        frameNum++;
        /* 2017.10.20 crc32*/
        Uint8 crcBuff[24];
        Uint8 i = 0;

        if(frameNum == 1){
            for(i = 0; i < 2; i++){
                crcBuff[2*i] = (bf->data[i]>>8);
                crcBuff[2*i+1] = (bf->data[i] & 0x00FF);
            }
            chksum = (((Uint32)crcBuff[0])<<24) + (((Uint32)crcBuff[1])<<16) + (((Uint32)crcBuff[2])<<8) + crcBuff[3];
        }

        if(frameNum == 3) {
            for(i = 0; i < 12; i++){
                crcBuff[2*i] = (bf->data[i]>>8);
                crcBuff[2*i+1] = (bf->data[i] & 0x00FF);
            }
            chkres = crc32(chkres, (unsigned char *)crcBuff, 24);

            burnImfor.blkTotSize = bf->data[11];
            burnImfor.blkLeftSize = bf->data[11];
            len = 0;
        }

        if(frameNum == 4){
            for(i = 0; i < 2; i++){
                crcBuff[2*i] = (bf->data[i]>>8);
                crcBuff[2*i+1] = (bf->data[i] & 0x00FF);
            }
            chkres = crc32(chkres, (unsigned char *)crcBuff, 4);

            burnImfor.blkBeginAdd = bf->data[0];
            burnImfor.blkBeginAdd <<= 16;
            burnImfor.blkBeginAdd += bf->data[1];
            if(burnImfor.blkBeginAdd%4){
                res = 5;
                BootApp_replay(res);
                return;
            }
            burnImfor.blkCurrAdd = burnImfor.blkBeginAdd;
            pdata = &(bf->data[2]);
            if(burnImfor.blkLeftSize < bf->len - 2)
                len = burnImfor.blkLeftSize;
            else
                len = bf->len - 2;
        }

        if(frameNum > 4) {
            if(burnImfor.blkLeftSize == 0){
                burnImfor.blkTotSize = bf->data[0];
                burnImfor.blkLeftSize = bf->data[0];

                burnImfor.blkBeginAdd = bf->data[1];
                burnImfor.blkBeginAdd <<= 16;
                burnImfor.blkBeginAdd += bf->data[2];
                if(burnImfor.blkBeginAdd%4){
                    res = 5;
                    BootApp_replay(res);
                    return;
                }
                burnImfor.blkCurrAdd = burnImfor.blkBeginAdd;

                /*2017.10.20 */
                if(burnImfor.blkBeginAdd){
                    for(i = 0; i < 3; i++){
                        crcBuff[2*i] = (bf->data[i]>>8);
                        crcBuff[2*i+1] = (bf->data[i] & 0x00FF);
                    }
                    chkres = crc32(chkres, (unsigned char *)crcBuff, 6);

                }else{
                    if(addZeroCnt++ == 0){
                        crcBuff[0] = 0x00;
                        crcBuff[1] = 0x00;
                        chkres = crc32(chkres, (unsigned char *)crcBuff, 2);
                        if((chkres + chksum) != 0xFFFFFFFF){
                            addZeroCnt = 0;
                            res = 4;
                        }else {
                            isEnded = 1;
                        }
                    }
                }

                if(burnImfor.blkBeginAdd == APP_FLAG_ADD){
                       /* 2017.09.12 ---------------------------------------------------------------------------------------------*/
                       crcBuff[0] = 0xAA;
                       crcBuff[1] = 0xAA;
                       chkres = crc32(chkres, (unsigned char *)crcBuff, 2);
                       /* end ----------------------------------------------------------------------------------------------------*/

                       burnImfor.blkLeftSize = 0;
                       BootApp_replay(0);
                       return;
                   }



                pdata = &(bf->data[3]);
                if(burnImfor.blkLeftSize < bf->len - 3)
                    len = burnImfor.blkLeftSize;
                else
                    len = bf->len - 3;
            }else{
                pdata = &(bf->data[0]);
                if(burnImfor.blkLeftSize < bf->len)
                    len = burnImfor.blkLeftSize;
                else
                    len = bf->len;
            }
        }
        burnImfor.blkLeftSize -= len;
        if(len > 0){
            /* 2017.10.20 */
            for(i = 0; i < len; i++){
                crcBuff[2*i] = (pdata[i]>>8);
                crcBuff[2*i+1] = (pdata[i] & 0x00FF);
            }
            chkres = crc32(chkres, (unsigned char *)crcBuff, len*2);

            Uint16 move = 0;
            if(Buff_input(pdata,len)){
                Uint16 data[4];
                Uint32 add = burnImfor.blkCurrAdd;
                while(Buff_left() >= 4){
                    Buff_output(data, 4);
                    res = Boot_programFlash(add, data, 4);
                    add += 4;
                    move += 4;
                }
                if((burnImfor.blkLeftSize == 0) && Buff_left()){
                    data[0] = 0xFFFF;
                    data[1] = 0xFFFF;
                    data[2] = 0xFFFF;
                    data[3] = 0xFFFF;
                    move += Buff_left();
                    Buff_output(data, Buff_left());
                    res = Boot_programFlash(add, data, 4);
                                }
            }else {
                res = 5;
            }

            if(burnImfor.blkLeftSize){
                burnImfor.blkCurrAdd += move;
            }
        }
    }
    if(res){
        Uint16 a = 0;
        a++;

    }

    BootApp_replay(res);
}



//static void Boot_endPro(BootFrame *bf){
//    frameNum = 0;
//    bootData.isNeed = 0x00000000;
//    addZeroCnt = 0;
//    Uint16 data[2] = {0xAAAA};
//    Uint16 res = 0;
//
//    INT_LOCK();
////    res = Flash_Program((Uint16 *)APP_FLAG_ADD, data, 1, &FlashStatus);
//    INT_UNLOCK();
//
//    INT_LOCK();
////    res = Flash_Verify((Uint16 *)APP_FLAG_ADD, data, 1, &FlashStatus);
//    INT_UNLOCK();
//
//    if(res)
//        BootApp_replay(res);
//
//
//    JumpToApp();
//}


static void Boot_endPro(BootFrame *bf){
    frameNum = 0;
    bootData.isNeed = 0x00000000;
    addZeroCnt = 0;
    Uint16 data[4];
    Uint16 res = 0;

    data[0] = APP_FLAG;
    data[1] = 0xFFFF;
    data[2] = 0xFFFF;
    data[3] = 0xFFFF;
    if(isEnded)
        res = Boot_programFlash(APP_FLAG_ADD, data, 4);
    else
        res = 4;

    if(res)
        BootApp_replay(res);

    BootComplete();
    JumpToApp();
}



#ifdef __cplusplus
#pragma CODE_SECTION(".TI.ramfunc");
#else
#pragma CODE_SECTION(Boot_programFlash, ".TI.ramfunc");
#endif
Uint16 Boot_programFlash(Uint32 add, Uint16 *pdata, Uint16 len)
{
    Fapi_StatusType  oReturnCheck;
    volatile Fapi_FlashStatusType  oFlashStatus;
    Uint16 res = 0;

    oReturnCheck = Fapi_issueProgrammingCommand((uint32 *)add,(uint16 *)pdata,
                                                    (uint16)len,0,0,
                                                    Fapi_AutoEccGeneration);

    while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy);

    if(oReturnCheck != Fapi_Status_Success)
    {
      res = oReturnCheck;         //杩欓噷浼犻�掔粰涓婁綅鏈猴紝灏嗚瑙ｆ瀽涓烘暟鎹紶杈撻敊璇�
    }
    oFlashStatus = Fapi_getFsmStatus();

    return res;

}


void Boot_FlashErr(Fapi_StatusType status)
{
    //
    //  Error code will be in the status parameter
    //
    __asm("    ESTOP0");
}













