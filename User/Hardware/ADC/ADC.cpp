//
// Created by Snoopy on 25-12-26.
//

#include "ADC.hpp"
#include "adc.h"

ADC_c adc;

void ADC_c::Get_Value(){
    HAL_ADC_Start_DMA(&hadc1,(uint32_t*)&ADC_Buffer,2);
}
