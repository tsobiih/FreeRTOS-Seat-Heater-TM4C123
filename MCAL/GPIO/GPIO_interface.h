/*
 * GPIO_interface.h
 *
 *  Created on: Jul 1, 2026
 *      Author: tarek_sobih
 */

#ifndef GPIO_INTERFACE_H_
#define GPIO_INTERFACE_H_

// ==============================================================================
// TM4C123 (Tiva C) - GPIO Alternate Function Encodings
// ------------------------------------------------------------------------------
// Each macro value is the PMCx bit-field encoding written into GPIOPCTL for the
// given pin (Table 23-5, "GPIO Pins and Alternate Functions").
//
// NOTE: Pure analog functions (AINx, USB0DM/DP, USB0ID/VBUS, C0+/-, C1+/-) are
//       NOT PCTL-selectable and therefore have no encoding here. Enable them via
//       GPIOAMSEL / the ADC instead.
// ==============================================================================


// ==============================================================================
// 1. UART Alternate Functions
// ==============================================================================
#define GPIO_PA0_U0RX           1
#define GPIO_PA1_U0TX           1

#define GPIO_PB0_U1RX           1
#define GPIO_PB1_U1TX           1
#define GPIO_PC4_U1RX           2
#define GPIO_PC5_U1TX           2
#define GPIO_PC4_U1RTS          8
#define GPIO_PC5_U1CTS          8
#define GPIO_PF0_U1RTS          1
#define GPIO_PF1_U1CTS          1

#define GPIO_PD6_U2RX           1
#define GPIO_PD7_U2TX           1

#define GPIO_PC6_U3RX           1
#define GPIO_PC7_U3TX           1

#define GPIO_PC4_U4RX           1
#define GPIO_PC5_U4TX           1

#define GPIO_PE4_U5RX           1
#define GPIO_PE5_U5TX           1

#define GPIO_PD4_U6RX           1
#define GPIO_PD5_U6TX           1

#define GPIO_PE0_U7RX           1
#define GPIO_PE1_U7TX           1


// ==============================================================================
// 2. SSI (SPI) Alternate Functions
// ==============================================================================
#define GPIO_PA2_SSI0CLK        2
#define GPIO_PA3_SSI0FSS        2
#define GPIO_PA4_SSI0RX         2
#define GPIO_PA5_SSI0TX         2

#define GPIO_PD0_SSI1CLK        2
#define GPIO_PD1_SSI1FSS        2
#define GPIO_PD2_SSI1RX         2
#define GPIO_PD3_SSI1TX         2
#define GPIO_PF2_SSI1CLK        2
#define GPIO_PF3_SSI1FSS        2
#define GPIO_PF0_SSI1RX         2
#define GPIO_PF1_SSI1TX         2

#define GPIO_PB4_SSI2CLK        2
#define GPIO_PB5_SSI2FSS        2
#define GPIO_PB6_SSI2RX         2
#define GPIO_PB7_SSI2TX         2

#define GPIO_PD0_SSI3CLK        1
#define GPIO_PD1_SSI3FSS        1
#define GPIO_PD2_SSI3RX         1
#define GPIO_PD3_SSI3TX         1


// ==============================================================================
// 3. I2C Alternate Functions
// ==============================================================================
#define GPIO_PB2_I2C0SCL        3
#define GPIO_PB3_I2C0SDA        3
#define GPIO_PA6_I2C1SCL        3
#define GPIO_PA7_I2C1SDA        3
#define GPIO_PE4_I2C2SCL        3
#define GPIO_PE5_I2C2SDA        3
#define GPIO_PD0_I2C3SCL        3
#define GPIO_PD1_I2C3SDA        3


// ==============================================================================
// 4. CAN Alternate Functions
// ==============================================================================
#define GPIO_PB4_CAN0RX         8
#define GPIO_PB5_CAN0TX         8
#define GPIO_PE4_CAN0RX         8
#define GPIO_PE5_CAN0TX         8
#define GPIO_PF0_CAN0RX         3
#define GPIO_PF3_CAN0TX         3

#define GPIO_PA0_CAN1RX         8
#define GPIO_PA1_CAN1TX         8


// ==============================================================================
// 5. Module 0 PWM (M0PWM) Alternate Functions
// ==============================================================================
#define GPIO_PB6_M0PWM0         4
#define GPIO_PB7_M0PWM1         4
#define GPIO_PB4_M0PWM2         4
#define GPIO_PB5_M0PWM3         4
#define GPIO_PE4_M0PWM4         4
#define GPIO_PE5_M0PWM5         4
#define GPIO_PC4_M0PWM6         4
#define GPIO_PD0_M0PWM6         4
#define GPIO_PC5_M0PWM7         4
#define GPIO_PD1_M0PWM7         4
#define GPIO_PD2_M0FAULT0       4
#define GPIO_PD6_M0FAULT0       4
#define GPIO_PF2_M0FAULT0       4


// ==============================================================================
// 6. Module 1 PWM (M1PWM) Alternate Functions
// ==============================================================================
#define GPIO_PD0_M1PWM0         5
#define GPIO_PD1_M1PWM1         5
#define GPIO_PA6_M1PWM2         5
#define GPIO_PE4_M1PWM2         5
#define GPIO_PA7_M1PWM3         5
#define GPIO_PE5_M1PWM3         5
#define GPIO_PF0_M1PWM4         5
#define GPIO_PF1_M1PWM5         5
#define GPIO_PF2_M1PWM6         5
#define GPIO_PF3_M1PWM7         5
#define GPIO_PF4_M1FAULT0       4


// ==============================================================================
// 7. QEI (Quadrature Encoder) Alternate Functions
// ==============================================================================
#define GPIO_PD3_IDX0           6
#define GPIO_PF4_IDX0           5
#define GPIO_PC4_IDX1           6
#define GPIO_PD6_PHA0           6
#define GPIO_PF0_PHA0           6
#define GPIO_PD7_PHB0           6
#define GPIO_PF1_PHB0           6
#define GPIO_PC5_PHA1           6
#define GPIO_PC6_PHB1           6


// ==============================================================================
// 8. General-Purpose Timer CCP (16/32-bit) Alternate Functions
// ==============================================================================
#define GPIO_PB6_T0CCP0         7
#define GPIO_PF0_T0CCP0         7
#define GPIO_PB7_T0CCP1         7
#define GPIO_PF1_T0CCP1         7

#define GPIO_PB4_T1CCP0         7
#define GPIO_PF2_T1CCP0         7
#define GPIO_PB5_T1CCP1         7
#define GPIO_PF3_T1CCP1         7

#define GPIO_PB0_T2CCP0         7
#define GPIO_PF4_T2CCP0         7
#define GPIO_PB1_T2CCP1         7

#define GPIO_PB2_T3CCP0         7
#define GPIO_PB3_T3CCP1         7

#define GPIO_PC0_T4CCP0         7
#define GPIO_PC1_T4CCP1         7

#define GPIO_PC2_T5CCP0         7
#define GPIO_PC3_T5CCP1         7


// ==============================================================================
// 9. Wide Timer CCP (32/64-bit) Alternate Functions
// ==============================================================================
#define GPIO_PC4_WT0CCP0        7
#define GPIO_PC5_WT0CCP1        7
#define GPIO_PC6_WT1CCP0        7
#define GPIO_PC7_WT1CCP1        7
#define GPIO_PD0_WT2CCP0        7
#define GPIO_PD1_WT2CCP1        7
#define GPIO_PD2_WT3CCP0        7
#define GPIO_PD3_WT3CCP1        7
#define GPIO_PD4_WT4CCP0        7
#define GPIO_PD5_WT4CCP1        7
#define GPIO_PD6_WT5CCP0        7
#define GPIO_PD7_WT5CCP1        7


// ==============================================================================
// 10. USB Alternate Functions
// ==============================================================================
#define GPIO_PC6_USB0EPEN       8
#define GPIO_PD2_USB0EPEN       8
#define GPIO_PF4_USB0EPEN       8
#define GPIO_PC7_USB0PFLT       8
#define GPIO_PD3_USB0PFLT       8


// ==============================================================================
// 11. JTAG / SWD Alternate Functions
// ==============================================================================
#define GPIO_PC0_TCK_SWCLK      1
#define GPIO_PC1_TMS_SWDIO      1
#define GPIO_PC2_TDI            1
#define GPIO_PC3_TDO_SWO        1


// ==============================================================================
// 12. NMI Alternate Functions
// ==============================================================================
#define GPIO_PD7_NMI            8
#define GPIO_PF0_NMI            8


// ==============================================================================
// 13. Analog Comparator Output Alternate Functions
// ==============================================================================
#define GPIO_PF0_C0O            9
#define GPIO_PF1_C1O            9


// ==============================================================================
// 14. Core Trace Alternate Functions
// ==============================================================================
#define GPIO_PF1_TRD1           14
#define GPIO_PF2_TRD0           14
#define GPIO_PF3_TRCLK          14

// ==============================================================================
//  Switches and LEDs Pins and Port
// ==============================================================================
#define SW1_PORT    PORTF
#define SW1_PIN     PIN4

#define SW2_PORT    PORTF
#define SW2_PIN     PIN0

#define LED_PORT    PORTF
#define RED_LED_PIN     PIN1
#define BLUE_LED_PIN    PIN2
#define GREEN_LED_PIN   PIN3

typedef enum
{
    PORTA,
    PORTB,
    PORTC,
    PORTD,
    PORTE,
    PORTF

}PORTs;

typedef enum
{
    PIN0,
    PIN1,
    PIN2,
    PIN3,
    PIN4,
    PIN5,
    PIN6,
    PIN7

}PINs;

typedef enum
{
    PIN_LOW,
    PIN_HIGH

}PinValue;

typedef enum
{
    PIN_INPUT,
    PIN_OUTPUT

}PinDir;

typedef enum
{
    Falling_Edge_Sensitive,
    Rising_Edge_sensitive,
    Both_Edge_Sensitive,
    Level_Sensitive

}PIN_IS;

typedef enum{
    Two_mA,
    Four_mA,
    Eight_mA

}PinCurrent;

typedef enum
{
    DIGITAL,
    ANALOG

}PinType;

typedef enum
{
    INPUT_PULLUP,
    INPUT_PULLDOWN,
    INPUT_OPENDRAIN,
    INPUT_FLOATING

}PinMode;


// ----------------------------output---------------------------------------
void GPIO_voidSetPinDirection(PORTs Copy_uddPORT,PINs Copy_uddPIN, PinDir Copy_uddDirection);
void GPIO_voidSetPinValue(PORTs Copy_uddPORT,PINs Copy_uddPIN,PinValue Copy_uddValue);
void GPIO_voidSelectAlternateFunction(PORTs Copy_uddPORT,PINs Copy_uddPIN, u8 Copy_u8AltFuncMacro);
void GPIO_voidDisableAlternateFunction(PORTs Copy_uddPORT, PINs Copy_uddPIN);
void GPIO_voidSetOutputPinconfig(PORTs Copy_uddPORT,PINs Copy_uddPIN, PinType Copy_uddType,PinCurrent Copy_uddCurrent);

// ----------------------------input----------------------------------------
u8   GPIO_u8GetPinValue(PORTs Copy_uddPORT,PINs Copy_uddPIN);
void GPIO_voidSetInputPinconfig(PORTs Copy_uddPORT,PINs Copy_uddPIN, PinType Copy_uddType,PinMode Copy_uddMode,PinCurrent Copy_uddCurrent);

// ----------------------------interrupt------------------------------------
void GPIO_voidUnmaskPinInterrupt(PORTs Copy_uddPORT,PINs Copy_uddPIN);   // we can delete it and make enable in "GPIO_voidSetInterruptSense"
void GPIO_voidMaskPinInterrupt(PORTs Copy_uddPORT,PINs Copy_uddPIN);
void GPIO_voidSetInterruptSense(PORTs Copy_uddPORT, PINs Copy_uddPIN, PIN_IS Copy_uddSensitivity);
void GPIO_voidClearPinInterruptStatus(PORTs Copy_uddPORT,PINs Copy_uddPIN);
void GPIO_voidSetCallBackFunction(void(* Copy_Function)(void), PORTs Copy_uddPORT);
u8 GPIO_u8GetInterruptPin(PORTs Copy_uddPORT);

//-------------------------------------
void GPIO_voidLock(PORTs Copy_uddPORT);   // any value to lock
void GPIO_voidUnlock(PORTs Copy_uddPORT); // 0x4C4F434B to unlock
void GPIO_voidCommitChanges(PORTs Copy_uddPORT,PINs Copy_uddPIN);

#endif /* GPIO_INTERFACE_H_ */
