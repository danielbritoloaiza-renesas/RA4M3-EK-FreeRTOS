#include "RTC_thread.h"

/* RTC Thread entry function */
/* pvParameters contains TaskHandle_t */
void RTC_thread_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    while (1)
    {
        (void) ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
    }
}
