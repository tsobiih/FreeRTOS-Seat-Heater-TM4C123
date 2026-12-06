/*
 * RunTime_Measurements.c
 *
 *  Manual run-time measurements using the GPTM (WTimer0, 1 tick = 0.1 ms).
 *  See RunTime_Measurements.h for the description.
 */

#include "FreeRTOS.h"
#include "task.h"

#include "std_types.h"
#include "STD_TYPES1.h"
#include "GPTM.h"
#include "UART_Print.h"
#include "RunTime_Measurements.h"

/*----------------------------------------------------------------------------
 *                         Task execution time data
 *----------------------------------------------------------------------------*/
static const char   *s_apcTaskName[RT_MAX_TASKS];
static volatile u32  s_aulTaskInTime[RT_MAX_TASKS];     /* timestamp of last switch-in       */
static volatile u32  s_aulTaskTotalTime[RT_MAX_TASKS];  /* accumulated execution time        */
static volatile u32  s_aulJobStartExec[RT_MAX_TASKS];   /* exec time snapshot at job start   */
static volatile u32  s_aulJobMaxTime[RT_MAX_TASKS];     /* worst case execution time per job */
static volatile u32  s_aulJobSumTime[RT_MAX_TASKS];
static volatile u32  s_aulJobCount[RT_MAX_TASKS];

static volatile unsigned char s_ucCurrentTask = 0;      /* task tag of the running task */
static volatile u32           s_ulStartTime   = 0;

/*----------------------------------------------------------------------------
 *                         Resource lock time data
 *----------------------------------------------------------------------------*/
static void         *s_apvResource[RT_MAX_RESOURCES];
static const char   *s_apcResourceName[RT_MAX_RESOURCES];
static volatile u32  s_aulLockStart[RT_MAX_TASKS][RT_MAX_RESOURCES];
static volatile u32  s_aulLockTotal[RT_MAX_TASKS][RT_MAX_RESOURCES];
static volatile u32  s_aulLockMax[RT_MAX_TASKS][RT_MAX_RESOURCES];
static volatile u32  s_aulLockCount[RT_MAX_TASKS][RT_MAX_RESOURCES];

/*============================================================================*/

unsigned long RunTime_GetTimestamp(void)
{
    return (unsigned long)GPTM_WTimer0Read();
}

void RunTime_Init(void)
{
    unsigned char t, r;

    GPTM_WTimer0Init();

    for (t = 0; t < RT_MAX_TASKS; t++)
    {
        s_apcTaskName[t]      = (const char *)0;
        s_aulTaskInTime[t]    = 0;
        s_aulTaskTotalTime[t] = 0;
        s_aulJobStartExec[t]  = 0;
        s_aulJobMaxTime[t]    = 0;
        s_aulJobSumTime[t]    = 0;
        s_aulJobCount[t]      = 0;
        for (r = 0; r < RT_MAX_RESOURCES; r++)
        {
            s_aulLockStart[t][r] = 0;
            s_aulLockTotal[t][r] = 0;
            s_aulLockMax[t][r]   = 0;
            s_aulLockCount[t][r] = 0;
        }
    }
    for (r = 0; r < RT_MAX_RESOURCES; r++)
    {
        s_apvResource[r]     = (void *)0;
        s_apcResourceName[r] = (const char *)0;
    }

    s_apcTaskName[0] = "IDLE";
    s_ulStartTime    = GPTM_WTimer0Read();
}

void RunTime_RegisterTask(unsigned char ucTaskId, const char *pcName)
{
    if (ucTaskId < RT_MAX_TASKS)
    {
        s_apcTaskName[ucTaskId] = pcName;
    }
}

void RunTime_RegisterResource(unsigned char ucResId, void *pvMutex, const char *pcName)
{
    if (ucResId < RT_MAX_RESOURCES)
    {
        s_apvResource[ucResId]     = pvMutex;
        s_apcResourceName[ucResId] = pcName;
    }
}

/*
 * Sets the application task tag of the calling task (used by the trace hooks).
 * The first time slice of a task started before its tag was set (tag = 0), so the
 * running slice is moved from slot 0 to the real task id to keep the accounting exact.
 */
void RunTime_SetCurrentTaskId(unsigned char ucTaskId)
{
    if (ucTaskId < RT_MAX_TASKS)
    {
        taskENTER_CRITICAL();
        vTaskSetApplicationTaskTag(NULL, (TaskHookFunction_t)(unsigned long)ucTaskId);
        s_aulTaskInTime[ucTaskId] = s_aulTaskInTime[s_ucCurrentTask];
        s_ucCurrentTask = ucTaskId;
        taskEXIT_CRITICAL();
    }
}

/*----------------------------------------------------------------------------
 *  Trace hooks (called by the kernel with interrupts masked)
 *----------------------------------------------------------------------------*/
void RunTime_TaskSwitchedIn(unsigned long ulTaskTag)
{
    unsigned char ucId = (ulTaskTag < RT_MAX_TASKS) ? (unsigned char)ulTaskTag : 0U;

    s_ucCurrentTask        = ucId;
    s_aulTaskInTime[ucId]  = GPTM_WTimer0Read();
}

void RunTime_TaskSwitchedOut(unsigned long ulTaskTag)
{
    unsigned char ucId = (ulTaskTag < RT_MAX_TASKS) ? (unsigned char)ulTaskTag : 0U;

    s_aulTaskTotalTime[ucId] += (GPTM_WTimer0Read() - s_aulTaskInTime[ucId]);
}

static int prvFindResource(void *pvObject)
{
    int r;
    for (r = 0; r < RT_MAX_RESOURCES; r++)
    {
        if ((s_apvResource[r] != (void *)0) && (s_apvResource[r] == pvObject))
        {
            return r;
        }
    }
    return -1;
}

void RunTime_ObjectTaken(void *pvObject)
{
    int r = prvFindResource(pvObject);
    if (r >= 0)
    {
        s_aulLockStart[s_ucCurrentTask][r] = GPTM_WTimer0Read();
    }
}

void RunTime_ObjectGiven(void *pvObject)
{
    int r = prvFindResource(pvObject);
    if (r >= 0)
    {
        unsigned char t = s_ucCurrentTask;
        u32 ulLocked = GPTM_WTimer0Read() - s_aulLockStart[t][r];

        s_aulLockTotal[t][r] += ulLocked;
        s_aulLockCount[t][r]++;
        if (ulLocked > s_aulLockMax[t][r])
        {
            s_aulLockMax[t][r] = ulLocked;
        }
    }
}

/*----------------------------------------------------------------------------
 *  Per-job execution time (excludes time spent preempted by other tasks)
 *----------------------------------------------------------------------------*/
static u32 prvExecSoFar(unsigned char ucTaskId)
{
    /* accumulated time + the slice the task is currently running in */
    return s_aulTaskTotalTime[ucTaskId] + (GPTM_WTimer0Read() - s_aulTaskInTime[ucTaskId]);
}

void RunTime_JobStart(unsigned char ucTaskId)
{
    taskENTER_CRITICAL();
    s_aulJobStartExec[ucTaskId] = prvExecSoFar(ucTaskId);
    taskEXIT_CRITICAL();
}

void RunTime_JobEnd(unsigned char ucTaskId)
{
    u32 ulJob;

    taskENTER_CRITICAL();
    ulJob = prvExecSoFar(ucTaskId) - s_aulJobStartExec[ucTaskId];
    s_aulJobSumTime[ucTaskId] += ulJob;
    s_aulJobCount[ucTaskId]++;
    if (ulJob > s_aulJobMaxTime[ucTaskId])
    {
        s_aulJobMaxTime[ucTaskId] = ulJob;
    }
    taskEXIT_CRITICAL();
}

/*----------------------------------------------------------------------------
 *  Report (printed over UART, caller owns the UART mutex)
 *  All times are printed in ms with 0.1 ms resolution.
 *----------------------------------------------------------------------------*/
void RunTime_PrintReport(void)
{
    u32 aulTotal[RT_MAX_TASKS];
    u32 aulJobs[RT_MAX_TASKS];
    u32 aulJobSum[RT_MAX_TASKS];
    u32 aulJobMax[RT_MAX_TASKS];
    u32 ulElapsed;
    u32 ulIdle;
    u32 ulLoadTenths;
    unsigned char t, r;

    /* take a consistent snapshot */
    taskENTER_CRITICAL();
    ulElapsed = GPTM_WTimer0Read() - s_ulStartTime;
    for (t = 0; t < RT_MAX_TASKS; t++)
    {
        aulTotal[t]  = s_aulTaskTotalTime[t];
        aulJobs[t]   = s_aulJobCount[t];
        aulJobSum[t] = s_aulJobSumTime[t];
        aulJobMax[t] = s_aulJobMaxTime[t];
    }
    /* add the running slice of the calling task */
    aulTotal[s_ucCurrentTask] += (GPTM_WTimer0Read() - s_aulTaskInTime[s_ucCurrentTask]);
    taskEXIT_CRITICAL();

    ulIdle = aulTotal[0];
    ulLoadTenths = (ulElapsed == 0UL) ? 0UL :
                   (u32)((((uint64)(ulElapsed - ulIdle)) * 1000ULL) / (uint64)ulElapsed);

    Print_NewLine();
    Print_String("==================== RUN-TIME MEASUREMENTS (GPTM, 0.1 ms) ====================");
    Print_NewLine();
    Print_String("Elapsed time : "); Print_Tenths(ulElapsed);   Print_String(" ms"); Print_NewLine();
    Print_String("Idle time    : "); Print_Tenths(ulIdle);      Print_String(" ms"); Print_NewLine();
    Print_String("CPU load     : "); Print_Tenths(ulLoadTenths); Print_String(" %");  Print_NewLine();
    Print_NewLine();

    Print_Padded("Task", 14);
    Print_String("  Total(ms)    Jobs  Avg/job(ms)  WCET(ms)");
    Print_NewLine();
    for (t = 0; t < RT_MAX_TASKS; t++)
    {
        if (s_apcTaskName[t] == (const char *)0)
        {
            continue;
        }
        Print_Padded(s_apcTaskName[t], 14);
        Print_TenthsPadded(aulTotal[t], 11);
        Print_UnsignedPadded(aulJobs[t], 8);
        Print_TenthsPadded((aulJobs[t] == 0UL) ? 0UL : (aulJobSum[t] / aulJobs[t]), 13);
        Print_TenthsPadded(aulJobMax[t], 10);
        Print_NewLine();
    }

    Print_NewLine();
    Print_String("Resource lock time per task (ms):");
    Print_NewLine();
    Print_Padded("Task", 14);
    Print_Padded("Resource", 12);
    Print_String("    Locks   Total(ms)   Max(ms)");
    Print_NewLine();
    for (t = 0; t < RT_MAX_TASKS; t++)
    {
        for (r = 0; r < RT_MAX_RESOURCES; r++)
        {
            u32 ulCount, ulTotal, ulMax;

            taskENTER_CRITICAL();
            ulCount = s_aulLockCount[t][r];
            ulTotal = s_aulLockTotal[t][r];
            ulMax   = s_aulLockMax[t][r];
            taskEXIT_CRITICAL();

            if ((ulCount == 0UL) || (s_apcTaskName[t] == (const char *)0) ||
                (s_apcResourceName[r] == (const char *)0))
            {
                continue;
            }
            Print_Padded(s_apcTaskName[t], 14);
            Print_Padded(s_apcResourceName[r], 12);
            Print_UnsignedPadded(ulCount, 9);
            Print_TenthsPadded(ulTotal, 12);
            Print_TenthsPadded(ulMax, 10);
            Print_NewLine();
        }
    }
    Print_String("==============================================================================");
    Print_NewLine();
}
