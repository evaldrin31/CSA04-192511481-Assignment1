/* FreeRTOS settings for a 100 MHz ARM Cortex-M4F brake controller.
   Without BRAKE_ONLY every kernel service is switched on. With -DBRAKE_ONLY only what the
   emergency brake needs is left: fixed-priority scheduling, a periodic delay, direct task
   notifications from the sensor interrupt, static memory and stack checking. */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H
#ifdef BRAKE_ONLY
#define ON 0
#else
#define ON 1
#endif
extern unsigned long SystemCoreClock;
#define configCPU_CLOCK_HZ                     100000000UL
#define configTICK_RATE_HZ                     1000
#define configTICK_TYPE_WIDTH_IN_BITS          TICK_TYPE_WIDTH_32_BITS
#define configMAX_PRIORITIES                   5
#define configMINIMAL_STACK_SIZE               128
#define configMAX_TASK_NAME_LEN                8
#define configUSE_PREEMPTION                   1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1
#define configUSE_TASK_NOTIFICATIONS           1
#define configSUPPORT_STATIC_ALLOCATION        1
#define configKERNEL_PROVIDED_STATIC_MEMORY    1
#define configCHECK_FOR_STACK_OVERFLOW         2
#define configUSE_IDLE_HOOK                    0
#define configUSE_TICK_HOOK                    0
#define configKERNEL_INTERRUPT_PRIORITY        (15 << 4)
#define configMAX_SYSCALL_INTERRUPT_PRIORITY   (5 << 4)
#define configPRIO_BITS                        4
#define INCLUDE_xTaskDelayUntil                1
#define INCLUDE_vTaskDelay                     1
/* services that a general-purpose build offers and the brake does not need */
#define configSUPPORT_DYNAMIC_ALLOCATION       ON
#define configTOTAL_HEAP_SIZE                  8192
#define configUSE_TIME_SLICING                 ON
#define configUSE_MUTEXES                      ON
#define configUSE_RECURSIVE_MUTEXES            ON
#define configUSE_COUNTING_SEMAPHORES          ON
#define configUSE_QUEUE_SETS                   ON
#define configQUEUE_REGISTRY_SIZE              (ON * 8)
#define configUSE_TIMERS                       ON
#define configTIMER_TASK_PRIORITY              2
#define configTIMER_QUEUE_LENGTH               10
#define configTIMER_TASK_STACK_DEPTH           256
#define configUSE_EVENT_GROUPS                 ON
#define configUSE_STREAM_BUFFERS               ON
#define configUSE_TRACE_FACILITY               ON
#define configUSE_STATS_FORMATTING_FUNCTIONS   ON
#define configGENERATE_RUN_TIME_STATS          ON
#define portCONFIGURE_TIMER_FOR_RUN_TIME_STATS()
#define portGET_RUN_TIME_COUNTER_VALUE()       (*(volatile unsigned long *)0xE0001004UL)
#define configUSE_APPLICATION_TASK_TAG         ON
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS (ON * 2)
#define configUSE_POSIX_ERRNO                  ON
#define configUSE_TICKLESS_IDLE                ON
#define INCLUDE_vTaskPrioritySet               ON
#define INCLUDE_uxTaskPriorityGet              ON
#define INCLUDE_vTaskDelete                    ON
#define INCLUDE_vTaskSuspend                   1
#define INCLUDE_xTaskGetSchedulerState         1
#define INCLUDE_xTaskGetCurrentTaskHandle      1
#define INCLUDE_uxTaskGetStackHighWaterMark    ON
#define INCLUDE_uxTaskGetStackHighWaterMark2   ON
#define INCLUDE_xTaskGetIdleTaskHandle         ON
#define INCLUDE_eTaskGetState                  ON
#define INCLUDE_xTimerPendFunctionCall         ON
#define INCLUDE_xTaskAbortDelay                ON
#define INCLUDE_xTaskGetHandle                 ON
#define INCLUDE_xTaskResumeFromISR             ON
#define configASSERT(x) if ((x) == 0) { __asm volatile("cpsid i"); for (;;) ; }
#define vPortSVCHandler    SVC_Handler
#define xPortPendSVHandler PendSV_Handler
#define xPortSysTickHandler SysTick_Handler
#endif
