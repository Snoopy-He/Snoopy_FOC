//
// Created by 29358 on 25-12-26.
//

#include "PWM.hpp"

void PWM::PWM_Init(){
    HAL_TIM_PWM_Start(this->ThisTim,this->ThisChannel);
}

void PWM::Set_Compare(float percent){
    __HAL_TIM_SET_COMPARE(this->ThisTim,this->ThisChannel,percent*1000);
}