#ifndef BOOTLOAD_FLASH_APP_H_
#define BOOTLOAD_FLASH_APP_H_

// Bank0 Sector start addresses
#define FlashStartAddress           0x80000U
#define Bzero_Sector0_start         0x80000U
#define Bzero_Sector1_start         0x81000U
#define Bzero_Sector2_start         0x82000U
#define Bzero_Sector3_start         0x83000U
#define Bzero_Sector4_start         0x84000U
#define Bzero_Sector5_start         0x85000U
#define Bzero_Sector6_start         0x86000U
#define Bzero_Sector7_start         0x87000U
#define Bzero_Sector8_start         0x88000U
#define Bzero_Sector9_start         0x89000U
#define Bzero_Sector10_start        0x8A000U
#define Bzero_Sector11_start        0x8B000U
#define Bzero_Sector12_start        0x8C000U
#define Bzero_Sector13_start        0x8D000U
#define Bzero_Sector14_start        0x8E000U
#define Bzero_Sector15_start        0x8F000U
#define FlashEndAddress             0x8FFFFU

//Sector length in number of 16bits
#define Sector8KB_u16length   0x1000U

//Sector length in number of 32bits
#define Sector8KB_u32length   0x800U

#endif /* BOOTLOAD_FLASH_APP_H_ */
