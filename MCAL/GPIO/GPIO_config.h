/*
 * GPIO_config.h
 *
 *  Created on: Jul 1, 2026
 *      Author: tarek_sobih
 */

#ifndef GPIO_CONFIG_H_
#define GPIO_CONFIG_H_

// ====================== GPIOx Example =============================
/*
    // before these steps you should configure the desired pin first
    //    GPIO_voidSetPinDirection(SW1_PORT, SW1_PIN, PIN_INPUT);
//    GPIO_voidDisableAlternateFunction(SW1_PORT, SW1_PIN);
//    GPIO_voidSetInputPinconfig(SW1_PORT, SW1_PIN, DIGITAL, INPUT_PULLUP, Two_mA);
//
    GPIO_voidUnmaskPinInterrupt(PORTD, PIN3);                         // Interrupt enable
    GPIO_voidSetInterruptSense( PORTD, PIN3, Rising_Edge_sensitive);  // Set interrupt sense

    void callBackFunc(void)
    {
        // action

        // clear flag
        GPIO_voidClearPinInterruptStatus(PORTD, PIN3);
    }
    GPIO_voidSetCallBackFunction(callBackFunc, PORTD);                 // set call back

    NVIC_voidInterruptEnable(INT_GPIOD);                              // Enable NVIC
    CORE_voidEnableExceptions();                                      // enable interrupts
    CORE_voidEnableFault();                                           // enable faults
    NVIC_voidSetInterruptPriority(INT_GPIOD, 3);                      // set priority

 */

// UART0        PA0,PA1
// JTAG PINS    PC0:PC3
// USB Driver   PD4,PD5
// Switches     PF0,PF4
// RGB LED      PF1,PF3,PF2

/*
 * PB7 connected to PD1 through R10
 * PB6 connected to PD0 through R09
 * So, We should disconnect the resistance between them if we want to use each of them individually
 */



#endif /* GPIO_CONFIG_H_ */
