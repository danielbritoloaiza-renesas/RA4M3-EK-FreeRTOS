/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include <red_thread.h>

volatile uint32_t g_isr_lab_background_count;

/* Red Thread entry function */
void red_thread_entry (void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    while (1)
    {
        g_isr_lab_background_count++;
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
