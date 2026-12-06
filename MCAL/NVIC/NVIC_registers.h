/*
 * NVIC_registers.h
 *
 *  Created on: Jul 14, 2026
 *      Author: elwady
 */

#ifndef NVIC_REGISTERS_H_
#define NVIC_REGISTERS_H_

#define NVIC_BASE_ADDRESS   0xE000E000
#define SCB_BASE_ADDRESS    0xE000E000

/* ---------------- NVIC ---------------- */
typedef struct
{
    u32 Reserved0[64];           /* 0xE000E000-0xE000E0FC: ICTR, SysTick, etc. */
    u32 EN[5];            /* 0xE000E100 */
    u32 Reserved1[27];           /* 0xE000E114-0xE000E17C */
    u32 DIS[5];           /* 0xE000E180 */
    u32 Reserved2[27];           /* 0xE000E194-0xE000E1FC */
    u32 PEND[5];          /* 0xE000E200 */
    u32 Reserved3[27];           /* 0xE000E214-0xE000E27C */
    u32 UNPEND[5];        /* 0xE000E280 */
    u32 Reserved4[27];           /* 0xE000E294-0xE000E2FC */
    u32 ACTIVE[5];        /* 0xE000E300 */
    u32 Reserved5[59];           /* 0xE000E314-0xE000E3FC */
    u32 PRI[35];           /* 0xE000E400 */ /* PRI0..PRI34 = 35 regs -> covers TM4C123's 138 interrupts, ceil(138/4) */
    u32 Reserved6[669];          /* 0xE000E48C-0xE000EEFC */
    u32 SWTRIG;         /* 0xE000EF00 */
} NVIC_reg_t;


/* ---------------- SCB ---------------- */
typedef struct
{
    u32 Reserved0[2];            /* 0xE000E000-0xE000E004 */
    u32 ACTLR;          /* 0xE000E008 */
    u32 Reserved1[829];          /* 0xE000E00C-0xE000ECFC: spans SysTick + all of NVIC */
    u32 CPUID;          /* 0xE000ED00 */
    u32 INTCTRL;        /* 0xE000ED04 - ICSR */
    u32 VTABLE;         /* 0xE000ED08 - VTOR */
    u32 APINT;          /* 0xE000ED0C - AIRCR */
    u32 SYSCTRL;        /* 0xE000ED10 - SCR */
    u32 CFGCTRL;        /* 0xE000ED14 - CCR */
    u32 SYSPRI1;        /* 0xE000ED18 - SHPR1 */
    u32 SYSPRI2;        /* 0xE000ED1C - SHPR2 */
    u32 SYSPRI3;        /* 0xE000ED20 - SHPR3 */
    u32 SYSHNDCTRL;     /* 0xE000ED24 - SHCSR */
    u32 FAULTSTAT;      /* 0xE000ED28 - CFSR */
    u32 HFAULTSTAT;     /* 0xE000ED2C - HFSR */
    u32 Reserved2[1];            /* 0xE000ED30 - DFSR, not modeled here */
    u32 MMADDR;         /* 0xE000ED34 - MMFAR */
    u32 FAULTADDR;      /* 0xE000ED38 - BFAR */
} SCB_reg_t;

#define NVIC ((volatile NVIC_reg_t *)NVIC_BASE_ADDRESS)
#define SCB  ((volatile SCB_reg_t  *)SCB_BASE_ADDRESS)


#endif /* NVIC_REGISTERS_H_ */
