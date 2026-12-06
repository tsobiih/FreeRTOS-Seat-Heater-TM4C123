/*
 * ADC_registers.h
 *
 *  Created on: Aug 26, 2026
 *      Author: tarek_sobih
 */

#ifndef ADC_REGISTERS_H_
#define ADC_REGISTERS_H_

#define ADC0_BASE_ADDRESS 0x40038000
#define ADC1_BASE_ADDRESS 0x40039000

typedef struct {
    u32 ADCACTSS;    // 0x000
    u32 ADCRIS;      // 0x004
    u32 ADCIM;       // 0x008
    u32 ADCISC;      // 0x00C
    u32 ADCOSTAT;    // 0x010
    u32 ADCEMUX;     // 0x014
    u32 ADCUSTAT;    // 0x018
    u32 ADCTSSEL;    // 0x01C
    u32 ADCSSPRI;    // 0x020
    u32 ADCSPC;      // 0x024
    u32 ADCPSSI;     // 0x028

    u32 _reserved0[1];        // 0x02C - Padding

    u32 ADCSAC;      // 0x030
    u32 ADCDCISC;    // 0x034
    u32 ADCCTL;      // 0x038

    u32 _reserved1[1];        // 0x03C - Padding

    u32 ADCSSMUX0;   // 0x040
    u32 ADCSSCTL0;   // 0x044
    u32 ADCSSFIFO0;  // 0x048
    u32 ADCSSFSTAT0; // 0x04C
    u32 ADCSSOP0;    // 0x050
    u32 ADCSSDC0;    // 0x054

    u32 _reserved2[2];        // 0x058 - Padding

    u32 ADCSSMUX1;   // 0x060
    u32 ADCSSCTL1;   // 0x064
    u32 ADCSSFIFO1;  // 0x068
    u32 ADCSSFSTAT1; // 0x06C
    u32 ADCSSOP1;    // 0x070
    u32 ADCSSDC1;    // 0x074

    u32 _reserved3[2];        // 0x078 - Padding

    u32 ADCSSMUX2;   // 0x080
    u32 ADCSSCTL2;   // 0x084
    u32 ADCSSFIFO2;  // 0x088
    u32 ADCSSFSTAT2; // 0x08C
    u32 ADCSSOP2;    // 0x090
    u32 ADCSSDC2;    // 0x094

    u32 _reserved4[2];        // 0x098 - Padding

    u32 ADCSSMUX3;   // 0x0A0
    u32 ADCSSCTL3;   // 0x0A4
    u32 ADCSSFIFO3;  // 0x0A8
    u32 ADCSSFSTAT3; // 0x0AC
    u32 ADCSSOP3;    // 0x0B0
    u32 ADCSSDC3;    // 0x0B4

    u32 _reserved5[786];      // 0x0B8 - Padding (786 * 4 bytes = 0xC48 offset jump)

    u32 ADCDCRIC;    // 0xD00

    u32 _reserved6[63];       // 0xD04 - Padding (63 * 4 bytes = 0xFC offset jump)

    u32 ADCDCCTL0;   // 0xE00
    u32 ADCDCCTL1;   // 0xE04
    u32 ADCDCCTL2;   // 0xE08
    u32 ADCDCCTL3;   // 0xE0C
    u32 ADCDCCTL4;   // 0xE10
    u32 ADCDCCTL5;   // 0xE14
    u32 ADCDCCTL6;   // 0xE18
    u32 ADCDCCTL7;   // 0xE1C

    u32 _reserved7[8];        // 0xE20 - Padding (8 * 4 bytes = 0x20 offset jump)

    u32 ADCDCCMP0;   // 0xE40
    u32 ADCDCCMP1;   // 0xE44
    u32 ADCDCCMP2;   // 0xE48
    u32 ADCDCCMP3;   // 0xE4C
    u32 ADCDCCMP4;   // 0xE50
    u32 ADCDCCMP5;   // 0xE54
    u32 ADCDCCMP6;   // 0xE58
    u32 ADCDCCMP7;   // 0xE5C

    u32 _reserved8[88];       // 0xE60 - Padding (88 * 4 bytes = 0x160 offset jump)

    u32 ADCPP;       // 0xFC0
    u32 ADCPC;       // 0xFC4
    u32 ADCCC;       // 0xFC8

} ADC_Registers_t;


#define ADC0 ((volatile ADC_Registers_t*) ADC0_BASE_ADDRESS)
#define ADC1 ((volatile ADC_Registers_t*) ADC1_BASE_ADDRESS)

#endif /* ADC_REGISTERS_H_ */
