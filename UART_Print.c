/*
 * UART_Print.c
 *
 *  Small formatting helpers on top of the UART MCAL driver (UART0).
 *  The caller is responsible for holding xUartMutex while printing.
 */

#include "STD_TYPES1.h"
#include "UART_interface.h"
#include "UART_Print.h"

#define PRINT_UART      UART0

void Print_Init(void)
{
    UART_voidInit(PRINT_UART);
}

void Print_Char(char cChar)
{
    UART_voidSendByte(PRINT_UART, (u8)cChar);
}

void Print_String(const char *pcStr)
{
    while (*pcStr != '\0')
    {
        UART_voidSendByte(PRINT_UART, (u8)*pcStr);
        pcStr++;
    }
}

static unsigned char prvUnsignedToString(unsigned long ulValue, char *pcBuf)
{
    char acTmp[11];
    unsigned char ucLen = 0;
    unsigned char i;

    do
    {
        acTmp[ucLen++] = (char)('0' + (ulValue % 10UL));
        ulValue /= 10UL;
    } while (ulValue != 0UL);

    for (i = 0; i < ucLen; i++)
    {
        pcBuf[i] = acTmp[ucLen - 1U - i];
    }
    pcBuf[ucLen] = '\0';

    return ucLen;
}

void Print_Unsigned(unsigned long ulValue)
{
    char acBuf[11];
    (void)prvUnsignedToString(ulValue, acBuf);
    Print_String(acBuf);
}

void Print_Signed(long lValue)
{
    if (lValue < 0)
    {
        Print_Char('-');
        Print_Unsigned((unsigned long)(-lValue));
    }
    else
    {
        Print_Unsigned((unsigned long)lValue);
    }
}

void Print_Tenths(unsigned long ulTenths)
{
    Print_Unsigned(ulTenths / 10UL);
    Print_Char('.');
    Print_Char((char)('0' + (ulTenths % 10UL)));
}

void Print_Padded(const char *pcStr, unsigned char ucWidth)
{
    unsigned char ucLen = 0;

    while (pcStr[ucLen] != '\0')
    {
        Print_Char(pcStr[ucLen]);
        ucLen++;
    }
    while (ucLen < ucWidth)
    {
        Print_Char(' ');
        ucLen++;
    }
}

void Print_UnsignedPadded(unsigned long ulValue, unsigned char ucWidth)
{
    char acBuf[11];
    unsigned char ucLen = prvUnsignedToString(ulValue, acBuf);

    while (ucLen < ucWidth)
    {
        Print_Char(' ');
        ucLen++;
    }
    Print_String(acBuf);
}

void Print_TenthsPadded(unsigned long ulTenths, unsigned char ucWidth)
{
    char acBuf[11];
    unsigned char ucLen = prvUnsignedToString(ulTenths / 10UL, acBuf);

    ucLen += 2U;   /* '.' and one decimal digit */
    while (ucLen < ucWidth)
    {
        Print_Char(' ');
        ucLen++;
    }
    Print_Tenths(ulTenths);
}

void Print_NewLine(void)
{
    Print_String("\r\n");
}
