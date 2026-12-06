/*
 * UART_program.c
 *
 *  Created on: Jul 26, 2026
 *      Author: tarek_sobih
 */

#include "BIT_MATH.h"
#include "STD_TYPES1.h"
#include "UART_config.h"
#include "UART_interface.h"
#include "UART_registers.h"
#include <stdlib.h>
#include <string.h>



void UART_voidInit(UARTx Copy_uddUARTx)
{
    f32 Local_f32BRD = (f32)Sys_CLK / (16.0f * BaudRate);
    u32 Local_u32IntBR = (u32)Local_f32BRD;
    u32 Local_u32FloatBR = (u32)( ((Local_f32BRD - (f32)Local_u32IntBR) * 64.0f) + 0.5f );

    volatile UART_Reg_t *UARTx = NULL;

    switch (Copy_uddUARTx)
    {
    case UART0: UARTx = _UART0; break;
    case UART1: UARTx = _UART1; break;
    case UART2: UARTx = _UART2; break;
    case UART3: UARTx = _UART3; break;
    case UART4: UARTx = _UART4; break;
    case UART5: UARTx = _UART5; break;
    case UART6: UARTx = _UART6; break;
    case UART7: UARTx = _UART7; break;
    default:
        return;
    }

    // Baud Rate
    UARTx->IBRD = Local_u32IntBR;
    UARTx->FBRD = Local_u32FloatBR;

    // Don't send brake
    // Disable Parity
    // use one stop bit
    // Fifo enable
    UARTx->LCRH |= (1 << 4);

    // 8 bit word length
    UARTx->LCRH |= (0x3 << 5);

    // high speed disable
    UARTx->CTL &= ~(1 << 5);

    // Baud clock source (system clock)
    UARTx->CC &= ~(0xF << 0);

    // receiev enable
    UARTx->CTL |= (1 << 9);

    // transmit enable
    UARTx->CTL |= (1 << 8);

    // Enable UART
    UARTx->CTL |= (1 << 0);
}

u8   UART_u8ReceiveByte(UARTx Copy_uddUARTx)
{
    volatile UART_Reg_t *UARTx = NULL;

    switch (Copy_uddUARTx)
    {
    case UART0: UARTx = _UART0; break;
    case UART1: UARTx = _UART1; break;
    case UART2: UARTx = _UART2; break;
    case UART3: UARTx = _UART3; break;
    case UART4: UARTx = _UART4; break;
    case UART5: UARTx = _UART5; break;
    case UART6: UARTx = _UART6; break;
    case UART7: UARTx = _UART7; break;
    default:
        return 0;
    }

    // wait until receive
    while(GET_BIT(UARTx->FR,4) != 0);

    return (UARTx->DR & 0xFF);
}

void UART_voidSendByte(UARTx Copy_uddUARTx, u8 Copy_u8Data)
{
    volatile UART_Reg_t *UARTx = NULL;

    switch (Copy_uddUARTx)
    {
    case UART0: UARTx = _UART0; break;
    case UART1: UARTx = _UART1; break;
    case UART2: UARTx = _UART2; break;
    case UART3: UARTx = _UART3; break;
    case UART4: UARTx = _UART4; break;
    case UART5: UARTx = _UART5; break;
    case UART6: UARTx = _UART6; break;
    case UART7: UARTx = _UART7; break;
    default:
        return;
    }

    // wait until transmit finish
    while(GET_BIT(UARTx->FR, 5) != 0);

    // write data in the buffer
    UARTx->DR = Copy_u8Data;
}

void UART_voidReceiveData(UARTx Copy_uddUARTx, u8 *Copy_u8pRxBuffer)
{
    u8 Local_u8Buffer = UART_u8ReceiveByte(Copy_uddUARTx);
    while(Local_u8Buffer != '#')
    {
        *Copy_u8pRxBuffer = Local_u8Buffer;
        Copy_u8pRxBuffer++;

        Local_u8Buffer = UART_u8ReceiveByte(Copy_uddUARTx);
    }

    *Copy_u8pRxBuffer = '\0';
    return;
}

void UART_voidSendData(UARTx Copy_uddUARTx, u8 *Copy_u8pTxBuffer)
{
    while(*Copy_u8pTxBuffer != '\0')
    {
        UART_voidSendByte(Copy_uddUARTx, *Copy_u8pTxBuffer);

        Copy_u8pTxBuffer++;
    }

    return;
}

void UART_voidSendInteger(UARTx Copy_uddUARTx, s32 Copy_s32Data)
{
    u8 Local_u8Buffer[10];
    s8 Local_s8Counter = 0;

    if (Copy_s32Data == 0)
    {
        UART_voidSendByte(Copy_uddUARTx, '0');
        return;
    }

    if (Copy_s32Data < 0)
    {
        UART_voidSendByte(Copy_uddUARTx, '-');
        Copy_s32Data = Copy_s32Data * -1;
    }

    while (Copy_s32Data != 0)
    {
        Local_u8Buffer[Local_s8Counter] = (Copy_s32Data % 10) + '0';

        Copy_s32Data /= 10;

        Local_s8Counter++;
    }

    Local_s8Counter--;
    while (Local_s8Counter >= 0)
    {
        UART_voidSendByte(Copy_uddUARTx, Local_u8Buffer[Local_s8Counter]);
        Local_s8Counter--;
    }
}

void UART_voidInterruptEnable()
{

}
void UART_voidInterruptDisable()
{

}


