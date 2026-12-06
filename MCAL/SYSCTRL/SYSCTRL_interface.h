/*
 * SYSCTRL_interface.h
 *
 *  Created on: Jun 28, 2026
 *      Author: tarek_sobih
 */

#ifndef SYSCTRL_INTERFACE_H_
#define SYSCTRL_INTERFACE_H_


//typedef enum
//{
//    APB_BUS,
//    AHB_BUS
//
//}System_Bus;

typedef enum
{
    GPIOA,
    GPIOB,
    GPIOC,
    GPIOD,
    GPIOE,
    GPIOF

}PORTS;

typedef enum{
    RCGC_CLK_OFF,
    RCGC_CLK_ON

}RCGC_CLK_Status;

typedef enum{
    RCGC_WDT0,
    RCGC_WDT1,
    RCGC_TIMER0,
    RCGC_TIMER1,
    RCGC_TIMER2,
    RCGC_TIMER3,
    RCGC_TIMER4,
    RCGC_TIMER5,
    RCGC_PORTA,
    RCGC_PORTB,
    RCGC_PORTC,
    RCGC_PORTD,
    RCGC_PORTE,
    RCGC_PORTF,
    RCGC_DMA,
    RCGC_HIB,
    RCGC_UART0,
    RCGC_UART1,
    RCGC_UART2,
    RCGC_UART3,
    RCGC_UART4,
    RCGC_UART5,
    RCGC_UART6,
    RCGC_UART7,
    RCGC_SSI0,
    RCGC_SSI1,
    RCGC_SSI2,
    RCGC_SSI3,
    RCGC_I2C0,
    RCGC_I2C1,
    RCGC_I2C2,
    RCGC_I2C3,
    RCGC_USB,
    RCGC_CAN0,
    RCGC_CAN1,
    RCGC_ADC0,
    RCGC_ADC1,
    RCGC_ACMP,
    RCGC_PWM0,
    RCGC_PWM1,
    RCGC_QEI0,
    RCGC_QEI1,
    RCGC_EEPROM,
    RCGC_WTIMER0,
    RCGC_WTIMER1,
    RCGC_WTIMER2,
    RCGC_WTIMER3,
    RCGC_WTIMER4,
    RCGC_WTIMER5

}RCGC_Peripherals;


void SYSCTRL_Init(void);
//void SYSCTRL_SetGPIOBus(System_Bus Copy_uddBus, PORTS Copy_uddPort);
void SYSCTRL_EnableClock(RCGC_Peripherals Copy_uddPeripherals);
void SYSCTRL_DisableClock(RCGC_Peripherals Copy_uddPeripherals);


#endif /* SYSCTRL_INTERFACE_H_ */
