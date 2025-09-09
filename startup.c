#include "cm4.h"
#include <stdint.h>

#define RESERVED_VECTOR (void *)0

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;

__attribute__((noreturn)) void reset_vector(void);
__attribute__((noreturn)) int main(void);

void default_handler(void);
__attribute__((weak, alias("default_handler"))) void NMI_handler(void);
__attribute__((weak, alias("default_handler"))) void HardFault_handler(void);
__attribute__((weak, alias("default_handler"))) void MMFault_handler(void);
__attribute__((weak, alias("default_handler"))) void BusFault_handler(void);
__attribute__((weak, alias("default_handler"))) void UsageFault_handler(void);
__attribute__((weak, alias("default_handler"))) void SVCall_handler(void);
__attribute__((weak, alias("default_handler"))) void PendSV_handler(void);
__attribute__((weak, alias("default_handler"))) void SysTick_handler(void);

const void *vector_table[256] __attribute__((section(".vector_table"))) = {
    (void *)&_estack, reset_vector,     NMI_handler,        HardFault_handler,
    MMFault_handler,  BusFault_handler, UsageFault_handler, RESERVED_VECTOR,
    RESERVED_VECTOR,  RESERVED_VECTOR,  RESERVED_VECTOR,    SVCall_handler,
    RESERVED_VECTOR,  RESERVED_VECTOR,  PendSV_handler,     SysTick_handler,
    // irq0-239
};

void default_handler(void) {
  while (1)
    ;
}

__attribute__((noreturn)) void reset_vector(void) {
  uint32_t *src, *dst;

  // init .data
  src = &_sidata;
  dst = &_sdata;

  while (dst < &_edata) {
    *dst++ = *src++;
  }

  // init .bss
  dst = &_sbss;
  while (dst < &_ebss) {
    *dst++ = 0;
  }

  // setup fpu
  CPACR |= CPACR_CP00 | CPACR_CP01 | CPACR_CP10 | CPACR_CP11;
  _DSB();
  _ISB(); // reset the pipeline

  // call main
  main();
}
