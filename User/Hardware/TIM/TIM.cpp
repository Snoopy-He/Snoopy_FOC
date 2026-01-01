//
// Created by Snoopy on 25-12-26.
//
#include "tim.h"
#include "AS5600.hpp"
#include "Debug.hpp"
#include "INA199.hpp"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    //usart_printf("%.3f,%.3f\r\n",I1.voltage,I2.voltage);
    if (htim == &htim3){
        //AS5600.Get_Data();
        I1.Get_Data(adc.ADC_Buffer[0]);
        I2.Get_Data(adc.ADC_Buffer[1]);
        //usart_printf("%.2f\r\n",AS5600.Rx_Data.Speed);
        //usart_printf("%.3f,%.3f\r\n",I1.voltage,I2.voltage);
    }
}