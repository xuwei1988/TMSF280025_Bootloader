#ifndef CAN_CANDSP_CANDSP_H_
#define CAN_CANDSP_CANDSP_H_

#include "canport.h"
#include "candriver.h"

#include "F28x_Project.h"
#include <stdint.h>
#include <stdbool.h>
#include "hw_types.h"
#include "hw_memmap.h"
#include "hw_can.h"
#include "can.h"

#define FRAME_CORRECT           0
#define FRAME_ERROR             1

extern Uint8 recvFlag;

void can_dspInit(Uint16 id);
Uint8 Can_dspSend(void);
Uint16 Can_post(SendImfor *sendImfor, void *pMsg);

#endif /* CAN_CANDSP_CANDSP_H_ */
