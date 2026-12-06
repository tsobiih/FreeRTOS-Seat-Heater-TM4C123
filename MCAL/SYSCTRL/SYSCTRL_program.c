/*
 * SYSCTRL_program.c
 *
 *  Created on: Jun 28, 2026
 *      Author: tarek_sobih
 */

#include "BIT_MATH.h"
#include "STD_TYPES1.h"
#include "SYSCTRL_registers.h"
#include "SYSCTRL_interface.h"
#include "SYSCTRL_config.h"

void SYSCTRL_Init(void)
{
#if (SYSTEM_CLOCK_SOURCE == CLOCK_SOURCE_MOSC)
    // The system clock is derived from the OSC source (skip Bypass)
    SYSCTRL->RCC |= (1 << 11);

    // select external oscillator as the main
    SYSCTRL->RCC &=~ (3 << 4);
    SYSCTRL->RCC |= (CLOCK_SOURCE_MOSC << 4);

    //Enable the external OSC
    SYSCTRL->RCC &=~ (1 << 0);

    // Specify Crystal Value 16MHz
    SYSCTRL->RCC &=~ (31 << 6);
    SYSCTRL->RCC |=  (0x15 << 6);

    // pooling until external OSC ready
    while(GET_BIT(SYSCTRL->RIS,8) != 1);

#elif (SYSTEM_CLOCK_SOURCE == CLOCK_SOURCE_PIOSC)
    // The system clock is derived from the OSC source (skip Bypass)
//    SYSCTRL->RCC |= (1 << 11);

    // select external oscillator as the main
    SYSCTRL->RCC &=~ (3 << 4);
    SYSCTRL->RCC |= (CLOCK_SOURCE_PIOSC << 4);

#elif (SYSTEM_CLOCK_SOURCE == CLOCK_SOURCE_PLL)

    // Use RCC2
    SYSCTRL->RCC2 |= (1U << 31);

    // select external oscillator as the main
    SYSCTRL->RCC2 &=~ (7 << 4);
    SYSCTRL->RCC2 |= (CLOCK_SOURCE_MOSC << 4);


    // Specify Crystal Value
    SYSCTRL->RCC &=~ (31 << 6);
    SYSCTRL->RCC |=  (0x15 << 6);

    //Enable the external OSC
    SYSCTRL->RCC &= ~(1 << 0);

    // power up PLL
    SYSCTRL->RCC2 &= ~(1 << 13);

    // PLL CLK 400
    SYSCTRL->RCC2 |= (1 << 30);

    // CLK division
    SYSCTRL->RCC2 &= ~(0x7F << 22);
    SYSCTRL->RCC2 |= (CLK_DIV << 22);

    // pooling until PLL is ready
    while(!(GET_BIT(SYSCTRL->RIS, 6)));

    // Disable  bypass
    SYSCTRL->RCC2 &=~ (1 << 11);
#else
#error "Please select a valid clock source in SYSCTRL_config.h"
#endif

#if (GPIOA_BUS == AHB_BUS)
    SYSCTRL->GPIOHBCTL &= ~(1 << GPIOA);
    SYSCTRL->GPIOHBCTL |=  (GPIOA_BUS << GPIOA);
#endif

#if (GPIOB_BUS == AHB_BUS)
    SYSCTRL->GPIOHBCTL &= ~(1 << GPIOB);
    SYSCTRL->GPIOHBCTL |=  (GPIOB_BUS << GPIOB);
#endif

#if (GPIOC_BUS == AHB_BUS)
    SYSCTRL->GPIOHBCTL &= ~(1 << GPIOC);
    SYSCTRL->GPIOHBCTL |=  (GPIOC_BUS << GPIOC);
#endif

#if (GPIOD_BUS == AHB_BUS)
    SYSCTRL->GPIOHBCTL &= ~(1 << GPIOD);
    SYSCTRL->GPIOHBCTL |=  (GPIOD_BUS << GPIOD);
#endif

#if (GPIOE_BUS == AHB_BUS)
    SYSCTRL->GPIOHBCTL &= ~(1 << GPIOE);
    SYSCTRL->GPIOHBCTL |=  (GPIOE_BUS << GPIOE);
#endif

#if (GPIOF_BUS == AHB_BUS)
    SYSCTRL->GPIOHBCTL &= ~(1 << GPIOF);
    SYSCTRL->GPIOHBCTL |=  (GPIOF_BUS << GPIOF);
#endif

}


void SYSCTRL_EnableClock(RCGC_Peripherals Copy_uddPeripherals)
{
    switch (Copy_uddPeripherals) {
        // ---------------- Watchdog Timers ----------------
        case RCGC_WDT0:    SYSCTRL->RCGCWD  |= (1 << 0); while (!GET_BIT(SYSCTRL->PRWD, 0));  break;
        case RCGC_WDT1:    SYSCTRL->RCGCWD  |= (1 << 1); while (!GET_BIT(SYSCTRL->PRWD, 1));  break;

        // ---------------- Standard Timers ----------------
        case RCGC_TIMER0:  SYSCTRL->RCGCTIMER |= (1 << 0); while (!GET_BIT(SYSCTRL->PRTIMER, 0)); break;
        case RCGC_TIMER1:  SYSCTRL->RCGCTIMER |= (1 << 1); while (!GET_BIT(SYSCTRL->PRTIMER, 1)); break;
        case RCGC_TIMER2:  SYSCTRL->RCGCTIMER |= (1 << 2); while (!GET_BIT(SYSCTRL->PRTIMER, 2)); break;
        case RCGC_TIMER3:  SYSCTRL->RCGCTIMER |= (1 << 3); while (!GET_BIT(SYSCTRL->PRTIMER, 3)); break;
        case RCGC_TIMER4:  SYSCTRL->RCGCTIMER |= (1 << 4); while (!GET_BIT(SYSCTRL->PRTIMER, 4)); break;
        case RCGC_TIMER5:  SYSCTRL->RCGCTIMER |= (1 << 5); while (!GET_BIT(SYSCTRL->PRTIMER, 5)); break;

        // ---------------- GPIO Ports ----------------
        case RCGC_PORTA:   SYSCTRL->RCGCGPIO |= (1 << 0); while (!GET_BIT(SYSCTRL->PRGPIO, 0)); break;
        case RCGC_PORTB:   SYSCTRL->RCGCGPIO |= (1 << 1); while (!GET_BIT(SYSCTRL->PRGPIO, 1)); break;
        case RCGC_PORTC:   SYSCTRL->RCGCGPIO |= (1 << 2); while (!GET_BIT(SYSCTRL->PRGPIO, 2)); break;
        case RCGC_PORTD:   SYSCTRL->RCGCGPIO |= (1 << 3); while (!GET_BIT(SYSCTRL->PRGPIO, 3)); break;
        case RCGC_PORTE:   SYSCTRL->RCGCGPIO |= (1 << 4); while (!GET_BIT(SYSCTRL->PRGPIO, 4)); break;
        case RCGC_PORTF:   SYSCTRL->RCGCGPIO |= (1 << 5); while (!GET_BIT(SYSCTRL->PRGPIO, 5)); break;

        // ---------------- DMA & Hibernation ----------------
        case RCGC_DMA:     SYSCTRL->RCGCDMA |= (1 << 0); while (!GET_BIT(SYSCTRL->PRDMA, 0)); break;
        case RCGC_HIB:     SYSCTRL->RCGCHIB |= (1 << 0); while (!GET_BIT(SYSCTRL->PRHIB, 0)); break;

        // ---------------- UART Modules ----------------
        case RCGC_UART0:   SYSCTRL->RCGCUART |= (1 << 0); while (!GET_BIT(SYSCTRL->PRUART, 0)); break;
        case RCGC_UART1:   SYSCTRL->RCGCUART |= (1 << 1); while (!GET_BIT(SYSCTRL->PRUART, 1)); break;
        case RCGC_UART2:   SYSCTRL->RCGCUART |= (1 << 2); while (!GET_BIT(SYSCTRL->PRUART, 2)); break;
        case RCGC_UART3:   SYSCTRL->RCGCUART |= (1 << 3); while (!GET_BIT(SYSCTRL->PRUART, 3)); break;
        case RCGC_UART4:   SYSCTRL->RCGCUART |= (1 << 4); while (!GET_BIT(SYSCTRL->PRUART, 4)); break;
        case RCGC_UART5:   SYSCTRL->RCGCUART |= (1 << 5); while (!GET_BIT(SYSCTRL->PRUART, 5)); break;
        case RCGC_UART6:   SYSCTRL->RCGCUART |= (1 << 6); while (!GET_BIT(SYSCTRL->PRUART, 6)); break;
        case RCGC_UART7:   SYSCTRL->RCGCUART |= (1 << 7); while (!GET_BIT(SYSCTRL->PRUART, 7)); break;

        // ---------------- SSI Modules ----------------
        case RCGC_SSI0:    SYSCTRL->RCGCSSI |= (1 << 0); while (!GET_BIT(SYSCTRL->PRSSI, 0)); break;
        case RCGC_SSI1:    SYSCTRL->RCGCSSI |= (1 << 1); while (!GET_BIT(SYSCTRL->PRSSI, 1)); break;
        case RCGC_SSI2:    SYSCTRL->RCGCSSI |= (1 << 2); while (!GET_BIT(SYSCTRL->PRSSI, 2)); break;
        case RCGC_SSI3:    SYSCTRL->RCGCSSI |= (1 << 3); while (!GET_BIT(SYSCTRL->PRSSI, 3)); break;

        // ---------------- I2C Modules ----------------
        case RCGC_I2C0:    SYSCTRL->RCGCI2C |= (1 << 0); while (!GET_BIT(SYSCTRL->PRI2C, 0)); break;
        case RCGC_I2C1:    SYSCTRL->RCGCI2C |= (1 << 1); while (!GET_BIT(SYSCTRL->PRI2C, 1)); break;
        case RCGC_I2C2:    SYSCTRL->RCGCI2C |= (1 << 2); while (!GET_BIT(SYSCTRL->PRI2C, 2)); break;
        case RCGC_I2C3:    SYSCTRL->RCGCI2C |= (1 << 3); while (!GET_BIT(SYSCTRL->PRI2C, 3)); break;

        // ---------------- USB & CAN ----------------
        case RCGC_USB:     SYSCTRL->RCGCUSB |= (1 << 0); while (!GET_BIT(SYSCTRL->PRUSB, 0)); break;
        case RCGC_CAN0:    SYSCTRL->RCGCCAN |= (1 << 0); while (!GET_BIT(SYSCTRL->PRCAN, 0)); break;
        case RCGC_CAN1:    SYSCTRL->RCGCCAN |= (1 << 1); while (!GET_BIT(SYSCTRL->PRCAN, 1)); break;

        // ---------------- ADC Modules ----------------
        case RCGC_ADC0:    SYSCTRL->RCGCADC |= (1 << 0); while (!GET_BIT(SYSCTRL->PRADC, 0)); break;
        case RCGC_ADC1:    SYSCTRL->RCGCADC |= (1 << 1); while (!GET_BIT(SYSCTRL->PRADC, 1)); break;

        // ---------------- Analog Comparators ----------------
        case RCGC_ACMP:    SYSCTRL->RCGCACMP |= (1 << 0); while (!GET_BIT(SYSCTRL->PRACMP, 0)); break;

        // ---------------- PWM Modules ----------------
        case RCGC_PWM0:    SYSCTRL->RCGCPWM |= (1 << 0); while (!GET_BIT(SYSCTRL->PRPWM, 0)); break;
        case RCGC_PWM1:    SYSCTRL->RCGCPWM |= (1 << 1); while (!GET_BIT(SYSCTRL->PRPWM, 1)); break;

        // ---------------- QEI Modules ----------------
        case RCGC_QEI0:    SYSCTRL->RCGCQEI |= (1 << 0); while (!GET_BIT(SYSCTRL->PRQEI, 0)); break;
        case RCGC_QEI1:    SYSCTRL->RCGCQEI |= (1 << 1); while (!GET_BIT(SYSCTRL->PRQEI, 1)); break;

        // ---------------- EEPROM ----------------
        case RCGC_EEPROM:  SYSCTRL->RCGCEEPROM |= (1 << 0); while (!GET_BIT(SYSCTRL->PREEPROM, 0)); break;

        // ---------------- Wide Timers ----------------
        case RCGC_WTIMER0: SYSCTRL->RCGCWTIMER |= (1 << 0); while (!GET_BIT(SYSCTRL->PRWTIMER, 0)); break;
        case RCGC_WTIMER1: SYSCTRL->RCGCWTIMER |= (1 << 1); while (!GET_BIT(SYSCTRL->PRWTIMER, 1)); break;
        case RCGC_WTIMER2: SYSCTRL->RCGCWTIMER |= (1 << 2); while (!GET_BIT(SYSCTRL->PRWTIMER, 2)); break;
        case RCGC_WTIMER3: SYSCTRL->RCGCWTIMER |= (1 << 3); while (!GET_BIT(SYSCTRL->PRWTIMER, 3)); break;
        case RCGC_WTIMER4: SYSCTRL->RCGCWTIMER |= (1 << 4); while (!GET_BIT(SYSCTRL->PRWTIMER, 4)); break;
        case RCGC_WTIMER5: SYSCTRL->RCGCWTIMER |= (1 << 5); while (!GET_BIT(SYSCTRL->PRWTIMER, 5)); break;

        default:
            break;
    }
}

void SYSCTRL_DisableClock(RCGC_Peripherals Copy_uddPeripherals)
{
    switch (Copy_uddPeripherals) {
        // ---------------- Watchdog Timers ----------------
        case RCGC_WDT0:    SYSCTRL->RCGCWD &= ~(1 << 0); break;
        case RCGC_WDT1:    SYSCTRL->RCGCWD &= ~(1 << 1); break;

        // ---------------- Standard Timers ----------------
        case RCGC_TIMER0:  SYSCTRL->RCGCTIMER &= ~(1 << 0); break;
        case RCGC_TIMER1:  SYSCTRL->RCGCTIMER &= ~(1 << 1); break;
        case RCGC_TIMER2:  SYSCTRL->RCGCTIMER &= ~(1 << 2); break;
        case RCGC_TIMER3:  SYSCTRL->RCGCTIMER &= ~(1 << 3); break;
        case RCGC_TIMER4:  SYSCTRL->RCGCTIMER &= ~(1 << 4); break;
        case RCGC_TIMER5:  SYSCTRL->RCGCTIMER &= ~(1 << 5); break;

        // ---------------- GPIO Ports ----------------
        case RCGC_PORTA:   SYSCTRL->RCGCGPIO &= ~(1 << 0); break;
        case RCGC_PORTB:   SYSCTRL->RCGCGPIO &= ~(1 << 1); break;
        case RCGC_PORTC:   SYSCTRL->RCGCGPIO &= ~(1 << 2); break;
        case RCGC_PORTD:   SYSCTRL->RCGCGPIO &= ~(1 << 3); break;
        case RCGC_PORTE:   SYSCTRL->RCGCGPIO &= ~(1 << 4); break;
        case RCGC_PORTF:   SYSCTRL->RCGCGPIO &= ~(1 << 5); break;

        // ---------------- DMA & Hibernation ----------------
        case RCGC_DMA:     SYSCTRL->RCGCDMA &= ~(1 << 0); break;
        case RCGC_HIB:     SYSCTRL->RCGCHIB &= ~(1 << 0); break;

        // ---------------- UART Modules ----------------
        case RCGC_UART0:   SYSCTRL->RCGCUART &= ~(1 << 0); break;
        case RCGC_UART1:   SYSCTRL->RCGCUART &= ~(1 << 1); break;
        case RCGC_UART2:   SYSCTRL->RCGCUART &= ~(1 << 2); break;
        case RCGC_UART3:   SYSCTRL->RCGCUART &= ~(1 << 3); break;
        case RCGC_UART4:   SYSCTRL->RCGCUART &= ~(1 << 4); break;
        case RCGC_UART5:   SYSCTRL->RCGCUART &= ~(1 << 5); break;
        case RCGC_UART6:   SYSCTRL->RCGCUART &= ~(1 << 6); break;
        case RCGC_UART7:   SYSCTRL->RCGCUART &= ~(1 << 7); break;

        // ---------------- SSI Modules ----------------
        case RCGC_SSI0:    SYSCTRL->RCGCSSI &= ~(1 << 0); break;
        case RCGC_SSI1:    SYSCTRL->RCGCSSI &= ~(1 << 1); break;
        case RCGC_SSI2:    SYSCTRL->RCGCSSI &= ~(1 << 2); break;
        case RCGC_SSI3:    SYSCTRL->RCGCSSI &= ~(1 << 3); break;

        // ---------------- I2C Modules ----------------
        case RCGC_I2C0:    SYSCTRL->RCGCI2C &= ~(1 << 0); break;
        case RCGC_I2C1:    SYSCTRL->RCGCI2C &= ~(1 << 1); break;
        case RCGC_I2C2:    SYSCTRL->RCGCI2C &= ~(1 << 2); break;
        case RCGC_I2C3:    SYSCTRL->RCGCI2C &= ~(1 << 3); break;

        // ---------------- USB & CAN ----------------
        case RCGC_USB:     SYSCTRL->RCGCUSB &= ~(1 << 0); break;
        case RCGC_CAN0:    SYSCTRL->RCGCCAN &= ~(1 << 0); break;
        case RCGC_CAN1:    SYSCTRL->RCGCCAN &= ~(1 << 1); break;

        // ---------------- ADC Modules ----------------
        case RCGC_ADC0:    SYSCTRL->RCGCADC &= ~(1 << 0); break;
        case RCGC_ADC1:    SYSCTRL->RCGCADC &= ~(1 << 1); break;

        // ---------------- Analog Comparators ----------------
        case RCGC_ACMP:    SYSCTRL->RCGCACMP &= ~(1 << 0); break;

        // ---------------- PWM Modules ----------------
        case RCGC_PWM0:    SYSCTRL->RCGCPWM &= ~(1 << 0); break;
        case RCGC_PWM1:    SYSCTRL->RCGCPWM &= ~(1 << 1); break;

        // ---------------- QEI Modules ----------------
        case RCGC_QEI0:    SYSCTRL->RCGCQEI &= ~(1 << 0); break;
        case RCGC_QEI1:    SYSCTRL->RCGCQEI &= ~(1 << 1); break;

        // ---------------- EEPROM ----------------
        case RCGC_EEPROM:  SYSCTRL->RCGCEEPROM &= ~(1 << 0); break;

        // ---------------- Wide Timers ----------------
        case RCGC_WTIMER0: SYSCTRL->RCGCWTIMER &= ~(1 << 0); break;
        case RCGC_WTIMER1: SYSCTRL->RCGCWTIMER &= ~(1 << 1); break;
        case RCGC_WTIMER2: SYSCTRL->RCGCWTIMER &= ~(1 << 2); break;
        case RCGC_WTIMER3: SYSCTRL->RCGCWTIMER &= ~(1 << 3); break;
        case RCGC_WTIMER4: SYSCTRL->RCGCWTIMER &= ~(1 << 4); break;
        case RCGC_WTIMER5: SYSCTRL->RCGCWTIMER &= ~(1 << 5); break;

        default:
            break;
        }
}

//void SYSCTRL_SetGPIOBus(System_Bus Copy_uddBus, PORTS Copy_uddPort)
//{
//    switch (Copy_uddPort) {
//        case PORTA:
//            SYSCTRL->GPIOHBCTL &=~ (1 << PORTA);
//            SYSCTRL->GPIOHBCTL |= (Copy_uddBus << PORTA);
//            break;
//        case PORTB:
//            SYSCTRL->GPIOHBCTL &=~ (1 << PORTB);
//            SYSCTRL->GPIOHBCTL |= (Copy_uddBus << PORTB);
//            break;
//        case PORTC:
//            SYSCTRL->GPIOHBCTL &=~ (1 << PORTC);
//            SYSCTRL->GPIOHBCTL |= (Copy_uddBus << PORTC);
//            break;
//        case PORTD:
//            SYSCTRL->GPIOHBCTL &=~ (1 << PORTD);
//            SYSCTRL->GPIOHBCTL |= (Copy_uddBus << PORTD);
//            break;
//        case PORTE:
//            SYSCTRL->GPIOHBCTL &=~ (1 << PORTE);
//            SYSCTRL->GPIOHBCTL |= (Copy_uddBus << PORTE);
//            break;
//        case PORTF:
//            SYSCTRL->GPIOHBCTL &=~ (1 << PORTF);
//            SYSCTRL->GPIOHBCTL |= (Copy_uddBus << PORTF);
//            break;
//        default:
//            break;
//    }
//}
