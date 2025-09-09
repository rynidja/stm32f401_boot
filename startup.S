.syntax unified
.arch armv7e-m

.global _estack
.global _sidata
.global _sdata
.global _edata
.global _sbss
.global _ebss

.section .vector_table
.align 2

.word _estack
.word reset_vector
.word NMI_handler
.word HardFault_handler
.word MemManage_handler
.word BusFault_handler
.word UsageFault_handler
.word 0
.word 0
.word 0
.word 0
.word SVC_handler
.word 0
.word 0
.word PendSV_handler
.word SysTick_handler
.rept 240
    /* instead of irqs */
    .word 0
.endr

.weak NMI_handler
.weak HardFault_handler
.weak MemManage_handler
.weak BusFault_handler
.weak UsageFault_handler
.weak SVC_handler
.weak PendSV_handler
.weak SysTick_handler

.set NMI_handler, default_handler
.set HardFault_handler, default_handler
.set MemManage_handler, default_handler
.set BusFault_handler, default_handler
.set UsageFault_handler, default_handler
.set SVC_handler, default_handler
.set PendSV_handler, default_handler
.set SysTick_handler, default_handler

.thumb
.section .text
.align 2

.thumb_func
.type reset_vector, %function
.global reset_vector
reset_vector:
/* init .data */
ldr r0, =_sidata
ldr r1, =_sdata
ldr r2, =_edata

loop1:
cmp r1, r2
bcs loop1_end
ldr r3, [r0]
str r3, [r1]
add r0, r0, #4
add r1, r1, #4
b loop1
loop1_end:

/* init .bss */
ldr.w r0, =_sbss
ldr.w r1, =_ebss
ldr.w r2, =0x0

loop2:
cmp r0, r1
bcs loop2_end
str r2, [r0]
add r0, r0, #4
b loop2
loop2_end:

/* enable fpu */
ldr.w r0, =0xe000ed88
ldr r1, [r0]
orr r1, r1, #(0xF << 20)
str r1, [r0]
dsb
isb

/* call main */
bl main


.thumb_func
default_handler:
b .
