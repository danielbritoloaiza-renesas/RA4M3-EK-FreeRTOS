#include "button1_thread0.h"

/* Button Thread entry function */
void button1_thread0_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    while (1)
    {
        vTaskSuspend(NULL);
    }
}
