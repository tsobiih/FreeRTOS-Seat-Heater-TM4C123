/*
 * RunTime_Measurements.h
 *
 *  Manual run-time measurements based on the GPTM (WTimer0, 1 tick = 0.1 ms):
 *   - Execution time of every task (total, per job average and worst case)
 *   - CPU load
 *   - Resource (mutex) lock time per task for every resource
 *
 *  The measurements are fed by FreeRTOS trace hook macros defined in FreeRTOSConfig.h:
 *   traceTASK_SWITCHED_IN / traceTASK_SWITCHED_OUT -> task execution time
 *   traceQUEUE_RECEIVE (mutex take) / traceQUEUE_SEND (mutex give) -> lock time
 *
 *  NOTE: This header is included from FreeRTOSConfig.h, so it must only use basic C types.
 */

#ifndef RUNTIME_MEASUREMENTS_H_
#define RUNTIME_MEASUREMENTS_H_

#define RT_MAX_TASKS        10
#define RT_MAX_RESOURCES    4

/* Resource indices */
#define RT_RES_SEAT_DRV     0
#define RT_RES_SEAT_PSG     1
#define RT_RES_UART         2
#define RT_RES_DIAG         3

/* Called from the trace hooks (scheduler / kernel context) */
void RunTime_TaskSwitchedIn(unsigned long ulTaskTag);
void RunTime_TaskSwitchedOut(unsigned long ulTaskTag);
void RunTime_ObjectTaken(void *pvObject);
void RunTime_ObjectGiven(void *pvObject);

/* Called from the application */
void          RunTime_Init(void);
void          RunTime_RegisterResource(unsigned char ucResId, void *pvMutex, const char *pcName);
void          RunTime_RegisterTask(unsigned char ucTaskId, const char *pcName);
void          RunTime_SetCurrentTaskId(unsigned char ucTaskId);  /* call once at the start of each task */
void          RunTime_JobStart(unsigned char ucTaskId);
void          RunTime_JobEnd(unsigned char ucTaskId);
void          RunTime_PrintReport(void);   /* caller must own the UART mutex */
unsigned long RunTime_GetTimestamp(void);  /* GPTM ticks (0.1 ms) */

#endif /* RUNTIME_MEASUREMENTS_H_ */
