#include "blue_thread0.h"

/* Blue Thread entry function */
/* pvParameters contains TaskHandle_t */
void blue_thread0_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    while (1)
    {
        vTaskSuspend(NULL);
    }
}
