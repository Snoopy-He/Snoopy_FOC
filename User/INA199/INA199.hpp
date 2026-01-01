//
// Created by Snoopy on 25-12-26.
//

#ifndef FOC_INA199_HPP
#define FOC_INA199_HPP


#include <cstdint>
#include "ADC.hpp"

class INA199 {
public:
    void Get_Data(uint32_t pdata);
    float voltage;
private:
    float ohm;
    float Currency;

};

extern INA199 I1,I2;

#endif //FOC_INA199_HPP
