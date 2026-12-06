/*
 * UART_registers.h
 *
 *  Created on: Jul 26, 2026
 *      Author: tarek_sobih
 */

#ifndef UART_REGISTERS_H_
#define UART_REGISTERS_H_

#define UART0_BASE_ADDRESS   0x4000C000
#define UART1_BASE_ADDRESS   0x4000D000
#define UART2_BASE_ADDRESS   0x4000E000
#define UART3_BASE_ADDRESS   0x4000F000
#define UART4_BASE_ADDRESS   0x40010000
#define UART5_BASE_ADDRESS   0x40011000
#define UART6_BASE_ADDRESS   0x40012000
#define UART7_BASE_ADDRESS   0x40013000

typedef struct
{
    u32 DR;             // 0x000 UARTDR
    u32 RSR_ECR;        // 0x004 UARTRSR/UARTECR
    u32 reserved1[4];   // 0x008 - 0x014 (Reserved 16 Bytes)
    u32 FR;             // 0x018 UARTFR
    u32 reserved2[1];   // 0x01C (Reserved 4 Bytes)
    u32 ILPR;           // 0x020 UARTILPR
    u32 IBRD;           // 0x024 UARTIBRD
    u32 FBRD;           // 0x028 UARTFBRD
    u32 LCRH;           // 0x02C UARTLCRH
    u32 CTL;            // 0x030 UARTCTL
    u32 IFLS;           // 0x034 UARTIFLS
    u32 IM;             // 0x038 UARTIM
    u32 RIS;            // 0x03C UARTRIS
    u32 MIS;            // 0x040 UARTMIS
    u32 ICR;            // 0x044 UARTICR
    u32 DMACTL;         // 0x048 UARTDMACTL
    u32 reserved3[22];  // 0x04C - 0x0A0 (Reserved 88 Bytes)

    // Variables starting with numbers are not allowed in C, so we prefix with '_'
    u32 _9BITADDR;      // 0x0A4 UART9BITADDR
    u32 _9BITAMASK;     // 0x0A8 UART9BITAMASK
    u32 reserved4[965]; // 0x0AC - 0xFB8 (Reserved 3860 Bytes)

    u32 PP;             // 0xFC0 UARTPP
    u32 reserved5[1];   // 0xFC4 (Reserved 4 Bytes)
    u32 CC;             // 0xFC8 UARTCC
    u32 reserved6[1];   // 0xFCC (Reserved 4 Bytes)

    u32 PeriphID4;      // 0xFD0 UARTPeriphID4
    u32 PeriphID5;      // 0xFD4 UARTPeriphID5
    u32 PeriphID6;      // 0xFD8 UARTPeriphID6
    u32 PeriphID7;      // 0xFDC UARTPeriphID7 (From image_91a179)
    u32 PeriphID0;      // 0xFE0 UARTPeriphID0
    u32 PeriphID1;      // 0xFE4 UARTPeriphID1
    u32 PeriphID2;      // 0xFE8 UARTPeriphID2
    u32 PeriphID3;      // 0xFEC UARTPeriphID3
    u32 PCellID0;       // 0xFF0 UARTPCellID0
    u32 PCellID1;       // 0xFF4 UARTPCellID1
    u32 PCellID2;       // 0xFF8 UARTPCellID2
    u32 PCellID3;       // 0xFFC UARTPCellID3
}UART_Reg_t;

#define _UART0 ((volatile UART_Reg_t*) UART0_BASE_ADDRESS)
#define _UART1 ((volatile UART_Reg_t*) UART1_BASE_ADDRESS)
#define _UART2 ((volatile UART_Reg_t*) UART2_BASE_ADDRESS)
#define _UART3 ((volatile UART_Reg_t*) UART3_BASE_ADDRESS)
#define _UART4 ((volatile UART_Reg_t*) UART4_BASE_ADDRESS)
#define _UART5 ((volatile UART_Reg_t*) UART5_BASE_ADDRESS)
#define _UART6 ((volatile UART_Reg_t*) UART6_BASE_ADDRESS)
#define _UART7 ((volatile UART_Reg_t*) UART7_BASE_ADDRESS)


#endif /* UART_REGISTERS_H_ */
