.syntax unified
.cpu cortex-m4
.thumb

.section .isr_vector, "a", %progbits

.word _estack
.word Reset_Handler

// Default handlers for remaining exceptions and interrupts
.rept 153
.word Default_Handler
.endr

.section .text.Reset_Handler, "ax", %progbits

.global Reset_Handler
.thumb_func
Reset_Handler:

    // Copy initialized data from Flash to SRAM
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata

copy_data:
    cmp r1, r2
    bhs init_bss
    ldr r3, [r0], #4
    str r3, [r1], #4
    b copy_data

init_bss:
    // Initialize uninitialized global variables to zero
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0

clear_bss:
    cmp r1, r2
    bhs run_main
    str r3, [r1], #4
    b clear_bss

run_main:
    bl main

stop:
    b stop

.global Default_Handler
.thumb_func
Default_Handler:
    b Default_Handler