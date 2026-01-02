//
// Created by Snoopy on 25-12-26.
//

#include "INA199.hpp"
#include "ADC.hpp"

INA199 I1,I2,I3;

void INA199::Get_Data(uint32_t pdata,float Register_Value){
    voltage = (float)(pdata & 0xFFF)*3.3/4095;
    Currency = voltage / Register_Value / GAIN;
}

void INA199::Get_KCL_Data(float currency1,float currency2){
    Currency = -currency1-currency2;
}