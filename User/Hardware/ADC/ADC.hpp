//
// Created by Snoopy on 25-12-26.
//

#ifndef FOC_ADC_HPP
#define FOC_ADC_HPP


#include <cstdint>

class ADC_c {
public:
    void Get_Value();
    uint16_t ADC_Buffer[2];
private:
};

extern ADC_c adc;

#endif //FOC_ADC_HPP
