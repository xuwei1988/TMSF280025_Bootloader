MEMORY
{
 PAGE 0:    /* Program Memory */

   BOOT_RSVD		: origin = 0x00000002, length = 0x00000126
   RAMM0           	: origin = 0x00000128, length = 0x000002D8

   RAMGS0           : origin = 0x0000C000, length = 0x000007F8
//   RAMGS1           : origin = 0x0000C7F8, length = 0x00000008
// RAMGS0_RSVD      : origin = 0x0000C7F8, length = 0x00000008 /* Reserve and do not use for code as per the errata advisory "Memory: Prefetching Beyond Valid Memory" */

   BOOTROM          : origin = 0x003F0000, length = 0x00008000
   BOOTROM_EXT      : origin = 0x003F8000, length = 0x00007FC0
   RESET            : origin = 0x003FFFC0, length = 0x00000002

   BEGIN             : origin = 0x080000, length = 0x000002
   FLASH_BANK0_0_3   : origin = 0x080002, length = 0x003FFE	/* on-chip Flash */
   FLASH_BANK0_4_15  : origin = 0x084000, length = 0x00BFF0	/* on-chip Flash */
// FLASH_BANK0_SEC15_RSVD     : origin = 0x08FFF0, length = 0x000010  /* Reserve and do not use for code as per the errata advisory "Memory: Prefetching Beyond Valid Memory" */

 PAGE 1:    /* Data Memory */
//    RAMM1            : origin = 0x00000400, length = 0x000003F8
//    RAMM1            : origin = 0x00000400, length = 0x000003F8     /* on-chip RAM block M1 */
    RAMM1            : origin = 0x00000400, length = 0x00000300
    RAMM2_1       	 : origin = 0x00000700, length = 0x00000020
    RAMM2_2       	 : origin = 0x00000720, length = 0x00000020     /* on-chip RAM block M1 */
    RAMLS4567        : origin = 0x0000A000, length = 0x00001FF8

    RAMLS8           : origin = 0x0000C7F0, length = 0x00000008
}


SECTIONS
{
   codestart        : > BEGIN, ALIGN(8)
   .reset           : > RESET,                  TYPE = DSECT /* not used, */

   .text            : >> FLASH_BANK0_0_3,   ALIGN(8)
   .cinit           : > FLASH_BANK0_0_3,  ALIGN(8)
   .switch          : > FLASH_BANK0_0_3,  ALIGN(8)
   .init_array      : > FLASH_BANK0_0_3,  ALIGN(8)
   .const           : > FLASH_BANK0_0_3,  ALIGN(8)
   .econst          : > FLASH_BANK0_0_3,  ALIGN(8)

      /* Global Data Sections */
   GlobalData		  : > RAMLS8, ALIGN(8)
   GlobalData1		  : > RAMM0,ALIGN(8)

   .bss:cio         : > RAMGS0
   .stack           : > RAMM1

   .ebss            : > RAMLS4567
   .bss             : > RAMLS4567
   .bss:output      : > RAMLS4567
   .data            : > RAMLS4567
   .sysmem          : > RAMLS4567

    /*  Allocate IQ math areas: */
   IQmath           : > RAMLS4567
   IQmathTables     : > RAMLS4567

  .TI.ramfunc      : LOAD = FLASH_BANK0_0_3,
                  RUN = RAMGS0,
                  LOAD_START(RamfuncsLoadStart),
                  LOAD_SIZE(RamfuncsLoadSize),
                  LOAD_END(RamfuncsLoadEnd),
                  RUN_START(RamfuncsRunStart),
                  RUN_SIZE(RamfuncsRunSize),
                  RUN_END(RamfuncsRunEnd),
                  ALIGN(8)

	DataBufferSection : > RAMGS0, ALIGN(8)
}

/*
//===========================================================================
// End of file.
//===========================================================================
*/
