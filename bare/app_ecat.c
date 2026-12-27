/**
 * ============================================================================
 *  app_ecat.c — EtherCAT 应用周期任务实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 安全输出态的实现位置：在"读 outputs"之前做判断，非 OP/看门狗超时
 *      就不读（保持全 0）——安全态在数据源头生效，不依赖下游正确性。
 *   2. 周期任务无阻塞纪律在这里同样成立：整个 cycle 是"取数->算->回写"，
 *      无任何等待。S4 接 ESC 后由 IRQ 触发本函数（一行注册切换），
 *      周期抖动来自硬件中断而非任务轮询。
 * ============================================================================
 */
#include <string.h>
#include "app_ecat.h"
#include "app_pimg.h"
#include "app_port.h"
#include "app_sched.h"
#include "app_log.h"

void app_ecat_cycle(void)
{
    uint8_t out[PIMG_OUT_SIZE] = {0};
    uint8_t in[PIMG_IN_SIZE];

    bool op_active = (port_ecat_al_state() == AL_OP) &&
                     !port_ecat_wd_expired();

    if (op_active)
    {
        port_ecat_get_outputs(out, PIMG_OUT_SIZE);
        pimg_apply_outputs(out);
    }
    else
    {
        pimg_apply_outputs(out);            /* 全 0 = 安全输出态 */
    }

    pimg_heartbeat_tick();
    pimg_collect_inputs(in);
    port_ecat_set_inputs(in, PIMG_IN_SIZE);
}

void app_ecat_init(void)
{
    /* 桩期: 5ms 轮询跑通逻辑。S4 接 ESC 后删除此注册，改:
     *   app_sched_arm_irq_task(app_ecat_cycle);
     *   (ESC IRQ 服务程序里 app_sched_kick_irq())  */
    static const app_task_t task = { "ecat", 5u, app_ecat_cycle };
    app_sched_reg(&task);
    LOG_I("ecat", "cycle task ready (poll mode, 5ms)");
}
