/*
 * SYSCTRL_registers.h
 *
 *  Created on: Jun 28, 2026
 *      Author: tarek_sobih
 */

#ifndef SYSCTRL_REGISTERS_H_
#define SYSCTRL_REGISTERS_H_

#define SYSCTRL_BASE  0x400FE000

typedef struct {
    u32 DID0;            // Offset: 0x000
    u32 DID1;            // Offset: 0x004
    u32 DC0;             // Offset: 0x008 (Legacy)
    u32 RESERVED_1[1];   // Offset: 0x00C (Padding)

    u32 DC1;             // Offset: 0x010 (Legacy)
    u32 DC2;             // Offset: 0x014 (Legacy)
    u32 DC3;             // Offset: 0x018 (Legacy)
    u32 DC4;             // Offset: 0x01C (Legacy)
    u32 DC5;             // Offset: 0x020 (Legacy)
    u32 DC6;             // Offset: 0x024 (Legacy)
    u32 DC7;             // Offset: 0x028 (Legacy)
    u32 DC8;             // Offset: 0x02C (Legacy)

    u32 PBORCTL;         // Offset: 0x030
    u32 RESERVED_2[3];   // Offset: 0x034 to 0x03C (Padding)

    u32 SRCR0;           // Offset: 0x040 (Legacy)
    u32 SRCR1;           // Offset: 0x044 (Legacy)
    u32 SRCR2;           // Offset: 0x048 (Legacy)
    u32 RESERVED_3[1];   // Offset: 0x04C (Padding)

    u32 RIS;             // Offset: 0x050
    u32 IMC;             // Offset: 0x054
    u32 MISC;            // Offset: 0x058
    u32 RESC;            // Offset: 0x05C
    u32 RCC;             // Offset: 0x060
    u32 RESERVED_4[2];   // Offset: 0x064 to 0x068 (Padding)

    u32 GPIOHBCTL;       // Offset: 0x06C
    u32 RCC2;            // Offset: 0x070
    u32 RESERVED_5[2];   // Offset: 0x074 to 0x078 (Padding)

    u32 MOSCCTL;         // Offset: 0x07C
    u32 RESERVED_6[32];  // Offset: 0x080 to 0x0FC (Padding)

    u32 RCGC0;           // Offset: 0x100 (Legacy)
    u32 RCGC1;           // Offset: 0x104 (Legacy)
    u32 RCGC2;           // Offset: 0x108 (Legacy)
    u32 RESERVED_7[1];   // Offset: 0x10C (Padding)

    u32 SCGC0;           // Offset: 0x110 (Legacy)
    u32 SCGC1;           // Offset: 0x114 (Legacy)
    u32 SCGC2;           // Offset: 0x118 (Legacy)
    u32 RESERVED_8[1];   // Offset: 0x11C (Padding)

    u32 DCGC0;           // Offset: 0x120 (Legacy)
    u32 DCGC1;           // Offset: 0x124 (Legacy)
    u32 DCGC2;           // Offset: 0x128 (Legacy)
    u32 RESERVED_9[6];   // Offset: 0x12C to 0x140 (Padding)

    u32 DSLPCLKCFG;      // Offset: 0x144
    u32 RESERVED_10[1];  // Offset: 0x148 (Padding)

    u32 SYSPROP;         // Offset: 0x14C
    u32 PIOSCCAL;        // Offset: 0x150
    u32 PIOSCSTAT;       // Offset: 0x154
    u32 RESERVED_11[2];  // Offset: 0x158 to 0x15C (Padding)

    u32 PLLFREQ0;        // Offset: 0x160
    u32 PLLFREQ1;        // Offset: 0x164
    u32 PLLSTAT;         // Offset: 0x168
    u32 RESERVED_12[7];  // Offset: 0x16C to 0x184 (Padding)

    u32 SLPPWRCFG;       // Offset: 0x188
    u32 DSLPPWRCFG;      // Offset: 0x18C
    u32 DC9;             // Offset: 0x190 (Legacy)
    u32 RESERVED_13[3];  // Offset: 0x194 to 0x19C (Padding)

    u32 NVMSTAT;         // Offset: 0x1A0 (Legacy)
    u32 RESERVED_14[4];  // Offset: 0x1A4 to 0x1B0 (Padding)

    u32 LDOSPCTL;        // Offset: 0x1B4
    u32 LDOSPCAL;        // Offset: 0x1B8
    u32 LDODPCTL;        // Offset: 0x1BC
    u32 LDODPCAL;        // Offset: 0x1C0
    u32 RESERVED_15[2];  // Offset: 0x1C4 to 0x1C8 (Padding)

    u32 SDPMST;          // Offset: 0x1CC
    u32 RESERVED_16[76]; // Offset: 0x1D0 to 0x2FC (Padding)

    u32 PPWD;            // Offset: 0x300
    u32 PPTIMER;         // Offset: 0x304
    u32 PPGPIO;          // Offset: 0x308
    u32 PPDMA;           // Offset: 0x30C
    u32 RESERVED_17[1];  // Offset: 0x310 (Padding)

    u32 PPHIB;           // Offset: 0x314
    u32 PPUART;          // Offset: 0x318
    u32 PPSSI;           // Offset: 0x31C
    u32 PPI2C;           // Offset: 0x320
    u32 RESERVED_18[1];  // Offset: 0x324 (Padding)

    u32 PPUSB;           // Offset: 0x328
    u32 RESERVED_19[2];  // Offset: 0x32C to 0x330 (Padding)

    u32 PPCAN;           // Offset: 0x334
    u32 PPADC;           // Offset: 0x338
    u32 PPACMP;          // Offset: 0x33C
    u32 PPPWM;           // Offset: 0x340
    u32 PPQEI;           // Offset: 0x344
    u32 RESERVED_20[4];  // Offset: 0x348 to 0x354 (Padding)

    u32 PPEEPROM;        // Offset: 0x358
    u32 PPWTIMER;        // Offset: 0x35C
    u32 RESERVED_21[104];// Offset: 0x360 to 0x4FC (Padding)

    u32 SRWD;            // Offset: 0x500
    u32 SRTIMER;         // Offset: 0x504
    u32 SRGPIO;          // Offset: 0x508
    u32 SRDMA;           // Offset: 0x50C
    u32 RESERVED_22[1];  // Offset: 0x510 (Padding)

    u32 SRHIB;           // Offset: 0x514
    u32 SRUART;          // Offset: 0x518
    u32 SRSSI;           // Offset: 0x51C
    u32 SRI2C;           // Offset: 0x520
    u32 RESERVED_23[1];  // Offset: 0x524 (Padding)

    u32 SRUSB;           // Offset: 0x528
    u32 RESERVED_24[2];  // Offset: 0x52C to 0x530 (Padding)

    u32 SRCAN;           // Offset: 0x534
    u32 SRADC;           // Offset: 0x538
    u32 SRACMP;          // Offset: 0x53C
    u32 SRPWM;           // Offset: 0x540
    u32 SRQEI;           // Offset: 0x544
    u32 RESERVED_25[4];  // Offset: 0x548 to 0x554 (Padding)

    u32 SREEPROM;        // Offset: 0x558
    u32 SRWTIMER;        // Offset: 0x55C
    u32 RESERVED_26[40]; // Offset: 0x560 to 0x5FC (Padding)

    u32 RCGCWD;          // Offset: 0x600
    u32 RCGCTIMER;       // Offset: 0x604
    u32 RCGCGPIO;        // Offset: 0x608
    u32 RCGCDMA;         // Offset: 0x60C
    u32 RESERVED_27[1];  // Offset: 0x610 (Padding)

    u32 RCGCHIB;         // Offset: 0x614
    u32 RCGCUART;        // Offset: 0x618
    u32 RCGCSSI;         // Offset: 0x61C
    u32 RCGCI2C;         // Offset: 0x620
    u32 RESERVED_28[1];  // Offset: 0x624 (Padding)

    u32 RCGCUSB;         // Offset: 0x628
    u32 RESERVED_29[2];  // Offset: 0x62C to 0x630 (Padding)

    u32 RCGCCAN;         // Offset: 0x634
    u32 RCGCADC;         // Offset: 0x638
    u32 RCGCACMP;        // Offset: 0x63C
    u32 RCGCPWM;         // Offset: 0x640
    u32 RCGCQEI;         // Offset: 0x644
    u32 RESERVED_30[4];  // Offset: 0x648 to 0x654 (Padding)

    u32 RCGCEEPROM;      // Offset: 0x658
    u32 RCGCWTIMER;      // Offset: 0x65C
    u32 RESERVED_31[40]; // Offset: 0x660 to 0x6FC (Padding)

    u32 SCGCWD;          // Offset: 0x700
    u32 SCGCTIMER;       // Offset: 0x704
    u32 SCGCGPIO;        // Offset: 0x708
    u32 SCGCDMA;         // Offset: 0x70C
    u32 RESERVED_32[1];  // Offset: 0x710 (Padding)

    u32 SCGCHIB;         // Offset: 0x714
    u32 SCGCUART;        // Offset: 0x718
    u32 SCGCSSI;         // Offset: 0x71C
    u32 SCGCI2C;         // Offset: 0x720
    u32 RESERVED_33[1];  // Offset: 0x724 (Padding)

    u32 SCGCUSB;         // Offset: 0x728
    u32 RESERVED_34[2];  // Offset: 0x72C to 0x730 (Padding)

    u32 SCGCCAN;         // Offset: 0x734
    u32 SCGCADC;         // Offset: 0x738
    u32 SCGCACMP;        // Offset: 0x73C
    u32 SCGCPWM;         // Offset: 0x740
    u32 SCGCQEI;         // Offset: 0x744
    u32 RESERVED_35[4];  // Offset: 0x748 to 0x754 (Padding)

    u32 SCGCEEPROM;      // Offset: 0x758
    u32 SCGCWTIMER;      // Offset: 0x75C
    u32 RESERVED_36[40]; // Offset: 0x760 to 0x7FC (Padding)

    u32 DCGCWD;          // Offset: 0x800
    u32 DCGCTIMER;       // Offset: 0x804
    u32 DCGCGPIO;        // Offset: 0x808
    u32 DCGCDMA;         // Offset: 0x80C
    u32 RESERVED_37[1];  // Offset: 0x810 (Padding)

    u32 DCGCHIB;         // Offset: 0x814
    u32 DCGCUART;        // Offset: 0x818
    u32 DCGCSSI;         // Offset: 0x81C
    u32 DCGCI2C;         // Offset: 0x820
    u32 RESERVED_38[1];  // Offset: 0x824 (Padding)

    u32 DCGCUSB;         // Offset: 0x828
    u32 RESERVED_39[2];  // Offset: 0x82C to 0x830 (Padding)

    u32 DCGCCAN;         // Offset: 0x834
    u32 DCGCADC;         // Offset: 0x838
    u32 DCGCACMP;        // Offset: 0x83C
    u32 DCGCPWM;         // Offset: 0x840
    u32 DCGCQEI;         // Offset: 0x844
    u32 RESERVED_40[4];  // Offset: 0x848 to 0x854 (Padding)

    u32 DCGCEEPROM;      // Offset: 0x858
    u32 DCGCWTIMER;      // Offset: 0x85C
    u32 RESERVED_41[104];// Offset: 0x860 to 0x9FC (Padding)

    u32 PRWD;            // Offset: 0xA00
    u32 PRTIMER;         // Offset: 0xA04
    u32 PRGPIO;          // Offset: 0xA08
    u32 PRDMA;           // Offset: 0xA0C
    u32 RESERVED_42[1];  // Offset: 0xA10 (Padding)

    u32 PRHIB;           // Offset: 0xA14
    u32 PRUART;          // Offset: 0xA18
    u32 PRSSI;           // Offset: 0xA1C
    u32 PRI2C;           // Offset: 0xA20
    u32 RESERVED_43[1];  // Offset: 0xA24 (Padding)

    u32 PRUSB;           // Offset: 0xA28
    u32 RESERVED_44[2];  // Offset: 0xA2C to 0xA30 (Padding)

    u32 PRCAN;           // Offset: 0xA34
    u32 PRADC;           // Offset: 0xA38
    u32 PRACMP;          // Offset: 0xA3C
    u32 PRPWM;           // Offset: 0xA40
    u32 PRQEI;           // Offset: 0xA44
    u32 RESERVED_45[4];  // Offset: 0xA48 to 0xA54 (Padding)

    u32 PREEPROM;        // Offset: 0xA58
    u32 PRWTIMER;        // Offset: 0xA5C

} SYSCTL_t;

#define SYSCTRL ((volatile SYSCTL_t*) SYSCTRL_BASE)

#endif /* SYSCTRL_REGISTERS_H_ */
