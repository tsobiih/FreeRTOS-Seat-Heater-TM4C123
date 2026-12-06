/*
 * main.c
 *
 *  Seat Heater Control System - Tiva C (TM4C123GH6PM) + FreeRTOS
 */

/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"
#include "semphr.h"

#include "STD_TYPES1.h"
#include "FreeRTOS_Tasks.h"
#include "RunTime_Measurements.h"

/* Stack sizes in words (1 word = 4 bytes) */
#define STACK_BUTTON        128
#define STACK_TEMP          128
#define STACK_HEATER        128
#define STACK_DIAG          128
#define STACK_DISPLAY       256
#define STACK_RUNTIME       384

static void prvCreateTask(TaskFunction_t pxCode, const char *pcName, u16 u16Stack,
                          void *pvParam, UBaseType_t uxPrio, u8 u8TaskId)
{
    BaseType_t xResult = xTaskCreate(pxCode, pcName, u16Stack, pvParam, uxPrio, NULL);
    configASSERT(xResult == pdPASS);
    RunTime_RegisterTask(u8TaskId, pcName);
}

int main(void)
{
    u8 i;

    /* Setup the hardware (clocks, GPIO, UART, ADC, GPTM, interrupts) */
    prvSetupHardware();

    /* ---------------- Kernel objects ---------------- */
    xSystemEvents = xEventGroupCreate();
    configASSERT(xSystemEvents != NULL);

    for (i = 0; i < NUM_OF_SEATS; i++)
    {
        xButtonSem[i] = xSemaphoreCreateBinary();   /* event: button pressed (given from ISR) */
        xSeatMutex[i] = xSemaphoreCreateMutex();    /* shared resource: seat data             */
        configASSERT((xButtonSem[i] != NULL) && (xSeatMutex[i] != NULL));
    }
    xUartMutex = xSemaphoreCreateMutex();           /* shared resource: UART / screen         */
    xDiagMutex = xSemaphoreCreateMutex();           /* shared resource: diagnostics RAM log   */
    configASSERT((xUartMutex != NULL) && (xDiagMutex != NULL));

    /* resources monitored by the lock-time measurement (trace hooks) */
    RunTime_RegisterResource(RT_RES_SEAT_DRV, (void *)xSeatMutex[SEAT_DRIVER],    "SeatDrv");
    RunTime_RegisterResource(RT_RES_SEAT_PSG, (void *)xSeatMutex[SEAT_PASSENGER], "SeatPsg");
    RunTime_RegisterResource(RT_RES_UART,     (void *)xUartMutex,                 "UART");
    RunTime_RegisterResource(RT_RES_DIAG,     (void *)xDiagMutex,                 "DiagLog");

    /* ---------------- Tasks ---------------- */
    prvCreateTask(vButtonTask,        "BtnDrv",    STACK_BUTTON,  (void *)SEAT_DRIVER,    PRIO_BUTTON_TASK,  TASK_ID_BTN_DRV);
    prvCreateTask(vButtonTask,        "BtnPsg",    STACK_BUTTON,  (void *)SEAT_PASSENGER, PRIO_BUTTON_TASK,  TASK_ID_BTN_PSG);
    prvCreateTask(vTempMeasureTask,   "TempMeas",  STACK_TEMP,    NULL,                   PRIO_TEMP_TASK,    TASK_ID_TEMP);
    prvCreateTask(vHeaterControlTask, "HeaterDrv", STACK_HEATER,  (void *)SEAT_DRIVER,    PRIO_HEATER_TASK,  TASK_ID_HEATER_DRV);
    prvCreateTask(vHeaterControlTask, "HeaterPsg", STACK_HEATER,  (void *)SEAT_PASSENGER, PRIO_HEATER_TASK,  TASK_ID_HEATER_PSG);
    prvCreateTask(vDiagnosticsTask,   "Diag",      STACK_DIAG,    NULL,                   PRIO_DIAG_TASK,    TASK_ID_DIAG);
    prvCreateTask(vDisplayTask,       "Display",   STACK_DISPLAY, NULL,                   PRIO_DISPLAY_TASK, TASK_ID_DISPLAY);
    prvCreateTask(vRunTimeReportTask, "RunTime",   STACK_RUNTIME, NULL,                   PRIO_RUNTIME_TASK, TASK_ID_RUNTIME);

    /* Now all the tasks have been created - start the scheduler. */
    vTaskStartScheduler();

    /* Should never reach here! If you do then there was not enough heap
     * available for the idle task to be created. */
    for (;;);
}
