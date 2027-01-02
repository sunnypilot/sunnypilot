/*
*****************************************************************************
**
**  File        : stm32f4_flash.ld
**
**  Abstract    : Linker script for STM32F407VG Device with
**                1024KByte FLASH, 192KByte RAM
**
**                Set heap size, stack size and stack location according
**                to application requirements.
**
**                Set memory bank area and size if external memory is used.
**
**  Target      : STMicroelectronics STM32
**
**  Environment : Atollic TrueSTUDIO(R)
**
**  Distribution: The file is distributed "as is," without any warranty
**                of any kind.
**
**  (c)Copyright Atollic AB.
**  You may use this file as-is or modify it according to the needs of your
**  project. Distribution of this file (unmodified or modified) is not
**  permitted. Atollic AB permit registered Atollic TrueSTUDIO(R) users the
**  rights to distribute the assembled, compiled & linked contents of this
**  file as part of an application binary file, provided that it is built
**  using the Atollic TrueSTUDIO(R) toolchain.
**
*****************************************************************************
*/

/* Entry Point */
ENTRY(Reset_Handler)

/* shared with the installed bootstub, can't move. RAM ends below it, RAM_HI starts above it */
enter_bootloader_mode = 0x2001FFFC;
/* above every stack of the installed bootstub, which runs between a fault and the next boot */
fault_cookie = 0x2004FFFC;
fault_cfsr = 0x2004FFF8;
fault_addr = 0x2004FFF4;
fault_pc = 0x2004FFF0;
self_test_cookie = 0x2004FFEC;
_estack = 0x2004FFE0;
app_start = 0x08004000; /* Reserve Sector 0(16K) for bootloader */

/* Generate a link error if the stack doesn't fit into RAM */
_Min_Stack_Size = 0x2000;

/* all of SRAM1 and SRAM2 at boot, at runtime without the cookies and the test's own backup */
ram_boot_test_start = 0x20000000;
ram_boot_test_end = 0x20050000;
ram_start = ORIGIN(RAM);
ram_end = ORIGIN(RAM) + LENGTH(RAM);
ram_hi_end = _estack;

/* Specify the memory areas */
MEMORY
{
  FLASH (rx)      : ORIGIN = 0x08000000, LENGTH = 1024K
  RAM (xrw)       : ORIGIN = 0x20000000, LENGTH = 128K - 4
  RAM_HI (xrw)    : ORIGIN = 0x20020000, LENGTH = 192K - 32
}

/* Define output sections */
SECTIONS
{
  /* The startup code goes first into FLASH */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector)) /* Startup code */
    . = ALIGN(4);
  } >FLASH

  /* The program code and other data goes into FLASH */
  .text :
  {
    . = ALIGN(4);
    *(.text)           /* .text sections (code) */
    *(.text*)          /* .text* sections (code) */
    *(.rodata)         /* .rodata sections (constants, strings, etc.) */
    *(.rodata*)        /* .rodata* sections (constants, strings, etc.) */
    *(.glue_7)         /* glue arm to thumb code */
    *(.glue_7t)        /* glue thumb to arm code */
	*(.eh_frame)

    KEEP (*(.init))
    KEEP (*(.fini))

    . = ALIGN(4);
    _etext = .;        /* define a global symbols at end of code */
    _exit = .;
  } >FLASH


   .ARM.extab   : { *(.ARM.extab* .gnu.linkonce.armextab.*) } >FLASH
    .ARM : {
    __exidx_start = .;
      *(.ARM.exidx*)
      __exidx_end = .;
    } >FLASH

  .preinit_array     :
  {
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array*))
    PROVIDE_HIDDEN (__preinit_array_end = .);
  } >FLASH
  .init_array :
  {
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT(.init_array.*)))
    KEEP (*(.init_array*))
    PROVIDE_HIDDEN (__init_array_end = .);
  } >FLASH
  .fini_array :
  {
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(.fini_array*))
    KEEP (*(SORT(.fini_array.*)))
    PROVIDE_HIDDEN (__fini_array_end = .);
  } >FLASH

  /* used by the startup to initialize data */
  _sidata = LOADADDR(.data);

  /* Initialized data sections goes into RAM, load LMA copy after code */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;        /* create a global symbol at data start */

    /* safety state, one MPU region, see board/stm32h7/llmpu.h */
    . = ALIGN(2048);
    safety_start = .;
    *(.data.safety_a .bss.safety_a)
    *(.data.safety_b .bss.safety_b)
    *(.data.current_copy .bss.current_copy)
    *(.data.safety_redundancy_fault .bss.safety_redundancy_fault)
    ASSERT((. - safety_start) <= 2048, "safety state doesn't fit its MPU region");
    . = ALIGN(2048);

    *(.data)           /* .data sections */
    *(.data*)          /* .data* sections */

    . = ALIGN(4);
    _edata = .;        /* define a global symbol at data end */
  } >RAM AT> FLASH

  /* Uninitialized data section */
  . = ALIGN(4);
  .bss :
  {
    /* This is used by the startup in order to initialize the .bss secion */
    _sbss = .;         /* define a global symbol at bss start */
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)

    . = ALIGN(4);
    _ebss = .;         /* define a global symbol at bss end */
    __bss_end__ = _ebss;
  } >RAM

  /* same section names as on H7 */
  .sram12 (NOLOAD) :
  {
    . = ALIGN(4);
    *(.sram12*)
    . = ALIGN(4);
    ram_hi_start = .;
  } >RAM_HI

  .can_queues (NOLOAD) :
  {
    . = ALIGN(4);
    *(.axisram*)
    *(.itcmram*)
  } >RAM_HI

  ._stack (NOLOAD) :
  {
    . = ALIGN(512);
    stack_guard = .;
    . = . + 512;
    stack_guard_end = .;
    . = . + _Min_Stack_Size;
  } >RAM_HI

  ASSERT(DEFINED(safety_a) ? (safety_a >= safety_start && safety_a < (safety_start + 2048)) : !DEFINED(safety_tx_hook), "safety_a not in the MPU region")
  ASSERT(DEFINED(safety_b) ? (safety_b >= safety_start && safety_b < (safety_start + 2048)) : !DEFINED(safety_tx_hook), "safety_b not in the MPU region")
  ASSERT(DEFINED(current_copy) ? (current_copy >= safety_start && current_copy < (safety_start + 2048)) : !DEFINED(safety_tx_hook), "current_copy not in the MPU region")
  ASSERT(DEFINED(safety_redundancy_fault) ? (safety_redundancy_fault >= safety_start && safety_redundancy_fault < (safety_start + 2048)) : !DEFINED(safety_tx_hook), "safety_redundancy_fault not in the MPU region")

  .ARM.attributes 0 : { *(.ARM.attributes) }
}
