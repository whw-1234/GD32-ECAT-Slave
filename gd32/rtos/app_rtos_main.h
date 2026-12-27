/**
 * ============================================================================
 *  app_rtos_main.h — 任务总装入口
 * ----------------------------------------------------------------------------
 *  main() 接线（驱动层就位后）:
 *      HAL_Init(); bsp_clock_init(); bsp_uart_init();
 *      app_rtos_modules_init();
 *      app_rtos_start();           // 启动调度器, 不返回
 * ============================================================================
 */
#ifndef APP_RTOS_MAIN_H
#define APP_RTOS_MAIN_H

void app_rtos_modules_init(void);   /* 模块静态上下文复位(调度器启动前) */
void app_rtos_start(void);          /* 建任务+启动调度器(不返回) */

#endif /* APP_RTOS_MAIN_H */
