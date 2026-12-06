/*
 * UART_Print.h
 *
 *  Small formatting helpers on top of the UART MCAL driver (UART0).
 *  The caller is responsible for holding xUartMutex while printing.
 */

#ifndef UART_PRINT_H_
#define UART_PRINT_H_

void Print_Init(void);
void Print_String(const char *pcStr);
void Print_Char(char cChar);
void Print_Unsigned(unsigned long ulValue);
void Print_Signed(long lValue);
void Print_Tenths(unsigned long ulTenths);                  /* 123 -> "12.3" */
void Print_Padded(const char *pcStr, unsigned char ucWidth); /* left aligned, space padded */
void Print_UnsignedPadded(unsigned long ulValue, unsigned char ucWidth);  /* right aligned */
void Print_TenthsPadded(unsigned long ulTenths, unsigned char ucWidth);   /* right aligned */
void Print_NewLine(void);

#endif /* UART_PRINT_H_ */
