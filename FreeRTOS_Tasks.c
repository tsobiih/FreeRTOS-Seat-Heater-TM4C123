/*
 * FreeRTOS_Tasks.c
 *
 *  Seat Heater Control System - application layer (Tiva C TM4C123GH6PM + FreeRTOS)
 *
 *  Tasks (6 task functions, 8 instances):
 *   1. vButtonTask        (event-based, 2 instances) : waits on xButtonSem[seat] given by the GPIO ISR,
 *                                                     steps the heating level OFF->LOW->MEDIUM->HIGH->OFF,
 *                                                     records last level + timestamp (diagnostics, RAM).
 *   2. vTempMeasureTask   (periodic 100 ms)          : reads both sensors (ADC0 SS2), validates 5..40 C,
 *                                                     signals heater tasks and diagnostics.
 *   3. vHeaterControlTask (event-based, 2 instances) : computes heater intensity and drives the LEDs.
 *   4. vDiagnosticsTask   (event-based)              : logs sensor failures with GPTM timestamp (RAM),
 *                                                     drives the red error LEDs.
 *   5. vDisplayTask       (periodic 1000 ms)         : sends temperature, level and heater state over UART.
 *   6. vRunTimeReportTask (periodic 5000 ms)         : prints run-time measurements + diagnostics log.
 *
 *  Created on: Aug 30, 2026
 *      Author: tarek_sobih
 */

#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"
#include "semphr.h"

#include "std_types.h"
#include "STD_TYPES1.h"
#include "FreeRTOS_Tasks.h"
#include "GPIO_interface.h"
#include "UART_interface.h"
#include "NVIC/NVIC_interface.h"
#include "SYSCTRL/SYSCTRL_interface.h"
#include "ADC/ADC_interface.h"
#include "UART_Print.h"
#include "RunTime_Measurements.h"

/*===========================================================================
 *                         Shared objects
 *===========================================================================*/
SemaphoreHandle_t  xButtonSem[NUM_OF_SEATS];   /* ISR -> button task (event)          */
SemaphoreHandle_t  xSeatMutex[NUM_OF_SEATS];   /* protects g_Seat[seat]               */
SemaphoreHandle_t  xUartMutex;                 /* protects the UART (screen)          */
SemaphoreHandle_t  xDiagMutex;                 /* protects the diagnostics RAM records */
EventGroupHandle_t xSystemEvents;              /* temp / level / sensor fault events  */

SeatData_t          g_Seat[NUM_OF_SEATS];
DiagFailureRecord_t g_DiagFailureLog[DIAG_FAILURE_LOG_SIZE];
u8                  g_DiagFailureCount = 0;    /* total failures (log is circular) */
DiagLevelRecord_t   g_DiagLastLevel[NUM_OF_SEATS];

static u8 s_au8AdcChannels[NUM_OF_SEATS] = { DRV_TEMP_ADC_CHANNEL, PSG_TEMP_ADC_CHANNEL };

static const s16 s_as16DesiredTemp[4] = { 0, 25, 30, 35 };   /* indexed by HeatingLevel_t */

static const char * const s_apcLevelName[4]     = { "OFF", "LOW", "MEDIUM", "HIGH" };
static const char * const s_apcIntensityName[4] = { "OFF", "LOW (green)", "MEDIUM (blue)", "HIGH (cyan)" };
static const char * const s_apcSeatName[NUM_OF_SEATS] = { "DRIVER", "PASSENGER" };

/*===========================================================================
 *                         Hardware initialisation
 *===========================================================================*/
static void prvInitOutputPin(PORTs ePort, PINs ePin)
{
    GPIO_voidDisableAlternateFunction(ePort, ePin);
    GPIO_voidSetPinDirection(ePort, ePin, PIN_OUTPUT);
    GPIO_voidSetOutputPinconfig(ePort, ePin, DIGITAL, Two_mA);
    GPIO_voidSetPinValue(ePort, ePin, PIN_LOW);
}

static void prvInitButtonPin(PORTs ePort, PINs ePin)
{
    GPIO_voidDisableAlternateFunction(ePort, ePin);
    GPIO_voidSetPinDirection(ePort, ePin, PIN_INPUT);
    GPIO_voidSetInputPinconfig(ePort, ePin, DIGITAL, INPUT_PULLUP, Two_mA);
    /* masks, configures falling edge (press), clears pending flag, unmasks */
    GPIO_voidSetInterruptSense(ePort, ePin, Falling_Edge_Sensitive);
}

static void prvInitAdcPin(PORTs ePort, PINs ePin)
{
    GPIO_voidSetPinDirection(ePort, ePin, PIN_INPUT);
    GPIO_voidSetInputPinconfig(ePort, ePin, ANALOG, INPUT_FLOATING, Two_mA);
}

void prvSetupHardware(void)
{
    u8 i;

    /* keep interrupts off until the scheduler starts (vPortStartFirstTask enables them) */
    CORE_voidDisableExceptions();

    /* ---------- Clocks (system clock = 16 MHz PIOSC, default) ---------- */
    SYSCTRL_EnableClock(RCGC_PORTA);
    SYSCTRL_EnableClock(RCGC_PORTD);
    SYSCTRL_EnableClock(RCGC_PORTF);
    SYSCTRL_EnableClock(RCGC_UART0);
    SYSCTRL_EnableClock(RCGC_ADC0);
    SYSCTRL_EnableClock(RCGC_WTIMER0);

    /* ---------- GPTM (WTimer0, 0.1 ms tick) + run-time measurement module ---------- */
    RunTime_Init();

    /* ---------- UART0 (PA0 RX / PA1 TX) -> screen ---------- */
    GPIO_voidSelectAlternateFunction(UART_TX_PORT, UART_RX_PIN, GPIO_PA0_U0RX);
    GPIO_voidSelectAlternateFunction(UART_TX_PORT, UART_TX_PIN, GPIO_PA1_U0TX);
    GPIO_voidSetInputPinconfig(UART_TX_PORT, UART_RX_PIN, DIGITAL, INPUT_FLOATING, Two_mA);
    GPIO_voidSetOutputPinconfig(UART_TX_PORT, UART_TX_PIN, DIGITAL, Two_mA);
    Print_Init();

    /* ---------- Heater LEDs ---------- */
    prvInitOutputPin(DRV_HEATER_PORT, DRV_HEATER_GREEN_PIN);
    prvInitOutputPin(DRV_HEATER_PORT, DRV_HEATER_BLUE_PIN);
    prvInitOutputPin(PSG_HEATER_PORT, PSG_HEATER_GREEN_PIN);
    prvInitOutputPin(PSG_HEATER_PORT, PSG_HEATER_BLUE_PIN);

    /* ---------- Red error LEDs ---------- */
    prvInitOutputPin(DRV_ERR_LED_PORT, DRV_ERR_LED_PIN);
    prvInitOutputPin(PSG_ERR_LED_PORT, PSG_ERR_LED_PIN);

    /* ---------- Buttons (edge-triggered interrupts, no polling) ---------- */
    /* PF0 (SW2) is a locked NMI pin: unlock + commit before configuring it */
    GPIO_voidUnlock(PORTF);
    GPIO_voidCommitChanges(PORTF, PIN0);

    prvInitButtonPin(DRV_CONSOLE_BTN_PORT, DRV_CONSOLE_BTN_PIN);   /* PF4 - driver console        */
    prvInitButtonPin(DRV_WHEEL_BTN_PORT,   DRV_WHEEL_BTN_PIN);     /* PF0 - driver steering wheel */
    prvInitButtonPin(PSG_CONSOLE_BTN_PORT, PSG_CONSOLE_BTN_PIN);   /* PA5 - passenger console     */

    GPIO_voidSetCallBackFunction(PortF_ButtonsHandler, PORTF);
    GPIO_voidSetCallBackFunction(PortA_ButtonsHandler, PORTA);

    /* ISR priority must be numerically >= configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (5)
     * because the ISRs call FreeRTOS "FromISR" APIs */
    NVIC_voidSetInterruptPriority(INT_GPIOF, 5);
    NVIC_voidSetInterruptPriority(INT_GPIOA, 5);
    NVIC_voidInterruptEnable(INT_GPIOF);
    NVIC_voidInterruptEnable(INT_GPIOA);

    /* ---------- ADC0, sequencer 2: AIN7 (driver, PD0) then AIN6 (passenger, PD1) ---------- */
    prvInitAdcPin(DRV_TEMP_ADC_PORT, DRV_TEMP_ADC_PIN);
    prvInitAdcPin(PSG_TEMP_ADC_PORT, PSG_TEMP_ADC_PIN);
    ADC0_voidInit(SS2, s_au8AdcChannels, NUM_OF_SEATS);

    /* ---------- Application data ---------- */
    for (i = 0; i < NUM_OF_SEATS; i++)
    {
        g_Seat[i].Level       = LEVEL_OFF;
        g_Seat[i].CurrentTemp = 0;
        g_Seat[i].Intensity   = HEATER_OFF;
        g_Seat[i].SensorFault = 0;
        g_DiagLastLevel[i].Level     = LEVEL_OFF;
        g_DiagLastLevel[i].Timestamp = 0;
    }
}

/*===========================================================================
 *                         Helpers
 *===========================================================================*/
static void prvDriveHeaterLeds(u8 u8Seat, HeaterIntensity_t eIntensity)
{
    PinValue eGreen = ((eIntensity == HEATER_LOW)    || (eIntensity == HEATER_HIGH)) ? PIN_HIGH : PIN_LOW;
    PinValue eBlue  = ((eIntensity == HEATER_MEDIUM) || (eIntensity == HEATER_HIGH)) ? PIN_HIGH : PIN_LOW;

    if (u8Seat == SEAT_DRIVER)
    {
        GPIO_voidSetPinValue(DRV_HEATER_PORT, DRV_HEATER_GREEN_PIN, eGreen);
        GPIO_voidSetPinValue(DRV_HEATER_PORT, DRV_HEATER_BLUE_PIN,  eBlue);
    }
    else
    {
        GPIO_voidSetPinValue(PSG_HEATER_PORT, PSG_HEATER_GREEN_PIN, eGreen);
        GPIO_voidSetPinValue(PSG_HEATER_PORT, PSG_HEATER_BLUE_PIN,  eBlue);
    }
}

/*
 * Heater intensity decision (diff = desired - current):
 *   diff >  10        -> HIGH    (e.g. desired 35: below 25)
 *   5  < diff <= 10   -> MEDIUM  (25 .. 29)
 *   2 <= diff <= 5    -> LOW     (30 .. 33)
 *   0  < diff <  2    -> keep LOW if already heating, stay OFF if it was disabled
 *                        (hysteresis: re-enable only when temp drops to desired - 2)
 *   diff <= 0         -> OFF     (desired temperature reached)
 * Boundaries follow the project "Testing Scenario" (25 C -> medium, 30 C -> low,
 * 35 C -> off, 33 C -> low again).
 */
static HeaterIntensity_t prvComputeIntensity(const SeatData_t *pxSeat)
{
    s16 s16Diff;

    if ((pxSeat->Level == LEVEL_OFF) || (pxSeat->SensorFault != 0U))
    {
        return HEATER_OFF;
    }

    s16Diff = s_as16DesiredTemp[pxSeat->Level] - pxSeat->CurrentTemp;

    if (s16Diff <= 0)
    {
        return HEATER_OFF;
    }
    else if (s16Diff > 10)
    {
        return HEATER_HIGH;
    }
    else if (s16Diff > 5)
    {
        return HEATER_MEDIUM;
    }
    else if (s16Diff >= 2)
    {
        return HEATER_LOW;
    }
    else
    {
        return (pxSeat->Intensity == HEATER_OFF) ? HEATER_OFF : HEATER_LOW;
    }
}

/*===========================================================================
 *  Task 1: Button task (event-based, one instance per seat)
 *===========================================================================*/
void vButtonTask(void *pvParameters)
{
    const u8 u8Seat   = (u8)(u32)pvParameters;
    const u8 u8TaskId = (u8Seat == SEAT_DRIVER) ? TASK_ID_BTN_DRV : TASK_ID_BTN_PSG;
    const EventBits_t xLevelEvent = (u8Seat == SEAT_DRIVER) ? EV_LEVEL_CHANGED_DRV : EV_LEVEL_CHANGED_PSG;
    HeatingLevel_t eNewLevel;

    RunTime_SetCurrentTaskId(u8TaskId);

    for (;;)
    {
        (void)xSemaphoreTake(xButtonSem[u8Seat], portMAX_DELAY);

        RunTime_JobStart(u8TaskId);

        /* step the heating level */
        xSemaphoreTake(xSeatMutex[u8Seat], portMAX_DELAY);
        eNewLevel = (g_Seat[u8Seat].Level == LEVEL_HIGH) ? LEVEL_OFF
                                                          : (HeatingLevel_t)(g_Seat[u8Seat].Level + 1);
        g_Seat[u8Seat].Level = eNewLevel;
        xSemaphoreGive(xSeatMutex[u8Seat]);

        /* diagnostics: last heating level set by the user + timestamp (RAM) */
        xSemaphoreTake(xDiagMutex, portMAX_DELAY);
        g_DiagLastLevel[u8Seat].Level     = eNewLevel;
        g_DiagLastLevel[u8Seat].Timestamp = RunTime_GetTimestamp();
        xSemaphoreGive(xDiagMutex);

        /* let the heater task of this seat react immediately */
        xEventGroupSetBits(xSystemEvents, xLevelEvent);

        RunTime_JobEnd(u8TaskId);

        /* software debounce: ignore bounces that arrived while processing */
        vTaskDelay(pdMS_TO_TICKS(BUTTON_DEBOUNCE_MS));
        (void)xSemaphoreTake(xButtonSem[u8Seat], 0);
    }
}

/*===========================================================================
 *  Task 2: Temperature measurement (periodic 100 ms)
 *===========================================================================*/
void vTempMeasureTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    u16 au16Raw[NUM_OF_SEATS];
    s16 s16Temp;
    u8  u8Fault;
    u8  u8Seat;
    EventBits_t xEvents;

    (void)pvParameters;
    RunTime_SetCurrentTaskId(TASK_ID_TEMP);

    for (;;)
    {
        RunTime_JobStart(TASK_ID_TEMP);

        ADC0_voidStartConversionAndRead(SS2, au16Raw, NUM_OF_SEATS);

        xEvents = 0;
        for (u8Seat = 0; u8Seat < NUM_OF_SEATS; u8Seat++)
        {
            /* 0..4095 -> 0..45 C (rounded) */
            s16Temp = (s16)((((u32)(au16Raw[u8Seat] & 0xFFFU) * TEMP_FULL_SCALE_C) + (ADC_FULL_SCALE_COUNTS / 2U))
                            / ADC_FULL_SCALE_COUNTS);
            u8Fault = ((s16Temp < TEMP_SENSOR_MIN_VALID_C) || (s16Temp > TEMP_SENSOR_MAX_VALID_C)) ? 1U : 0U;

            xSemaphoreTake(xSeatMutex[u8Seat], portMAX_DELAY);
            if ((g_Seat[u8Seat].CurrentTemp != s16Temp) || (g_Seat[u8Seat].SensorFault != u8Fault))
            {
                xEvents |= (u8Seat == SEAT_DRIVER) ? EV_TEMP_UPDATED_DRV : EV_TEMP_UPDATED_PSG;
            }
            if ((u8Fault != 0U) && (g_Seat[u8Seat].SensorFault == 0U))
            {
                xEvents |= (u8Seat == SEAT_DRIVER) ? EV_SENSOR_FAULT_DRV : EV_SENSOR_FAULT_PSG;
            }
            else if ((u8Fault == 0U) && (g_Seat[u8Seat].SensorFault != 0U))
            {
                xEvents |= (u8Seat == SEAT_DRIVER) ? EV_SENSOR_RECOVER_DRV : EV_SENSOR_RECOVER_PSG;
            }
            g_Seat[u8Seat].CurrentTemp = s16Temp;
            g_Seat[u8Seat].SensorFault = u8Fault;
            xSemaphoreGive(xSeatMutex[u8Seat]);
        }

        if (xEvents != 0)
        {
            xEventGroupSetBits(xSystemEvents, xEvents);
        }

        RunTime_JobEnd(TASK_ID_TEMP);

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(TEMP_TASK_PERIOD_MS));
    }
}

/*===========================================================================
 *  Task 3: Heater control (event-based, one instance per seat)
 *===========================================================================*/
void vHeaterControlTask(void *pvParameters)
{
    const u8 u8Seat   = (u8)(u32)pvParameters;
    const u8 u8TaskId = (u8Seat == SEAT_DRIVER) ? TASK_ID_HEATER_DRV : TASK_ID_HEATER_PSG;
    HeaterIntensity_t eIntensity;

    RunTime_SetCurrentTaskId(u8TaskId);

    for (;;)
    {
        (void)xEventGroupWaitBits(xSystemEvents, EV_HEATER_TRIGGER(u8Seat),
                                  pdTRUE,  /* clear on exit */
                                  pdFALSE, /* any bit       */
                                  portMAX_DELAY);

        RunTime_JobStart(u8TaskId);

        xSemaphoreTake(xSeatMutex[u8Seat], portMAX_DELAY);
        eIntensity = prvComputeIntensity(&g_Seat[u8Seat]);
        g_Seat[u8Seat].Intensity = eIntensity;
        xSemaphoreGive(xSeatMutex[u8Seat]);

        /* the heater pins of a seat are only written by this task instance */
        prvDriveHeaterLeds(u8Seat, eIntensity);

        RunTime_JobEnd(u8TaskId);
    }
}

/*===========================================================================
 *  Task 4: Diagnostics (event-based)
 *===========================================================================*/
void vDiagnosticsTask(void *pvParameters)
{
    EventBits_t xBits;
    u8 u8Seat;
    s16 s16Temp;

    (void)pvParameters;
    RunTime_SetCurrentTaskId(TASK_ID_DIAG);

    for (;;)
    {
        xBits = xEventGroupWaitBits(xSystemEvents, EV_DIAG_ALL, pdTRUE, pdFALSE, portMAX_DELAY);

        RunTime_JobStart(TASK_ID_DIAG);

        for (u8Seat = 0; u8Seat < NUM_OF_SEATS; u8Seat++)
        {
            const EventBits_t xFault   = (u8Seat == SEAT_DRIVER) ? EV_SENSOR_FAULT_DRV   : EV_SENSOR_FAULT_PSG;
            const EventBits_t xRecover = (u8Seat == SEAT_DRIVER) ? EV_SENSOR_RECOVER_DRV : EV_SENSOR_RECOVER_PSG;
            const PORTs ePort = (u8Seat == SEAT_DRIVER) ? DRV_ERR_LED_PORT : PSG_ERR_LED_PORT;
            const PINs  ePin  = (u8Seat == SEAT_DRIVER) ? DRV_ERR_LED_PIN  : PSG_ERR_LED_PIN;

            if ((xBits & xFault) != 0)
            {
                xSemaphoreTake(xSeatMutex[u8Seat], portMAX_DELAY);
                s16Temp = g_Seat[u8Seat].CurrentTemp;
                xSemaphoreGive(xSeatMutex[u8Seat]);

                /* log the failure with its GPTM timestamp (RAM, circular buffer) */
                xSemaphoreTake(xDiagMutex, portMAX_DELAY);
                g_DiagFailureLog[g_DiagFailureCount % DIAG_FAILURE_LOG_SIZE].Seat      = u8Seat;
                g_DiagFailureLog[g_DiagFailureCount % DIAG_FAILURE_LOG_SIZE].Temp      = s16Temp;
                g_DiagFailureLog[g_DiagFailureCount % DIAG_FAILURE_LOG_SIZE].Timestamp = RunTime_GetTimestamp();
                if (g_DiagFailureCount < 255U)
                {
                    g_DiagFailureCount++;
                }
                xSemaphoreGive(xDiagMutex);

                GPIO_voidSetPinValue(ePort, ePin, PIN_HIGH);   /* inform the user */
            }

            if ((xBits & xRecover) != 0)
            {
                GPIO_voidSetPinValue(ePort, ePin, PIN_LOW);    /* sensor OK again */
            }
        }

        RunTime_JobEnd(TASK_ID_DIAG);
    }
}

/*===========================================================================
 *  Task 5: Display (periodic 1000 ms) - UART screen
 *===========================================================================*/
void vDisplayTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    SeatData_t axSnapshot[NUM_OF_SEATS];
    u8 u8Seat;

    (void)pvParameters;
    RunTime_SetCurrentTaskId(TASK_ID_DISPLAY);

    for (;;)
    {
        RunTime_JobStart(TASK_ID_DISPLAY);

        /* copy the shared data first, keep the seat mutexes for the shortest time */
        for (u8Seat = 0; u8Seat < NUM_OF_SEATS; u8Seat++)
        {
            xSemaphoreTake(xSeatMutex[u8Seat], portMAX_DELAY);
            axSnapshot[u8Seat] = g_Seat[u8Seat];
            xSemaphoreGive(xSeatMutex[u8Seat]);
        }

        xSemaphoreTake(xUartMutex, portMAX_DELAY);
        Print_String("---------------- t = ");
        Print_Tenths(RunTime_GetTimestamp());          /* GPTM ticks (0.1 ms) -> "ms.x" */
        Print_String(" ms ----------------");
        Print_NewLine();
        for (u8Seat = 0; u8Seat < NUM_OF_SEATS; u8Seat++)
        {
            Print_Padded(s_apcSeatName[u8Seat], 10);
            Print_String("| Temp: ");
            Print_Signed(axSnapshot[u8Seat].CurrentTemp);
            Print_String(" C | Level: ");
            Print_Padded(s_apcLevelName[axSnapshot[u8Seat].Level], 7);
            Print_String("| Heater: ");
            Print_Padded(s_apcIntensityName[axSnapshot[u8Seat].Intensity], 14);
            Print_String("| Sensor: ");
            Print_String((axSnapshot[u8Seat].SensorFault != 0U) ? "FAILURE (out of 5..40 C)" : "OK");
            Print_NewLine();
        }
        xSemaphoreGive(xUartMutex);

        RunTime_JobEnd(TASK_ID_DISPLAY);

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(DISPLAY_TASK_PERIOD_MS));
    }
}

/*===========================================================================
 *  Task 6: Run-time measurements + diagnostics report (periodic 5000 ms)
 *===========================================================================*/
void vRunTimeReportTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    DiagFailureRecord_t axLog[DIAG_FAILURE_LOG_SIZE];
    DiagLevelRecord_t   axLevel[NUM_OF_SEATS];
    u8 u8Count;
    u8 i;
    u8 u8First;
    u8 u8Entries;

    (void)pvParameters;
    RunTime_SetCurrentTaskId(TASK_ID_RUNTIME);

    for (;;)
    {
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(RUNTIME_TASK_PERIOD_MS));

        RunTime_JobStart(TASK_ID_RUNTIME);

        /* snapshot of the diagnostics records */
        xSemaphoreTake(xDiagMutex, portMAX_DELAY);
        u8Count = g_DiagFailureCount;
        for (i = 0; i < DIAG_FAILURE_LOG_SIZE; i++)
        {
            axLog[i] = g_DiagFailureLog[i];
        }
        for (i = 0; i < NUM_OF_SEATS; i++)
        {
            axLevel[i] = g_DiagLastLevel[i];
        }
        xSemaphoreGive(xDiagMutex);

        xSemaphoreTake(xUartMutex, portMAX_DELAY);

        RunTime_PrintReport();

        Print_String("Diagnostics (RAM):");
        Print_NewLine();
        for (i = 0; i < NUM_OF_SEATS; i++)
        {
            Print_String("  Last level set by user - ");
            Print_Padded(s_apcSeatName[i], 10);
            Print_String(": ");
            Print_Padded(s_apcLevelName[axLevel[i].Level], 7);
            Print_String(" at t = ");
            Print_Tenths(axLevel[i].Timestamp);
            Print_String(" ms");
            Print_NewLine();
        }
        Print_String("  Sensor failures logged: ");
        Print_Unsigned(u8Count);
        Print_NewLine();

        u8Entries = (u8Count > DIAG_FAILURE_LOG_SIZE) ? DIAG_FAILURE_LOG_SIZE : u8Count;
        u8First   = (u8Count > DIAG_FAILURE_LOG_SIZE) ? (u8)(u8Count % DIAG_FAILURE_LOG_SIZE) : 0U;
        for (i = 0; i < u8Entries; i++)
        {
            const DiagFailureRecord_t *pxRec = &axLog[(u8First + i) % DIAG_FAILURE_LOG_SIZE];
            Print_String("    #");
            Print_Unsigned((unsigned long)i + 1UL);
            Print_String(" ");
            Print_Padded(s_apcSeatName[pxRec->Seat], 10);
            Print_String(" sensor failure, reading = ");
            Print_Signed(pxRec->Temp);
            Print_String(" C at t = ");
            Print_Tenths(pxRec->Timestamp);
            Print_String(" ms");
            Print_NewLine();
        }
        Print_NewLine();

        xSemaphoreGive(xUartMutex);

        RunTime_JobEnd(TASK_ID_RUNTIME);
    }
}

/*===========================================================================
 *                         GPIO ISR callbacks
 *  Only give a semaphore (deferred interrupt processing) - minimal ISR time.
 *===========================================================================*/
void PortF_ButtonsHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    u8 u8Pin = GPIO_u8GetInterruptPin(PORTF);

    while (u8Pin != 0xFFU)
    {
        GPIO_voidClearPinInterruptStatus(PORTF, (PINs)u8Pin);

        if ((u8Pin == DRV_CONSOLE_BTN_PIN) || (u8Pin == DRV_WHEEL_BTN_PIN))
        {
            /* console button and steering-wheel button both control the driver seat */
            (void)xSemaphoreGiveFromISR(xButtonSem[SEAT_DRIVER], &xHigherPriorityTaskWoken);
        }
        u8Pin = GPIO_u8GetInterruptPin(PORTF);
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void PortA_ButtonsHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    u8 u8Pin = GPIO_u8GetInterruptPin(PORTA);

    while (u8Pin != 0xFFU)
    {
        GPIO_voidClearPinInterruptStatus(PORTA, (PINs)u8Pin);

        if (u8Pin == PSG_CONSOLE_BTN_PIN)
        {
            (void)xSemaphoreGiveFromISR(xButtonSem[SEAT_PASSENGER], &xHigherPriorityTaskWoken);
        }
        u8Pin = GPIO_u8GetInterruptPin(PORTA);
    }

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

/*===========================================================================
 *                         FreeRTOS hooks
 *===========================================================================*/
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    taskDISABLE_INTERRUPTS();
    for (;;);
}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for (;;);
}
