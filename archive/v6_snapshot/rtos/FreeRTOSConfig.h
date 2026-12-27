/**
 * ============================================================================
 *  FreeRTOSConfig.h — FreeRTOS 内核配置（STM32F407/GD32F407 @168MHz 专用）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 本工程用到的内核机制: 任务/队列/互斥量/任务通知/DelayUntil。
 *      没用到的(软件定时器/协程/事件组运行时创建)关闭——内核越小越稳。
 *   2. 中断优先级三件套(F407 的 NVIC 是 4 位优先级):
 *      configPRIO_BITS=4, 最低 15, 最高系统调用 5 —— 数值越小优先级越高,
 *      调 FreeRTOS API 的中断优先级必须 >= 5(数值上), 否则断言触发。
 *   3. 工业配置: 栈溢出检查=2(填字校验) + malloc 失败钩子 + 断言 ——
 *      三个钩子在 app_rtos.c 实现, 上电期就能抓住配置错误。
 * ============================================================================
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include <stdint.h>

/* ---------------- 调度 ---------------- */
#define configUSE_PREEMPTION                    1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1
#define configUSE_TICKLESS_IDLE                 0
#define configCPU_CLOCK_HZ                      ( 168000000UL )
#define configSYSTICK_CLOCK_HZ                  ( configCPU_CLOCK_HZ )
#define configTICK_RATE_HZ                      ( ( TickType_t ) 1000U )   /* 1ms tick */
#define configMAX_PRIORITIES                    7
#define configMINIMAL_STACK_SIZE                ( ( uint16_t ) 128U )      /* words */
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configMAX_TASK_NAME_LEN                 16

/* ---------------- 内存 ---------------- */
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configSUPPORT_STATIC_ALLOCATION         0
#define configTOTAL_HEAP_SIZE                   ( ( size_t ) ( 48U * 1024U ) )
#define configAPPLICATION_ALLOCATED_HEAP        0

/* ---------------- 同步原语 ---------------- */
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             0
#define configUSE_COUNTING_SEMAPHORES           0
#define configQUEUE_REGISTRY_SIZE               0
#define configUSE_QUEUE_SETS                    0
#define configUSE_TASK_NOTIFICATIONS            1

/* ---------------- 钩子（本工程不使用 IDLE/TICK 钩子） ---------------- */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0

/* ---------------- 不使用的功能 ---------------- */
#define configUSE_TIMERS                        0
#define configUSE_CO_ROUTINES                   0
#define configUSE_EVENT_GROUPS                  0

/* ---------------- 调试与安全钩子 ---------------- */
#define configCHECK_FOR_STACK_OVERFLOW          2      /* 填字校验, 抓栈溢出 */
#define configUSE_MALLOC_FAILED_HOOK            1
#define configUSE_TRACE_FACILITY                0
#define configUSE_STATS_FORMATTING_FUNCTIONS    0
#define configRECORD_STACK_HIGH_ADDRESS         1

/* ---------------- 中断优先级(F407: 4 位) ---------------- */
#ifdef __NVIC_PRIO_BITS
#define configPRIO_BITS                         __NVIC_PRIO_BITS
#else
#define configPRIO_BITS                         4
#endif
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY    5
#define configKERNEL_INTERRUPT_PRIORITY \
        ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
        ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

/* ---------------- 可选 API 裁剪(用到才编译) ---------------- */
#define INCLUDE_vTaskPrioritySet                0
#define INCLUDE_uxTaskPriorityGet               0
#define INCLUDE_vTaskDelete                     0
#define INCLUDE_vTaskSuspend                    0
#define INCLUDE_vTaskDelayUntil                 1
#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_xTaskGetIdleTaskHandle          0
#define INCLUDE_eTaskGetState                   0
#define INCLUDE_xTimerPendFunctionCall          0

/* ---------------- 断言 ---------------- */
extern void vAssertCalled( unsigned long ulLine, const char * const pcFileName );
#define configASSERT( x ) if( ( x ) == 0 ) vAssertCalled( __LINE__, __FILE__ )

#endif /* FREERTOS_CONFIG_H */
