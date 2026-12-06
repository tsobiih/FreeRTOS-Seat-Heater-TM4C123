/*
 * NVIC_interface.h
 *
 *  Created on: Jul 14, 2026
 *      Author: elwady
 */

#ifndef NVIC_INTERFACE_H_
#define NVIC_INTERFACE_H_

typedef enum {
    SCB_USAGE_FAULT,
    SCB_BUS_FAULT,
    SCB_MEMORY_MANAGEMENT_FAULT,
    SCB_SV_CALL,
    SCB_PEND_SV,
    SCB_SYSTICK
} SCB_ExceptionType_t;

typedef enum
{
    Privileged,
    Unprivileged

}Privilege_Leve_t;

typedef enum
{
    // GPIO Ports
    INT_GPIOA           = 0,   // GPIO Port A
    INT_GPIOB           = 1,   // GPIO Port B
    INT_GPIOC           = 2,   // GPIO Port C
    INT_GPIOD           = 3,   // GPIO Port D
    INT_GPIOE           = 4,   // GPIO Port E

    // UART 0 & 1
    INT_UART0           = 5,   // UART0
    INT_UART1           = 6,   // UART1

    // SSI 0
    INT_SSI0            = 7,   // SSI0

    // I2C 0
    INT_I2C0            = 8,   // I2C0

    // PWM 0
    INT_PWM0_FAULT      = 9,   // PWM0 Fault
    INT_PWM0_0          = 10,  // PWM0 Generator 0
    INT_PWM0_1          = 11,  // PWM0 Generator 1
    INT_PWM0_2          = 12,  // PWM0 Generator 2

    // QEI 0
    INT_QEI0            = 13,  // QEI0

    // ADC 0
    INT_ADC0SS0         = 14,  // ADC0 Sequence 0
    INT_ADC0SS1         = 15,  // ADC0 Sequence 1
    INT_ADC0SS2         = 16,  // ADC0 Sequence 2
    INT_ADC0SS3         = 17,  // ADC0 Sequence 3

    // Watchdog
    INT_WATCHDOG        = 18,  // Watchdog Timers 0 and 1

    // 16/32-Bit Timers 0 - 2
    INT_TIMER0A         = 19,  // 16/32-Bit Timer 0A
    INT_TIMER0B         = 20,  // 16/32-Bit Timer 0B
    INT_TIMER1A         = 21,  // 16/32-Bit Timer 1A
    INT_TIMER1B         = 22,  // 16/32-Bit Timer 1B
    INT_TIMER2A         = 23,  // 16/32-Bit Timer 2A
    INT_TIMER2B         = 24,  // 16/32-Bit Timer 2B

    // Analog Comparators
    INT_COMP0           = 25,  // Analog Comparator 0
    INT_COMP1           = 26,  // Analog Comparator 1

    // System Control & Flash
    INT_SYSCTL          = 28,  // System Control
    INT_FLASH           = 29,  // Flash Memory Control and EEPROM Control

    // GPIO Port F
    INT_GPIOF           = 30,  // GPIO Port F

    // UART 2
    INT_UART2           = 33,  // UART2

    // SSI 1
    INT_SSI1            = 34,  // SSI1

    // 16/32-Bit Timer 3
    INT_TIMER3A         = 35,  // 16/32-Bit Timer 3A
    INT_TIMER3B         = 36,  // 16/32-Bit Timer 3B

    // I2C 1
    INT_I2C1            = 37,  // I2C1

    // QEI 1
    INT_QEI1            = 38,  // QEI1

    // CAN
    INT_CAN0            = 39,  // CAN0
    INT_CAN1            = 40,  // CAN1

    // Hibernation & USB
    INT_HIBERNATE       = 43,  // Hibernation Module
    INT_USB0            = 44,  // USB

    // PWM 0 (Generator 3)
    INT_PWM0_3          = 45,  // PWM Generator 3

    // uDMA
    INT_UDMA            = 46,  // µDMA Software
    INT_UDMAERR         = 47,  // µDMA Error

    // ADC 1
    INT_ADC1SS0         = 48,  // ADC1 Sequence 0
    INT_ADC1SS1         = 49,  // ADC1 Sequence 1
    INT_ADC1SS2         = 50,  // ADC1 Sequence 2
    INT_ADC1SS3         = 51,  // ADC1 Sequence 3

    // SSI 2 & 3
    INT_SSI2            = 57,  // SSI2
    INT_SSI3            = 58,  // SSI3

    // UART 3 - 7
    INT_UART3           = 59,  // UART3
    INT_UART4           = 60,  // UART4
    INT_UART5           = 61,  // UART5
    INT_UART6           = 62,  // UART6
    INT_UART7           = 63,  // UART7

    // I2C 2 & 3
    INT_I2C2            = 68,  // I2C2
    INT_I2C3            = 69,  // I2C3

    // 16/32-Bit Timer 4 & 5
    INT_TIMER4A         = 70,  // 16/32-Bit Timer 4A
    INT_TIMER4B         = 71,  // 16/32-Bit Timer 4B
    INT_TIMER5A         = 92,  // 16/32-Bit Timer 5A
    INT_TIMER5B         = 93,  // 16/32-Bit Timer 5B

    // 32/64-Bit Wide Timers 0 - 5
    INT_WTIMER0A        = 94,  // 32/64-Bit Wide Timer 0A
    INT_WTIMER0B        = 95,  // 32/64-Bit Wide Timer 0B
    INT_WTIMER1A        = 96,  // 32/64-Bit Wide Timer 1A
    INT_WTIMER1B        = 97,  // 32/64-Bit Wide Timer 1B
    INT_WTIMER2A        = 98,  // 32/64-Bit Wide Timer 2A
    INT_WTIMER2B        = 99,  // 32/64-Bit Wide Timer 2B
    INT_WTIMER3A        = 100, // 32/64-Bit Wide Timer 3A
    INT_WTIMER3B        = 101, // 32/64-Bit Wide Timer 3B
    INT_WTIMER4A        = 102, // 32/64-Bit Wide Timer 4A
    INT_WTIMER4B        = 103, // 32/64-Bit Wide Timer 4B
    INT_WTIMER5A        = 104, // 32/64-Bit Wide Timer 5A
    INT_WTIMER5B        = 105, // 32/64-Bit Wide Timer 5B

    // System Exception
    INT_SYSEXC          = 106, // System Exception (imprecise)

    // PWM 1
    INT_PWM1_0          = 134, // PWM1 Generator 0
    INT_PWM1_1          = 135, // PWM1 Generator 1
    INT_PWM1_2          = 136, // PWM1 Generator 2
    INT_PWM1_3          = 137, // PWM1 Generator 3
    INT_PWM1_FAULT      = 138  // PWM1 Fault

} InterruptNumber_t;

void CORE_voidPrivilegeLeve(Privilege_Leve_t Copy_uddtPrivilegeLeve);
void CORE_voidEnableExceptions(void);
void CORE_voidDisableExceptions(void);
void CORE_voidEnableFault(void);
void CORE_voidDisableFault(void);
void CORE_voidGenerateSVCall(void);
void CORE_voidSetBasePriority(u8 Copy_u8Priority);
void CORE_voidSetSVCallBackFunction(void (*Copy_Function)(void));
void CORE_voidSetHardFaultCallBackFunction(void (*Copy_Function)(void));

void NVIC_voidInterruptEnable(InterruptNumber_t Copy_uddIntNum);
void NVIC_voidInterruptDisable(InterruptNumber_t Copy_uddIntNum);
void NVIC_voidInterruptPend(InterruptNumber_t Copy_uddIntNum);
void NVIC_voidInterruptUnpend(InterruptNumber_t Copy_uddIntNum);
u8   NVIC_u8GetInterruptActiveStatus(InterruptNumber_t Copy_uddIntNum);
void NVIC_voidSetInterruptPriority(InterruptNumber_t Copy_uddIntNum, u8 Copy_u8Priority);
void NVIC_voidSoftwareInterruptTrigger(u8 Copy_u8IntID);

void SCB_voidNMIPend(void);
//void SCB_voidNMIUnpend(void);
void SCB_voidPendingPendSV(void);
void SCB_voidUnpendingPendSV(void);
void SCB_voidPendSysTickException(void);
void SCB_voidUnpendSysTickException(void);
u8   SCB_u8GetInterruptPendingStatus(void);
u8   SCB_u8GetPendingException(void);
u8   SCB_u8GetActiveException(void);
void SCB_voidResetSystem(void);
void SCB_voidEnableDivideByZero(void);
void SCB_voidDisableDivideByZero(void);
void SCB_voidEnableUnalignment(void);
void SCB_voidDisableUnalignment(void);
void SCB_voidEnableUnprivilegedSWTrigger(void);
void SCB_voidDisableUnprivilegedSWTrigger(void);

void SCB_voidSetExceptionPriority(SCB_ExceptionType_t Copy_enExceptionType, u8 Copy_u8Priority);
void SCB_voidSetPendSVCallBackFunction(void (*Copy_Function)(void));
void SCB_voidEnableException(SCB_ExceptionType_t Copy_enExceptionType);
void SCB_voidDisableException(SCB_ExceptionType_t Copy_enExceptionType);
void SCB_voidSetUsageFaultCallBackFunction(void (*Copy_Function)(void));
void SCB_voidSetBusFaultCallBackFunction(void (*Copy_Function)(void));
void SCB_voidSetMemoryFaultCallBackFunction(void (*Copy_Function)(void));
u32  SCB_u32GetConfigurableFaultStatus(void);
u32  SCB_u32GetHardFaultStatus(void);
u32  SCB_u32GetMemManageFaultAddress(void);
u32  SCB_u32GetBusFaultAddress(void);

#endif /* NVIC_INTERFACE_H_ */
