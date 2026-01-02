//
// Created by Snoopy on 26-1-2.
//

#include "Sensor_Task.hpp"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "AS5600.hpp"
#include "Debug.hpp"
#include "INA199.hpp"


void Sensor_Task(void const * argument)
{
    /* USER CODE BEGIN Sensor_Task */
    /* Infinite loop */
    portTickType CurrentTime;
    for(;;)
    {
        CurrentTime = xTaskGetTickCount();
        AS5600.Get_Data();
        adc.Get_Value();
        I1.Get_Data(adc.ADC_Buffer[0],RI);
        I2.Get_Data(adc.ADC_Buffer[1],RI);
        I3.Get_KCL_Data(I1.Currency,I2.Currency);
        //usart_printf("sensor_ok\r\n");
        //usart_printf("%.2f,%.2f\r\n",AS5600.Rx_Data.Speed,AS5600.Rx_Data.Angle);
        //usart_printf("%.2f,%.2f\r\n",I1.Currency,I2.Currency);
        vTaskDelayUntil(&CurrentTime, 5 / portTICK_RATE_MS);
    }
    /* USER CODE END Sensor_Task */
}