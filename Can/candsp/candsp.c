#include"candsp.h"
#include"canmsgblock.h"
#include "device.h"


typedef struct{
    Uint16 type;
    Uint16 len;
    Uint16 data[100];
}BootFrame;

Uint8 recvFlag = 0;

/* 分配在堆中的内存，用于保存邮箱中待发送的数据 ----------------------------------------------------------*/
unsigned char txData[8];           //发送邮箱数据指针
unsigned char rxData[8];           //接受邮箱数据指针

Message msg;

Uint16 txMsgData[8];

/* 函数声明 --------------------------------------------------------------------------------------------*/
static void Can_dspHardwareInit(Pair *pair);

static Uint8 msgRx(volatile struct CAN_REGS *canRegTemp, Uint32 objID, Message *msg);
static Uint8 intStatusClr(volatile struct CAN_REGS *canRegTemp, Uint32 canIntSrc);
//static int Can_dspBasicRecv(Message *msg);
//static int Can_recieveInt(void);
__interrupt void CANIntJob(void);

void can_dspInit(Uint16 id) {
    Pair pair;

    /* 底层初始化 -----------------------------------------------------------------------------------*/
    /* step0: 全局变量清零*/
    Can_globalInit();

    /* step1: 消息链表初始化*/
    Can_poolInit(canbuffSto, sizeof(canbuffSto), sizeof(canbuffSto[0]));

    /* step2: 设备信息初始化*/
    Can_nodeInit(DEVICE_TYPE,  id, DEVICE_MASTERID, DEVICE_MASK);

    /* step3: 获取邮箱配置所需的掩码和过滤码*/
    pair = Can_driverFilterCalc(&canNode);
    /* step5: 硬件初始化*/
    Can_dspHardwareInit(&pair);
}

void Can_dspHardwareInit(Pair *pair){

//    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANRXA);
//    GPIO_setPinConfig(DEVICE_GPIO_CFG_CANTXA);

    GPIO_SetupPinMux(12, GPIO_MUX_CPU1, 13); //CANRXA
    GPIO_SetupPinOptions(12, GPIO_INPUT, GPIO_ASYNC);
    GPIO_SetupPinMux(13, GPIO_MUX_CPU1, 13); //CANTXA
    GPIO_SetupPinOptions(13, GPIO_OUTPUT, GPIO_PUSHPULL);

    CAN_initModule(CANA_BASE);

    CAN_setBitRate(CANA_BASE, DEVICE_SYSCLK_FREQ, 500000, 20);
//    CAN_setBitRate(CANA_BASE, DEVICE_SYSCLK_FREQ, 250000, 20);

    //
    // Enable interrupts on the CAN A peripheral.
    //
    CAN_enableInterrupt(CANA_BASE, CAN_INT_IE0 | CAN_INT_ERROR |
                        CAN_INT_STATUS);

//    Interrupt_initModule();
//    Interrupt_initVectorTable();
//
//    EINT;
//    ERTM;

    Interrupt_register(INT_CANA0,&CANIntJob);

    Interrupt_enable(INT_CANA0);
    CAN_enableGlobalInterrupt(CANA_BASE, CAN_GLOBAL_INT_CANINT0);

    //Initialize the transmit message object used for sending CAN messages.
    CAN_setupMessageObject(CANA_BASE, 1, 0x15555555,
                           CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_TX, 0,
                           CAN_MSG_OBJ_TX_INT_ENABLE, 2);
    CAN_setupMessageObject(CANA_BASE, 2, 0x15555555,
                               CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_RX, 0xFFFFFFFF,
                               CAN_MSG_OBJ_RX_INT_ENABLE|CAN_MSG_OBJ_USE_EXT_FILTER, 8);

    txMsgData[0] = 0x12;
    txMsgData[1] = 0x34;
    txMsgData[2] = 0x56;
    txMsgData[3] = 0x78;

    CAN_startModule(CANA_BASE);

    CAN_sendMessage(CANA_BASE, 1, 4, txMsgData);

}

Uint16 Can_post(SendImfor *sendImfor, void *pMsg){
    Uint16 r = 0;
    Uint16 isEmpty = sCHead ? 0 : 1;
    r = Can_push(sendImfor, pMsg);
    if(isEmpty){
        if(isMBoxEmpty == 0)
            return r;
        Can_dspSend();
    }
    return r;
}

Uint8 Can_dspSend(void) {
    Message msg;
    if(!Can_msgPop(&msg))
        return 0;


    CAN_setupMessageObject(CANA_BASE, 1, msg.cob_id.all,
                               CAN_MSG_FRAME_EXT, CAN_MSG_OBJ_TYPE_TX, 0,
                               CAN_MSG_OBJ_TX_INT_ENABLE, (msg.len<<1));
    txMsgData[0] = (msg.data[0]>>8);
    txMsgData[1] = (msg.data[0]);

    txMsgData[2] = (msg.data[1]>>8);
    txMsgData[3] = (msg.data[1]);

    txMsgData[4] = (msg.data[2]>>8);
    txMsgData[5] = (msg.data[2]);

    txMsgData[6] = (msg.data[3]>>8);
    txMsgData[7] = (msg.data[3]);

    CAN_sendMessage(CANA_BASE, 1, (msg.len<<1), txMsgData);

    isMBoxEmpty = 0;

    return 0;
}


__interrupt void CANIntJob(void){
    uint32_t status;

    status = CAN_getInterruptCause(CANA_BASE);
    if(status == CAN_INT_INT0ID_STATUS){
        status = CAN_getStatus(CANA_BASE);
    }
    if(status == 1) {
        isMBoxEmpty = 1;
        Can_dspSend();
        CAN_clearInterruptStatus(CANA_BASE, 1);
    }else if (status == 2){
//        CAN_readMessage(CANA_BASE, 2, rxMsgData);
//
//        CAN_clearInterruptStatus(CANA_BASE, 2);
        msgRx(&CanaRegs,2, &msg);
        if(Can_msgPro(&msg) == COMPLETE_MSG) {
            recvFlag = 1;
        }

        intStatusClr(&CanaRegs, 2);

    }
    CAN_clearGlobalInterruptStatus(CANA_BASE, CAN_GLOBAL_INT_CANINT0);

    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}

//static int Can_recieveInt(void){
//    Message msg;
//    Uint8 byteLen = 0;
//    Uint16 data[8];
//
//    byteLen =CanaRegs.CAN_IF2MCTL.bit.DLC;
//    data[0] = CanaRegs.CAN_IF2DATA.bit.Data_0;
//    data[1] = CanaRegs.CAN_IF2DATA.bit.Data_1;
//    data[2] = CanaRegs.CAN_IF2DATA.bit.Data_2;
//    data[3] = CanaRegs.CAN_IF2DATA.bit.Data_3;
//
//    data[4] = CanaRegs.CAN_IF2DATB.bit.Data_4;
//    data[5] = CanaRegs.CAN_IF2DATB.bit.Data_5;
//    data[6] = CanaRegs.CAN_IF2DATB.bit.Data_6;
//    data[7] = CanaRegs.CAN_IF2DATB.bit.Data_7;
//
//    msg.cob_id.all = CanaRegs.CAN_IF2ARB.bit.ID;
//    msg.len = (byteLen>>1);
//    msg.data[0] = (data[0]<<8) + data[1];
//    msg.data[0] = (data[2]<<8) + data[3];
//    msg.data[0] = (data[4]<<8) + data[5];
//    msg.data[0] = (data[6]<<8) + data[6];
//
////    return 0;
//    return Can_msgPro(&msg);
//}

static Uint8 msgRx(volatile struct CAN_REGS *canRegTemp, Uint32 objID, Message *msg)
{

    // Set the Message Data A, Data B, and control values to be read
    // on request for data from the message object.
    // Transfer the message object to the message object IF register.
    canRegTemp->CAN_IF1CMD.all = ((Uint32)CAN_IF1CMD_DATA_A | (Uint32)CAN_IF1CMD_DATA_B | (Uint32)CAN_IF1CMD_ARB |
                                  (Uint32)CAN_IF1CMD_CONTROL | (objID & CAN_IF1CMD_MSG_NUM_M));
    // Wait for busy bit to clear
    while((canRegTemp->CAN_IF1CMD.all & CAN_IF1CMD_BUSY) == CAN_IF1CMD_BUSY) {
        ;
    }

    // See if there is new data available.
    if((canRegTemp->CAN_IF1MCTL.all & CAN_IF1MCTL_NEWDAT) == CAN_IF1MCTL_NEWDAT) {
        msg->cob_id.all = canRegTemp->CAN_IF1ARB.bit.ID;
        msg->data[0] = ((canRegTemp->CAN_IF1DATA.bit.Data_0)<<8) + canRegTemp->CAN_IF1DATA.bit.Data_1;
        msg->data[1] = ((canRegTemp->CAN_IF1DATA.bit.Data_2)<<8) + canRegTemp->CAN_IF1DATA.bit.Data_3;
        msg->data[2] = ((canRegTemp->CAN_IF1DATB.bit.Data_4)<<8) + canRegTemp->CAN_IF1DATB.bit.Data_5;
        msg->data[3] = ((canRegTemp->CAN_IF1DATB.bit.Data_6)<<8) + canRegTemp->CAN_IF1DATB.bit.Data_7;
        msg->len = ((canRegTemp->CAN_IF1MCTL.bit.DLC)>>1);
        msg->rtr = canRegTemp->CAN_IF1ARB.bit.Xtd;
        // Now clear out the new data flag
        canRegTemp->CAN_IF1CMD.all = ((Uint32)CAN_IF1CMD_TXRQST | (objID & CAN_IF1CMD_MSG_NUM_M));
    }

    // Wait for busy bit to clear
    while((canRegTemp->CAN_IF1CMD.all & CAN_IF1CMD_BUSY) == CAN_IF1CMD_BUSY) {
         ;
    }

    return 1;
}

static Uint8 intStatusClr(volatile struct CAN_REGS *canRegTemp, Uint32 canIntSrc)
{

    // Wait to be sure that this interface is not busy.
    while((canRegTemp->CAN_IF1CMD.all & CAN_IF1CMD_BUSY) == CAN_IF1CMD_BUSY) {
        ;
    }

    // Only change the interrupt pending state by setting only the
    // CAN_IF1CMD_CLRINTPND bit.
    // Send the clear pending interrupt command to the CAN controller.
    canRegTemp->CAN_IF1CMD.all = ((Uint32)CAN_IF1CMD_CLRINTPND | (canIntSrc & CAN_IF1CMD_MSG_NUM_M));

    // Wait to be sure that this interface is not busy.
    while((canRegTemp->CAN_IF1CMD.all & CAN_IF1CMD_BUSY) == CAN_IF1CMD_BUSY) {
        ;
    }

    return 1;
}














