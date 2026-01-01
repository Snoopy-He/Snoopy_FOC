//
// Created by Snoopy on 25-12-26.
//

#include "INA199.hpp"
#include "ADC.hpp"

INA199 I1,I2;

void INA199::Get_Data(uint32_t pdata){
    voltage = (float)(pdata & 0xFFF)*3.3/4095;
}