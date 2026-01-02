//
// Created by Snoopy on 25-12-26.
//

#ifndef FOC_INA199_HPP
#define FOC_INA199_HPP

#define RI 0.1

#include <cstdint>
#include "ADC.hpp"

#define GAIN 50

class INA199 {
public:
    void Get_Data(uint32_t pdata,float Register_Value);
    void Get_KCL_Data(float currency1,float currency2);
    float voltage;
    float Currency;
private:

};

extern INA199 I1,I2,I3;

#endif //FOC_INA199_HPP
