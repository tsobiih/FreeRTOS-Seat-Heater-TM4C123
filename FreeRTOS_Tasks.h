/*
 * FreeRTOS_Tasks.h
 *
 *  Seat Heater Control System - application layer (Tiva C TM4C123GH6PM + FreeRTOS)
 *
 *  Created on: Aug 30, 2026
 *      Author: tarek_sobih
 */

#ifndef FREERTOS_TASKS_H_
#define FREERTOS_TASKS_H_

#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"
#include "semphr.h"

#include "STD_TYPES1.h"

/*===========================================================================
 *                         Hardware pin mapping
 *  NOTE: TM4C123GH6PM Port F has pins PF0..PF4 only (PF5..PF7 do not exist).
 *===========================================================================*/

/* ---------------- Driver seat ---------------- */
#define DRV_CONSOLE_BTN_PORT        PORTF       /* SW1 on the LaunchPad  */
#define DRV_CONSOLE_BTN_PIN         PIN4
#define DRV_WHEEL_BTN_PORT          PORTF       /* SW2 on the LaunchPad (locked pin -> unlocked in init) */
#define DRV_WHEEL_BTN_PIN           PIN0

#define DRV_HEATER_PORT             PORTF       /* On-board RGB LED */
#define DRV_HEATER_GREEN_PIN        PIN3
#define DRV_HEATER_BLUE_PIN         PIN2

#define DRV_ERR_LED_PORT            PORTD       /* External red LED */
#define DRV_ERR_LED_PIN             PIN5

#define DRV_TEMP_ADC_PORT           PORTD       /* Potentiometer -> AIN7 (PD0) */
#define DRV_TEMP_ADC_PIN            PIN0
#define DRV_TEMP_ADC_CHANNEL        7

/* ---------------- Passenger seat ---------------- */
#define PSG_CONSOLE_BTN_PORT        PORTA       /* External button (pull-up, active low) */
#define PSG_CONSOLE_BTN_PIN         PIN5

#define PSG_HEATER_PORT             PORTA       /* External green & blue LEDs */
#define PSG_HEATER_GREEN_PIN        PIN6
#define PSG_HEATER_BLUE_PIN         PIN7

#define PSG_ERR_LED_PORT            PORTD       /* External red LED */
#define PSG_ERR_LED_PIN             PIN6

#define PSG_TEMP_ADC_PORT           PORTD       /* Potentiometer -> AIN6 (PD1) */
#define PSG_TEMP_ADC_PIN            PIN1
#define PSG_TEMP_ADC_CHANNEL        6

/* ---------------- Screen (UART0 -> PC terminal, 115200 8N1) ---------------- */
#define UART_TX_PORT                PORTA
#define UART_RX_PIN                 PIN0
#define UART_TX_PIN                 PIN1

/*===========================================================================
 *                         System parameters
 *===========================================================================*/
#define NUM_OF_SEATS                2
#define SEAT_DRIVER                 0
#define SEAT_PASSENGER              1

#define TEMP_SENSOR_MIN_VALID_C     5
#define TEMP_SENSOR_MAX_VALID_C     40
#define TEMP_FULL_SCALE_C           45          /* 0V..3.3V  ->  0..45 C */
#define ADC_FULL_SCALE_COUNTS       4095        /* 12-bit ADC */

#define TEMP_TASK_PERIOD_MS         100
#define DISPLAY_TASK_PERIOD_MS      1000
#define RUNTIME_TASK_PERIOD_MS      5000
#define BUTTON_DEBOUNCE_MS          50

#define DIAG_FAILURE_LOG_SIZE       16

/*===========================================================================
 *                         Event group bits
 *===========================================================================*/
#define EV_TEMP_UPDATED_DRV         (1UL << 0)  /* new / changed reading (driver)       */
#define EV_TEMP_UPDATED_PSG         (1UL << 1)  /* new / changed reading (passenger)    */
#define EV_LEVEL_CHANGED_DRV        (1UL << 2)  /* user changed driver heating level    */
#define EV_LEVEL_CHANGED_PSG        (1UL << 3)  /* user changed passenger heating level */
#define EV_SENSOR_FAULT_DRV         (1UL << 4)  /* driver sensor went out of range      */
#define EV_SENSOR_FAULT_PSG         (1UL << 5)
#define EV_SENSOR_RECOVER_DRV       (1UL << 6)  /* driver sensor back to valid range    */
#define EV_SENSOR_RECOVER_PSG       (1UL << 7)

#define EV_HEATER_TRIGGER(seat)     ((seat) == SEAT_DRIVER ? (EV_TEMP_UPDATED_DRV | EV_LEVEL_CHANGED_DRV) \
                                                           : (EV_TEMP_UPDATED_PSG | EV_LEVEL_CHANGED_PSG))
#define EV_DIAG_ALL                 (EV_SENSOR_FAULT_DRV | EV_SENSOR_FAULT_PSG | \
                                     EV_SENSOR_RECOVER_DRV | EV_SENSOR_RECOVER_PSG)

/*===========================================================================
 *                         Types
 *===========================================================================*/
typedef enum
{
    LEVEL_OFF = 0,
    LEVEL_LOW,          /* desired 25 C */
    LEVEL_MEDIUM,       /* desired 30 C */
    LEVEL_HIGH          /* desired 35 C */
} HeatingLevel_t;

typedef enum
{
    HEATER_OFF = 0,
    HEATER_LOW,         /* green */
    HEATER_MEDIUM,      /* blue  */
    HEATER_HIGH         /* cyan = green + blue */
} HeaterIntensity_t;

/* Per-seat shared data (protected by xSeatMutex[seat]) */
typedef struct
{
    HeatingLevel_t    Level;
    s16               CurrentTemp;      /* last measured value in C (may be out of range) */
    HeaterIntensity_t Intensity;
    u8                SensorFault;      /* 1 -> reading outside 5..40 C */
} SeatData_t;

/* Diagnostics records kept in RAM (protected by xDiagMutex) */
typedef struct
{
    u8  Seat;
    s16 Temp;                           /* invalid reading that caused the failure */
    u32 Timestamp;                      /* GPTM ticks, 1 tick = 0.1 ms             */
} DiagFailureRecord_t;

typedef struct
{
    HeatingLevel_t Level;
    u32            Timestamp;           /* GPTM ticks, 1 tick = 0.1 ms */
} DiagLevelRecord_t;

/*===========================================================================
 *                         Task identifiers (application task tags)
 *  Used by the run-time measurement trace hooks. 0 is reserved for IDLE.
 *===========================================================================*/
#define TASK_ID_IDLE                0
#define TASK_ID_BTN_DRV             1
#define TASK_ID_BTN_PSG             2
#define TASK_ID_TEMP                3
#define TASK_ID_HEATER_DRV          4
#define TASK_ID_HEATER_PSG          5
#define TASK_ID_DIAG                6
#define TASK_ID_DISPLAY             7
#define TASK_ID_RUNTIME             8
#define TASK_ID_COUNT               9

/*===========================================================================
 *                         Task priorities
 *===========================================================================*/
#define PRIO_BUTTON_TASK            4
#define PRIO_TEMP_TASK              3
#define PRIO_DIAG_TASK              3
#define PRIO_HEATER_TASK            2
#define PRIO_DISPLAY_TASK           1
#define PRIO_RUNTIME_TASK           1

/*===========================================================================
 *                         Shared objects (created in main)
 *===========================================================================*/
extern SemaphoreHandle_t  xButtonSem[NUM_OF_SEATS];
extern SemaphoreHandle_t  xSeatMutex[NUM_OF_SEATS];
extern SemaphoreHandle_t  xUartMutex;
extern SemaphoreHandle_t  xDiagMutex;
extern EventGroupHandle_t xSystemEvents;

extern SeatData_t          g_Seat[NUM_OF_SEATS];
extern DiagFailureRecord_t g_DiagFailureLog[DIAG_FAILURE_LOG_SIZE];
extern u8                  g_DiagFailureCount;
extern DiagLevelRecord_t   g_DiagLastLevel[NUM_OF_SEATS];

/*===========================================================================
 *                         API
 *===========================================================================*/
void prvSetupHardware(void);

/* FreeRTOS tasks (6 task functions, 8 task instances) */
void vButtonTask(void *pvParameters);           /* event-based, 2 instances (driver/passenger) */
void vTempMeasureTask(void *pvParameters);      /* periodic 100 ms                              */
void vHeaterControlTask(void *pvParameters);    /* event-based, 2 instances (driver/passenger) */
void vDiagnosticsTask(void *pvParameters);      /* event-based                                  */
void vDisplayTask(void *pvParameters);          /* periodic 1000 ms                             */
void vRunTimeReportTask(void *pvParameters);    /* periodic 5000 ms                             */

/* GPIO interrupt callbacks */
void PortF_ButtonsHandler(void);
void PortA_ButtonsHandler(void);

#endif /* FREERTOS_TASKS_H_ */
