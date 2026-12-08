#include "button1_thread0.h"
#include "button_event_semaphore.h"
#include "hal_data.h"

volatile uint32_t g_button_event_count;
static SemaphoreHandle_t g_button_semaphore_from_irq;

void button_external_irq_callback(external_irq_callback_args_t *p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);

    BaseType_t higher_priority_task_woken = pdFALSE;

    if (pdFALSE == xSemaphoreGiveFromISR(g_button_semaphore_from_irq,
                                         &higher_priority_task_woken))
    {
        g_button_semaphore_give_fail_count++;
    }

    portYIELD_FROM_ISR(higher_priority_task_woken);
}

/* Button Thread entry function */
void button1_thread0_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    g_button_semaphore_from_irq = button_event_semaphore_get();
    if (NULL == g_button_semaphore_from_irq)
    {
        BSP_CFG_HANDLE_UNRECOVERABLE_ERROR(0);
    }

    fsp_err_t err = g_external_irq10.p_api->open(g_external_irq10.p_ctrl,
                                                 g_external_irq10.p_cfg);
    if (FSP_SUCCESS != err)
    {
        BSP_CFG_HANDLE_UNRECOVERABLE_ERROR(0);
    }

    err = g_external_irq10.p_api->enable(g_external_irq10.p_ctrl);
    if (FSP_SUCCESS != err)
    {
        BSP_CFG_HANDLE_UNRECOVERABLE_ERROR(0);
    }

    while (1)
    {
        if (pdTRUE == xSemaphoreTake(g_button_semaphore_from_irq, portMAX_DELAY))
        {
            g_button_event_count++;
        }
    }
}
