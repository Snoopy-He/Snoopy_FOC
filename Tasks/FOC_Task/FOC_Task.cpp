//
// Created by Snoopy on 25-12-26.
//

#include "FOC_Task.hpp"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "FOC_Control.hpp"
#include "Debug.hpp"

void FOC_Task(void const * argument)
{
    /* USER CODE BEGIN Referee_Task */
    /* Infinite loop */
    portTickType CurrentTime;
    FOC.Voltage_Set(12.0);
    for(;;)
    {
        CurrentTime = xTaskGetTickCount();
        FOC.Loop();
        vTaskDelayUntil(&CurrentTime, 5 / portTICK_RATE_MS);
    }
    /* USER CODE END Referee_Task */
}
