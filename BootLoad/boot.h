#ifndef BOOTLOAD_BOOT_H_
#define BOOTLOAD_BOOT_H_

#define CANBoot         0x1
#define SCIBoot         0x2

#define BOOT_MOD        CANBoot
#define APP_FLAG_ADD    0x084008
#define APP_FLAG        0xAAAA
#define REQURE_FLAG     0x55555555

#define JumpToApp()     asm(" LB #0x084000")


#include"f28002x_Device.h"
#include "f28x_project.h"
#include "driverlib.h"

/* 2024.02.20 For 280025 */
#include "device.h"
#include "F021_F28002x_C28x.h"
#include "flash_app.h"

#ifndef DSP28_DATA_TYPES
#define DSP28_DATA_TYPES
typedef unsigned char   Uint8;
typedef int             int16;
typedef long            int32;
typedef unsigned int    Uint16;
typedef unsigned long   Uint32;
typedef float           float32;
typedef long double     float64;
#endif


extern Uint16 isBootLoadNeed(void);
extern void BootComplete(void);
extern void eraseAppFlashSectors(void);
extern void DSP_initBasic(void);


extern void error(Uint16 Status);

#endif /* BOOTLOAD_BOOT_H_ */
