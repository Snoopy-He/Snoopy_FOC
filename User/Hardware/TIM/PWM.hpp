//
// Created by 29358 on 25-12-26.
//

#ifndef FOC_PWM_HPP
#define FOC_PWM_HPP

#include "tim.h"


class PWM {
public:
    PWM(TIM_HandleTypeDef *htim,uint32_t Channel){this->ThisTim = htim;this->ThisChannel = Channel;}
    void PWM_Init();
    void Set_Compare(float percent);
private:
    TIM_HandleTypeDef *ThisTim;
    uint32_t ThisChannel;

};


#endif //FOC_PWM_HPP
