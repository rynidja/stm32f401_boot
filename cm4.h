#ifndef __CM4_H_
#define __CM4_H_

/* cm4 registers */
#define CPACR (*(volatile uint32_t *)(0xE000ED88))
#define CPACR_CP00 (1 << 20)
#define CPACR_CP01 (1 << 21)
#define CPACR_CP10 (1 << 22)
#define CPACR_CP11 (1 << 23)

/* cm4 intructions */
#define _DSB() asm("dsb")
#define _ISB() asm("isb")

#endif // !__CM4_H_
