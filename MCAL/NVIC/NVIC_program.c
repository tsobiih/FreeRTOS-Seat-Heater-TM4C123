/*
 * NVIC_program.c
 *
 *  Created on: Jul 14, 2026
 *      Author: tarek_sobih
 */

#include "BIT_MATH.h"
#include "STD_TYPES1.h"
#include "NVIC_config.h"
#include "NVIC_interface.h"
#include "NVIC_registers.h"
#include "NVIC_private.h"
#include <stddef.h>

static void (* HardFaultCallBackFunc) (void) = NULL;
static void (* BusFaultCallBackFunc) (void) = NULL;
static void (* MemoryFaultCallBackFunc) (void) = NULL;
static void (* UsageFaultCallBackFunc) (void) = NULL;
static void (* SVCallBackFunc) (void) = NULL;
static void (* PendSVCallBackFunc) (void) = NULL;

/*********************************************************************
 * Service Name: CORE_voidEnableExceptions
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to enable global interrupts and exceptions by clearing the I-bit in the PRIMASK register (CPSIE I).
**********************************************************************/
void CORE_voidEnableExceptions(void)
{
    __asm volatile (" CPSIE I ");
}


/*********************************************************************
 * Service Name: CORE_voidDisableExceptions
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to disable global interrupts and exceptions by setting the I-bit in the PRIMASK register (CPSID I).
**********************************************************************/
void CORE_voidDisableExceptions(void)
{
    __asm volatile (" CPSID I ");
}


/*********************************************************************
 * Service Name: CORE_voidEnableFault
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to enable fault exceptions by clearing the F-bit in the FAULTMASK register (CPSIE F).
**********************************************************************/
void CORE_voidEnableFault(void)
{
    __asm volatile (" CPSIE F ");
}


/*********************************************************************
 * Service Name: CORE_voidDisableFault
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to disable fault exceptions by setting the F-bit in the FAULTMASK register (CPSID F).
**********************************************************************/
void CORE_voidDisableFault(void)
{
    __asm volatile (" CPSID F ");
}


/*********************************************************************
 * Service Name: CORE_voidGenerateSVCall
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to trigger a Supervisor Call (SVCall) exception using the SVC instruction.
**********************************************************************/
void CORE_voidGenerateSVCall(void)
{
    __asm volatile (" SVC #0 ");
}


/*********************************************************************
 * Service Name: CORE_voidPrivilegeLeve
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_uddtPrivilegeLeve - The desired privilege level to be set in the CONTROL register.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to switch the core privilege level (Privileged/Unprivileged) by modifying the CONTROL register.
**********************************************************************/
void CORE_voidPrivilegeLeve(Privilege_Leve_t Copy_uddtPrivilegeLeve)
{
    __asm volatile (" MOV R1, R0 ");
    __asm volatile (" MRS R2, CONTROL ");
    __asm volatile (" ORR R2, R2, R1 ");
    __asm volatile (" MSR CONTROL, R2 ");
}


/*********************************************************************
 * Service Name: CORE_voidSetSVCallBackFunction
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_Function - Pointer to the application callback function to be executed during an SVCall.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the callback function for the SVCall exception handler.
**********************************************************************/
void CORE_voidSetSVCallBackFunction(void (*Copy_Function)(void))
{
    SVCallBackFunc = Copy_Function;
}


/*********************************************************************
 * Service Name: CORE_voidSetHardFaultCallBackFunction
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_Function - Pointer to the application callback function to be executed during a Hard Fault.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the callback function for the Hard Fault exception handler.
**********************************************************************/
void CORE_voidSetHardFaultCallBackFunction(void (*Copy_Function)(void))
{
    HardFaultCallBackFunc = Copy_Function;
}


/*********************************************************************
 * Service Name: CORE_voidSetBasePriority
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_u8Priority - The base priority level threshold.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the BASEPRI register, masking all interrupts with a priority lower than the specified value.
**********************************************************************/
void CORE_voidSetBasePriority(u8 Copy_u8Priority)
{
    __asm volatile (" AND R0, R0, #0x07 ");
    __asm volatile (" LSL R0, R0, #5 ");
    __asm volatile (" MSR BASEPRI, R0 ");
}


/*********************************************************************
 * Service Name: NVIC_voidInterruptEnable
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_uddIntNum - Number of the IRQ from the target vector table.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to enable the Interrupt request for a specific peripheral IRQ in the NVIC EN registers.
**********************************************************************/
void NVIC_voidInterruptEnable(InterruptNumber_t Copy_uddIntNum)
{
    NVIC->EN[Copy_uddIntNum / 32] |= (1U << (Copy_uddIntNum % 32));
}


/*********************************************************************
 * Service Name: NVIC_voidInterruptDisable
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_uddIntNum - Number of the IRQ from the target vector table.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to disable the Interrupt request for a specific peripheral IRQ in the NVIC DIS registers.
**********************************************************************/
void NVIC_voidInterruptDisable(InterruptNumber_t Copy_uddIntNum)
{
    NVIC->DIS[Copy_uddIntNum / 32] |= (1U << (Copy_uddIntNum % 32));
}


/*********************************************************************
 * Service Name: NVIC_voidInterruptPend
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_uddIntNum - Number of the IRQ from the target vector table.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to manually set the pending state of a specific peripheral IRQ in the NVIC PEND registers.
**********************************************************************/
void NVIC_voidInterruptPend(InterruptNumber_t Copy_uddIntNum)
{
    NVIC->PEND[Copy_uddIntNum / 32] |= (1U << (Copy_uddIntNum % 32));
}


/*********************************************************************
 * Service Name: NVIC_voidInterruptUnpend
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_uddIntNum - Number of the IRQ from the target vector table.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to clear the pending state of a specific peripheral IRQ in the NVIC UNPEND registers.
**********************************************************************/
void NVIC_voidInterruptUnpend(InterruptNumber_t Copy_uddIntNum)
{
    NVIC->UNPEND[Copy_uddIntNum / 32] |= (1U << (Copy_uddIntNum % 32));
}


/*********************************************************************
 * Service Name: NVIC_u8GetInterruptActiveStatus
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): Copy_uddIntNum - Number of the IRQ from the target vector table.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: u8 - Active status (1 if active, 0 if not active).
 * Description: Function to read the active state of a specific peripheral IRQ from the NVIC ACTIVE registers.
**********************************************************************/
u8 NVIC_u8GetInterruptActiveStatus(InterruptNumber_t Copy_uddIntNum)
{
    return GET_BIT(NVIC->ACTIVE[Copy_uddIntNum / 32], Copy_uddIntNum % 32);
}


/*********************************************************************
 * Service Name: NVIC_voidSetInterruptPriority
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_uddIntNum - Number of the IRQ from the target vector table.
 *                  Copy_u8Priority - The priority level to be assigned (0 to 7).
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the priority level for a specific peripheral interrupt in the NVIC PRI registers.
**********************************************************************/
void NVIC_voidSetInterruptPriority(InterruptNumber_t Copy_uddIntNum, u8 Copy_u8Priority)
{
    u32 InterruptBit = 8*Copy_uddIntNum + 5;
    NVIC->PRI[InterruptBit / 32] &= ~(7 << (InterruptBit % 32));
    NVIC->PRI[InterruptBit / 32] |= ((Copy_u8Priority & _3_BITS_MASK) << (InterruptBit % 32));
}


/*********************************************************************
 * Service Name: NVIC_voidSoftwareInterruptTrigger
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_u8IntID - Number of the IRQ to be triggered.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to trigger a software interrupt for a specific IRQ using the NVIC SWTRIG register.
**********************************************************************/
void NVIC_voidSoftwareInterruptTrigger(u8 Copy_u8IntID)
{
    NVIC->SWTRIG = Copy_u8IntID;
}


/*********************************************************************
 * Service Name: SCB_voidNMIPend
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to pend a Non-Maskable Interrupt (NMI) via the SCB INTCTRL register.
**********************************************************************/
void SCB_voidNMIPend(void)
{
    SCB->INTCTRL |= (1U << 31);
}


/*********************************************************************
 * Service Name: SCB_voidPendingPendSV
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the PendSV exception pending status via the SCB INTCTRL register.
**********************************************************************/
void SCB_voidPendingPendSV(void)
{
    SCB->INTCTRL |= (1U << 28);
}


/*********************************************************************
 * Service Name: SCB_voidUnpendingPendSV
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to clear the PendSV exception pending status via the SCB INTCTRL register.
**********************************************************************/
void SCB_voidUnpendingPendSV(void)
{
    SCB->INTCTRL |= (1U << 27);
}


/*********************************************************************
 * Service Name: SCB_voidPendSysTickException
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the SysTick exception pending status via the SCB INTCTRL register.
**********************************************************************/
void SCB_voidPendSysTickException(void)
{
    SCB->INTCTRL |= (1U << 26);
}


/*********************************************************************
 * Service Name: SCB_voidUnpendSysTickException
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to clear the SysTick exception pending status via the SCB INTCTRL register.
**********************************************************************/
void SCB_voidUnpendSysTickException(void)
{
    SCB->INTCTRL |= (1U << 25);
}


/*********************************************************************
 * Service Name: SCB_u8GetInterruptPendingStatus
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: u8 - 1 if there is a pending interrupt, 0 otherwise.
 * Description: Function to check if any interrupt is currently pending in the system.
**********************************************************************/
u8 SCB_u8GetInterruptPendingStatus(void)
{
    return GET_BIT(SCB->INTCTRL,22);
}


/*********************************************************************
 * Service Name: SCB_u8GetPendingException
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: u8 - The exception number of the highest priority pending exception.
 * Description: Function to get the exception number of the highest priority pending exception from the SCB INTCTRL register.
**********************************************************************/
u8 SCB_u8GetPendingException(void)
{
    return ((SCB->INTCTRL >> 12) & _8_BITS_MASK);
}


/*********************************************************************
 * Service Name: SCB_u8GetActiveException
 * Sync/Async: Synchronous
 * Reentrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: u8 - The exception number of the currently active exception.
 * Description: Function to get the exception number of the currently active exception from the SCB INTCTRL register.
**********************************************************************/
u8 SCB_u8GetActiveException(void)
{
    return ((SCB->INTCTRL) & _8_BITS_MASK);
}


/*********************************************************************
 * Service Name: SCB_voidResetSystem
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to trigger a software system reset (SYSRESREQ) via the SCB APINT register.
**********************************************************************/
void SCB_voidResetSystem(void)
{
    SCB->APINT |= (1 << 2);
}


/*********************************************************************
 * Service Name: SCB_voidEnableDivideByZero
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to configure the system to ignore divide-by-zero operations (returns quotient 0) via SCB CFGCTRL.
**********************************************************************/
void SCB_voidEnableDivideByZero(void)
{
    SCB->CFGCTRL &= ~(1 << 4);
}


/*********************************************************************
 * Service Name: SCB_voidDisableDivideByZero
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to configure the system to trap on divide-by-zero operations (Usage Fault) via SCB CFGCTRL.
**********************************************************************/
void SCB_voidDisableDivideByZero(void)
{
    SCB->CFGCTRL |= (1 << 4);
}


/*********************************************************************
 * Service Name: SCB_voidEnableUnalignment
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to configure the system to allow unaligned memory accesses without generating a fault.
**********************************************************************/
void SCB_voidEnableUnalignment(void)
{
    SCB->CFGCTRL &= ~(1 << 3);
}


/*********************************************************************
 * Service Name: SCB_voidDisableUnalignment
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to configure the system to trap on unaligned memory accesses (Usage Fault).
**********************************************************************/
void SCB_voidDisableUnalignment(void)
{
    SCB->CFGCTRL |= (1 << 3);
}


/*********************************************************************
 * Service Name: SCB_voidEnableUnprivilegedSWTrigger
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to allow unprivileged software to trigger interrupts via the NVIC SWTRIG register.
**********************************************************************/
void SCB_voidEnableUnprivilegedSWTrigger(void)
{
    SCB->CFGCTRL |= (1 << 1);
}


/*********************************************************************
 * Service Name: SCB_voidDisableUnprivilegedSWTrigger
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to prevent unprivileged software from triggering interrupts via the NVIC SWTRIG register.
**********************************************************************/
void SCB_voidDisableUnprivilegedSWTrigger(void)
{
    SCB->CFGCTRL &= ~(1 << 1);
}


/*********************************************************************
 * Service Name: SCB_voidSetExceptionPriority
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_enExceptionType - Enum specifying the target system exception.
 *                  Copy_u8Priority - The priority level to be assigned.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the priority level for specific System Control Block (SCB) exceptions.
**********************************************************************/
void SCB_voidSetExceptionPriority(SCB_ExceptionType_t Copy_enExceptionType, u8 Copy_u8Priority)
{
    switch (Copy_enExceptionType)
    {
        case SCB_USAGE_FAULT:
            SCB->SYSPRI1 &= ~(_3_BITS_MASK << 21);
            SCB->SYSPRI1 |=  ((Copy_u8Priority & _3_BITS_MASK) << 21);
            break;

        case SCB_BUS_FAULT:
            SCB->SYSPRI1 &= ~(_3_BITS_MASK << 13);
            SCB->SYSPRI1 |=  ((Copy_u8Priority & _3_BITS_MASK) << 13);
            break;

        case SCB_MEMORY_MANAGEMENT_FAULT:
            SCB->SYSPRI1 &= ~(_3_BITS_MASK << 5);
            SCB->SYSPRI1 |=  ((Copy_u8Priority & _3_BITS_MASK) << 5);
            break;

        case SCB_SV_CALL:
            SCB->SYSPRI2 &= ~(_3_BITS_MASK << 29);
            SCB->SYSPRI2 |=  ((Copy_u8Priority & _3_BITS_MASK) << 29);
            break;

        case SCB_PEND_SV:
            SCB->SYSPRI3 &= ~(_3_BITS_MASK << 21);
            SCB->SYSPRI3 |=  ((Copy_u8Priority & _3_BITS_MASK) << 21);
            break;

        case SCB_SYSTICK:
            SCB->SYSPRI3 &= ~(_3_BITS_MASK << 29);
            SCB->SYSPRI3 |=  ((Copy_u8Priority & _3_BITS_MASK) << 29);
            break;

        default:
           break;
    }
}


/*********************************************************************
 * Service Name: SCB_voidSetPendSVCallBackFunction
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_Function - Pointer to the application callback function for PendSV.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to set the callback function for the PendSV exception handler.
**********************************************************************/
void SCB_voidSetPendSVCallBackFunction(void (*Copy_Function)(void))
{
    PendSVCallBackFunc = Copy_Function;
}


/*********************************************************************
 * Service Name: SCB_voidEnableException
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_enExceptionType - Enum specifying the target system exception to enable.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to enable specific core system exceptions (Usage Fault, Bus Fault, Memory Management Fault).
**********************************************************************/
void SCB_voidEnableException(SCB_ExceptionType_t Copy_enExceptionType)
{
    switch (Copy_enExceptionType)
    {
        case SCB_USAGE_FAULT:
            SCB->SYSHNDCTRL |= (1 << 18);
            break;

        case SCB_BUS_FAULT:
            SCB->SYSHNDCTRL |= (1 << 17);
            break;

        case SCB_MEMORY_MANAGEMENT_FAULT:
            SCB->SYSHNDCTRL |= (1 << 16);
            break;

        default:
            break;
    }
}


/*********************************************************************
 * Service Name: SCB_voidDisableException
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): Copy_enExceptionType - Enum specifying the target system exception to disable.
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to disable specific core system exceptions (Usage Fault, Bus Fault, Memory Management Fault).
**********************************************************************/
void SCB_voidDisableException(SCB_ExceptionType_t Copy_enExceptionType)
{
    switch (Copy_enExceptionType)
    {
        case SCB_USAGE_FAULT:
            SCB->SYSHNDCTRL &= ~(1 << 18);
            break;

        case SCB_BUS_FAULT:
            SCB->SYSHNDCTRL &= ~(1 << 17);
            break;

        case SCB_MEMORY_MANAGEMENT_FAULT:
            SCB->SYSHNDCTRL &= ~(1 << 16);
            break;

        default:
            break;
    }
}


/*********************************************************************
 * Service Name: SCB_u32GetMemManageFaultAddress
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: u32 - Memory Management Fault Address, or 0 if flag is not set.
 * Description: Function to read the address that caused a Memory Management Fault and clear the corresponding MMARV flag.
**********************************************************************/
u32 SCB_u32GetMemManageFaultAddress(void)
{
    u32 Local_u32MemoryAddress = SCB->MMADDR;
    if (GET_BIT(SCB->FAULTSTAT, 7))
    {
        SCB->FAULTSTAT |= (1 << 7);
        return Local_u32MemoryAddress;
    }
    return 0;
}


/*********************************************************************
 * Service Name: SCB_u32GetBusFaultAddress
 * Sync/Async: Synchronous
 * Reentrancy: Non-reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: u32 - Bus Fault Address, or 0 if flag is not set.
 * Description: Function to read the address that caused a Bus Fault and clear the corresponding BFARV flag.
**********************************************************************/
u32 SCB_u32GetBusFaultAddress(void)
{
    u32 Local_u32FaultAddress = SCB->FAULTADDR;
    if (GET_BIT(SCB->FAULTSTAT, 15))
    {
        SCB->FAULTSTAT |= (1 << 15);
        return Local_u32FaultAddress;
    }
    return 0;
}

u32 SCB_u32GetConfigurableFaultStatus(void)
{
    // Future Works
    return 0;
}

u32 SCB_u32GetHardFaultStatus(void)
{
    // Future Works
    return 0;
}

void SCB_voidSetUsageFaultCallBackFunction(void (*Copy_Function)(void))
{
    UsageFaultCallBackFunc = Copy_Function;
}
void SCB_voidSetBusFaultCallBackFunction(void (*Copy_Function)(void))
{
    BusFaultCallBackFunc = Copy_Function;
}
void SCB_voidSetMemoryFaultCallBackFunction(void (*Copy_Function)(void))
{
    MemoryFaultCallBackFunc = Copy_Function;
}

void HardFaultISR(void)
{
    if (HardFaultCallBackFunc != NULL)
    {
        HardFaultCallBackFunc();
    }
    // don't forget flags
    // there is no recovery or know the fault state
    while(1);
}

void BusFaultISR(void)
{
    if (BusFaultCallBackFunc != NULL)
    {
        BusFaultCallBackFunc();
    }
    // don't forget flags
    // there is no recovery or know the fault state
    while(1);
}
void MemoryFaultISR(void)
{
    if (MemoryFaultCallBackFunc != NULL)
    {
        MemoryFaultCallBackFunc();
    }
    // don't forget flags
    // there is no recovery or know the fault state
    while(1);
}
void UsageFaultISR(void)
{
    if (UsageFaultCallBackFunc != NULL)
    {
        UsageFaultCallBackFunc();
    }
    // don't forget flags
    // there is no recovery or know the fault state
    while(1);
}

void SVCallISR(void)
{
    if (SVCallBackFunc != NULL)
    {
        SVCallBackFunc();
    }
}

extern void PendSVISR(void)
{
    if (PendSVCallBackFunc != NULL)
    {
        PendSVCallBackFunc();
    }
}
