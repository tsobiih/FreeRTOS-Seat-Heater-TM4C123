/*
 * GPIO_program.c
 *
 *  Created on: Jul 1, 2026
 *      Author: tarek_sobih
 */

#include "BIT_MATH.h"
#include "STD_TYPES1.h"

#include "GPIO_config.h"
#include "GPIO_interface.h"
#include "GPIO_registers.h"
#include "GPIO_private.h"

static void (*PortACallBackFunc)(void);
static void (*PortBCallBackFunc)(void);
static void (*PortCCallBackFunc)(void);
static void (*PortDCallBackFunc)(void);
static void (*PortECallBackFunc)(void);
static void (*PortFCallBackFunc)(void);

// ----------------------------output---------------------------------------
void GPIO_voidSetPinDirection(PORTs Copy_uddPORT,PINs Copy_uddPIN,PinDir Copy_uddDirection)
{
    switch (Copy_uddPORT) {
        case PORTA:
            GPIOA->DIR &= ~(1 << Copy_uddPIN);
            GPIOA->DIR |= (Copy_uddDirection << Copy_uddPIN);
            break;
        case PORTB:
            GPIOB->DIR &= ~(1 << Copy_uddPIN);
            GPIOB->DIR |=  (Copy_uddDirection << Copy_uddPIN);
            break;

        case PORTC:
            GPIOC->DIR &= ~(1 << Copy_uddPIN);
            GPIOC->DIR |=  (Copy_uddDirection << Copy_uddPIN);
            break;

        case PORTD:
            GPIOD->DIR &= ~(1 << Copy_uddPIN);
            GPIOD->DIR |=  (Copy_uddDirection << Copy_uddPIN);
            break;

        case PORTE:
            GPIOE->DIR &= ~(1 << Copy_uddPIN);
            GPIOE->DIR |=  (Copy_uddDirection << Copy_uddPIN);
            break;

        case PORTF:
            GPIOF->DIR &= ~(1 << Copy_uddPIN);
            GPIOF->DIR |=  (Copy_uddDirection << Copy_uddPIN);
            break;

        default:
            break;
    }
}
void GPIO_voidSetPinValue(PORTs Copy_uddPORT, PINs Copy_uddPIN, PinValue Copy_uddValue)
{
    u32 Local_u32Value;          /* value positioned at the pin's bit */
    u32 Local_u32AddrOffset;     /* pin mask shifted into address bits [9:2] */
    volatile u32 *Local_pu32DataAddress;

    Local_u32Value      = (Copy_uddValue << Copy_uddPIN);
    Local_u32AddrOffset = ((1 << Copy_uddPIN) << 2);   /* mask depends on PIN only */

    switch (Copy_uddPORT) {
        case PORTA:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOA->DATA + Local_u32AddrOffset);
            *Local_pu32DataAddress = Local_u32Value;
            break;

        case PORTB:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOB->DATA + Local_u32AddrOffset);
            *Local_pu32DataAddress = Local_u32Value;
            break;

        case PORTC:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOC->DATA + Local_u32AddrOffset);
            *Local_pu32DataAddress = Local_u32Value;
            break;

        case PORTD:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOD->DATA + Local_u32AddrOffset);
            *Local_pu32DataAddress = Local_u32Value;
            break;

        case PORTE:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOE->DATA + Local_u32AddrOffset);
            *Local_pu32DataAddress = Local_u32Value;
            break;

        case PORTF:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOF->DATA + Local_u32AddrOffset);
            *Local_pu32DataAddress = Local_u32Value;
            break;

        default:
            break;
    }
}

void GPIO_voidSelectAlternateFunction(PORTs Copy_uddPORT,PINs Copy_uddPIN, u8 Copy_u8AltFuncMacro)
{
    switch (Copy_uddPORT) {
            case PORTA:
                GPIOA->AFSEL |=  (1 << Copy_uddPIN);

                GPIOA->PCTL &= ~(15 << (Copy_uddPIN*4));
                GPIOA->PCTL |=  (Copy_u8AltFuncMacro << (Copy_uddPIN*4));

                break;
            case PORTB:
                GPIOB->AFSEL |=  (1 << Copy_uddPIN);

                GPIOB->PCTL &= ~(15 << (Copy_uddPIN*4));
                GPIOB->PCTL |=  (Copy_u8AltFuncMacro << (Copy_uddPIN*4));

                break;

            case PORTC:
                GPIOC->AFSEL |=  (1 << Copy_uddPIN);

                GPIOC->PCTL &= ~(15 << (Copy_uddPIN*4));
                GPIOC->PCTL |=  (Copy_u8AltFuncMacro << (Copy_uddPIN*4));

                break;
            case PORTD:
                GPIOD->AFSEL |=  (1 << Copy_uddPIN);

                GPIOD->PCTL &= ~(15 << (Copy_uddPIN*4));
                GPIOD->PCTL |=  (Copy_u8AltFuncMacro << (Copy_uddPIN*4));

                break;
            case PORTE:
                GPIOE->AFSEL |=  (1 << Copy_uddPIN);

                GPIOE->PCTL &= ~(15 << (Copy_uddPIN*4));
                GPIOE->PCTL |=  (Copy_u8AltFuncMacro << (Copy_uddPIN*4));

                break;
            case PORTF:
                GPIOF->AFSEL |=  (1 << Copy_uddPIN);

                GPIOF->PCTL &= ~(15 << (Copy_uddPIN*4));
                GPIOF->PCTL |=  (Copy_u8AltFuncMacro << (Copy_uddPIN*4));

                break;
            default:

                break;
    }
}

void GPIO_voidDisableAlternateFunction(PORTs Copy_uddPORT, PINs Copy_uddPIN)
{
    switch (Copy_uddPORT) {
        case PORTA:
            GPIOA->AFSEL &= ~(1 << Copy_uddPIN);
            GPIOA->PCTL  &= ~(15 << (Copy_uddPIN * 4));
            break;

        case PORTB:
            GPIOB->AFSEL &= ~(1 << Copy_uddPIN);
            GPIOB->PCTL  &= ~(15 << (Copy_uddPIN * 4));
            break;

        case PORTC:
            GPIOC->AFSEL &= ~(1 << Copy_uddPIN);
            GPIOC->PCTL  &= ~(15 << (Copy_uddPIN * 4));
            break;

        case PORTD:
            GPIOD->AFSEL &= ~(1 << Copy_uddPIN);
            GPIOD->PCTL  &= ~(15 << (Copy_uddPIN * 4));
            break;

        case PORTE:
            GPIOE->AFSEL &= ~(1 << Copy_uddPIN);
            GPIOE->PCTL  &= ~(15 << (Copy_uddPIN * 4));
            break;

        case PORTF:
            GPIOF->AFSEL &= ~(1 << Copy_uddPIN);
            GPIOF->PCTL  &= ~(15 << (Copy_uddPIN * 4));
            break;

        default:
            break;
    }
}

// ----------------------------input----------------------------------------
u8 GPIO_u8GetPinValue(PORTs Copy_uddPORT, PINs Copy_uddPIN)
{
    u32 Local_u32AddrOffset;
    volatile u32 *Local_pu32DataAddress;
    u32 Local_u32RawValue;
    u8 Local_u8Result = 0;   /* default in case of invalid port */

    Local_u32AddrOffset = ((1 << Copy_uddPIN) << 2);   /* mask depends on PIN only */

    switch (Copy_uddPORT) {
        case PORTA:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOA + Local_u32AddrOffset);
            break;

        case PORTB:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOB + Local_u32AddrOffset);
            break;

        case PORTC:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOC + Local_u32AddrOffset);
            break;

        case PORTD:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOD + Local_u32AddrOffset);
            break;

        case PORTE:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOE + Local_u32AddrOffset);
            break;

        case PORTF:
            Local_pu32DataAddress = (volatile u32*)((u8*)GPIOF + Local_u32AddrOffset);
            break;

        default:
            return Local_u8Result;   /* invalid port, bail early with 0 */
    }

    Local_u32RawValue = *Local_pu32DataAddress;         /* e.g. 0x08 if pin=3 and HIGH */
    Local_u8Result    = (u8)(Local_u32RawValue >> Copy_uddPIN);  /* normalize to 0 or 1 */

    return Local_u8Result;
}
void GPIO_voidSetOutputPinconfig(PORTs Copy_uddPORT,PINs Copy_uddPIN, PinType Copy_uddType,PinCurrent Copy_uddCurrent)
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    /* ---- Drive Current: 2mA / 4mA / 8mA (DR2R, DR4R, DR8R) ---- */
    Local_pGPIO->DR2R &= ~(1 << Copy_uddPIN);   /* clear all three first — mutually exclusive */
    Local_pGPIO->DR4R &= ~(1 << Copy_uddPIN);
    Local_pGPIO->DR8R &= ~(1 << Copy_uddPIN);

    switch (Copy_uddCurrent) {
        case Two_mA:
            Local_pGPIO->DR2R |= (1 << Copy_uddPIN);
            break;
        case Four_mA:
            Local_pGPIO->DR4R |= (1 << Copy_uddPIN);
            break;
        case Eight_mA:
            Local_pGPIO->DR8R |= (1 << Copy_uddPIN);
            break;
        default:
            break;
    }

    /* ---- Pin Type: DIGITAL vs ANALOG (DEN & AMSEL) ---- */
    switch (Copy_uddType) {
        case DIGITAL:
            Local_pGPIO->DEN   |=  (1 << Copy_uddPIN);
            Local_pGPIO->AMSEL &= ~(1 << Copy_uddPIN);
            break;
        case ANALOG:
            Local_pGPIO->AMSEL |=  (1 << Copy_uddPIN);
            Local_pGPIO->DEN   &= ~(1 << Copy_uddPIN);
            Local_pGPIO->AFSEL   |= (1 << Copy_uddPIN);
            break;
        default:
            break;
    }
}

void GPIO_voidSetInputPinconfig(PORTs Copy_uddPORT, PINs Copy_uddPIN, PinType Copy_uddType, PinMode Copy_uddMode, PinCurrent Copy_uddCurrent)
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    /* ---- Pin Mode: Pull-Up / Pull-Down / Open-Drain (PUR, PDR, ODR) ---- */
    Local_pGPIO->PUR &= ~(1 << Copy_uddPIN);   /* clear all three first — mutually exclusive */
    Local_pGPIO->PDR &= ~(1 << Copy_uddPIN);
    Local_pGPIO->ODR &= ~(1 << Copy_uddPIN);

    switch (Copy_uddMode) {
        case INPUT_PULLUP:
            Local_pGPIO->PUR |= (1 << Copy_uddPIN);
            break;
        case INPUT_PULLDOWN:
            Local_pGPIO->PDR |= (1 << Copy_uddPIN);
            break;
        case INPUT_OPENDRAIN:
            Local_pGPIO->ODR |= (1 << Copy_uddPIN);
            break;
        default:
            break;
    }

    /* ---- Drive Current: 2mA / 4mA / 8mA (DR2R, DR4R, DR8R) ---- */
    Local_pGPIO->DR2R &= ~(1 << Copy_uddPIN);   /* clear all three first — mutually exclusive */
    Local_pGPIO->DR4R &= ~(1 << Copy_uddPIN);
    Local_pGPIO->DR8R &= ~(1 << Copy_uddPIN);

    switch (Copy_uddCurrent) {
        case Two_mA:
            Local_pGPIO->DR2R |= (1 << Copy_uddPIN);
            break;
        case Four_mA:
            Local_pGPIO->DR4R |= (1 << Copy_uddPIN);
            break;
        case Eight_mA:
            Local_pGPIO->DR8R |= (1 << Copy_uddPIN);
            break;
        default:
            break;
    }

    /* ---- Pin Type: DIGITAL vs ANALOG (DEN & AMSEL) ---- */
    switch (Copy_uddType) {
        case DIGITAL:
            Local_pGPIO->DEN   |=  (1 << Copy_uddPIN);
            Local_pGPIO->AMSEL &= ~(1 << Copy_uddPIN);
            break;
        case ANALOG:
            /* ADC input: AFSEL = 1, DEN = 0, AMSEL = 1 (datasheet ADC init sequence) */
            Local_pGPIO->AFSEL |=  (1 << Copy_uddPIN);
            Local_pGPIO->AMSEL |=  (1 << Copy_uddPIN);
            Local_pGPIO->DEN   &= ~(1 << Copy_uddPIN);

            break;
        default:
            break;
    }

}

// ----------------------------interrupt------------------------------------
void GPIO_voidSetInterruptSense(PORTs Copy_uddPORT, PINs Copy_uddPIN, PIN_IS Copy_uddSensitivity)
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    // Mask the corresponding port by clearing the IME field in the GPIOIM register.
    Local_pGPIO->IM &= ~(1 << Copy_uddPIN);

    // configure IS and IBE
    switch (Copy_uddSensitivity) {
        case Falling_Edge_Sensitive:
            Local_pGPIO->IS  &= ~(1 << Copy_uddPIN);
            Local_pGPIO->IBE &= ~(1 << Copy_uddPIN);
            Local_pGPIO->IEV &= ~(1 << Copy_uddPIN);

            break;
        case Rising_Edge_sensitive:
            Local_pGPIO->IS  &= ~(1 << Copy_uddPIN);
            Local_pGPIO->IBE &= ~(1 << Copy_uddPIN);
            Local_pGPIO->IEV |=  (1 << Copy_uddPIN);

            break;
        case Both_Edge_Sensitive:
            Local_pGPIO->IS  &= ~(1 << Copy_uddPIN);
            Local_pGPIO->IBE |= (1 << Copy_uddPIN);

            break;
        case Level_Sensitive:
            Local_pGPIO->IS |= (1 << Copy_uddPIN);

            break;
        default:

            break;
    }

    // Clear Raw Interrupt State register
    Local_pGPIO->ICR  |= (1 << Copy_uddPIN);

    // Set IM (Unmask)
    Local_pGPIO->IM  |= (1 << Copy_uddPIN);

}

void GPIO_voidUnmaskPinInterrupt(PORTs Copy_uddPORT,PINs Copy_uddPIN)   // we can delete it and make enable in "GPIO_voidSetInterruptSense"
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    // Set IM (Enable)
    Local_pGPIO->IM  |= (1 << Copy_uddPIN);
}

void GPIO_voidMaskPinInterrupt(PORTs Copy_uddPORT,PINs Copy_uddPIN)
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    // Set IM (Enable)
    Local_pGPIO->IM  &= ~(1 << Copy_uddPIN);
}

void GPIO_voidClearPinInterruptStatus(PORTs Copy_uddPORT,PINs Copy_uddPIN)
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    // Clear interrupt status
    Local_pGPIO->ICR  |= (1 << Copy_uddPIN);
}

void GPIO_voidSetCallBackFunction(void(* Copy_Function)(void), PORTs Copy_uddPORT)
{
    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
    case PORTA: PortACallBackFunc = Copy_Function; break;
    case PORTB: PortBCallBackFunc = Copy_Function; break;
    case PORTC: PortCCallBackFunc = Copy_Function; break;
    case PORTD: PortDCallBackFunc = Copy_Function; break;
    case PORTE: PortECallBackFunc = Copy_Function; break;
    case PORTF: PortFCallBackFunc = Copy_Function; break;
    default:     return;   /* invalid port, bail before touching any register */
    }
}

u8 GPIO_u8GetInterruptPin(PORTs Copy_uddPORT)
{
    u8 i=0;
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     break;   /* invalid port, bail before touching any register */
    }

    u8 Local_u8PinNum = 0xFF; // Default value if no active interrupt is found

    // Read the Masked Interrupt Status (MIS) register and mask the lower 8 bits (Pins 0-7)
    u8 Local_u8MisValue = (Local_pGPIO->MIS) & 0xFF;

    // Iterate through all 8 pins to find the one that triggered the interrupt
    for (i = 0; i < 8; i++)
    {
        // Check if the interrupt flag for the current pin is active (set to 1)
        if (GET_BIT(Local_u8MisValue, i) == 1)
        {
            Local_u8PinNum = i; // Store the active pin number
            break;              // Exit the loop immediately once found
        }
    }

    return Local_u8PinNum;
}

//-------------------------------------
void GPIO_voidLock(PORTs Copy_uddPORT)   // any value to lock
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    // lock
    Local_pGPIO->LOCK = 0x1;
}
void GPIO_voidUnlock(PORTs Copy_uddPORT)  // 0x4C4F434B to unlock
{
    volatile GPIO_RegDef_t *Local_pGPIO;

    /* ---- Port classification ---- */
    switch (Copy_uddPORT) {
        case PORTA:  Local_pGPIO = GPIOA; break;
        case PORTB:  Local_pGPIO = GPIOB; break;
        case PORTC:  Local_pGPIO = GPIOC; break;
        case PORTD:  Local_pGPIO = GPIOD; break;
        case PORTE:  Local_pGPIO = GPIOE; break;
        case PORTF:  Local_pGPIO = GPIOF; break;
        default:     return;   /* invalid port, bail before touching any register */
    }

    // Unlock
    Local_pGPIO->LOCK = 0x4C4F434B;
}
void GPIO_voidCommitChanges(PORTs Copy_uddPORT,PINs Copy_uddPIN)
{
    volatile GPIO_RegDef_t *Local_pGPIO;

     /* ---- Port classification ---- */
     switch (Copy_uddPORT) {
         case PORTA:  Local_pGPIO = GPIOA; break;
         case PORTB:  Local_pGPIO = GPIOB; break;
         case PORTC:  Local_pGPIO = GPIOC; break;
         case PORTD:  Local_pGPIO = GPIOD; break;
         case PORTE:  Local_pGPIO = GPIOE; break;
         case PORTF:  Local_pGPIO = GPIOF; break;
         default:     return;   /* invalid port, bail before touching any register */
     }

     if((Copy_uddPORT == PORTC) && (Copy_uddPIN <= PIN3))
     {
         return;
     }

     // commit
     Local_pGPIO->CR |= (1 << Copy_uddPIN);
}

// supposed that i will use one interrupt in each port
void PortAISR(void)
{
	PortACallBackFunc();
}
void PortBISR(void)
{
	PortBCallBackFunc();
}
void PortCISR(void)
{
	PortCCallBackFunc();
}
void PortDISR(void)
{
	PortDCallBackFunc();
}
void PortEISR(void)
{
	PortECallBackFunc();
}
void PortFISR(void)
{
	PortFCallBackFunc();
}

