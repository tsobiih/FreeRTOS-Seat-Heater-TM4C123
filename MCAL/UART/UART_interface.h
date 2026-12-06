/*
 * UART_interface.h
 *
 *  Created on: Jul 26, 2026
 *      Author: tarek_sobih
 */

#ifndef UART_INTERFACE_H_
#define UART_INTERFACE_H_

typedef enum
{
    UART0,
    UART1,
    UART2,
    UART3,
    UART4,
    UART5,
    UART6,
    UART7
}UARTx;

void UART_voidInit(UARTx Copy_uddUARTx);
u8   UART_u8ReceiveByte(UARTx Copy_uddUARTx);
void UART_voidSendByte(UARTx Copy_uddUARTx, u8 Copy_u8Data);
void UART_voidReceiveData(UARTx Copy_uddUARTx, u8 *Copy_u8pRxBuffer);
void UART_voidSendData(UARTx Copy_uddUARTx, u8 *Copy_u8pTxBuffer);
void UART_voidSendInteger(UARTx Copy_uddUARTx, s32 Copy_s32Data);
void UART_voidInterruptEnable();
void UART_voidInterruptDisable();

#endif /* UART_INTERFACE_H_ */
