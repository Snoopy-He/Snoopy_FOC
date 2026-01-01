//
// Created by 29358 on 25-12-26.
//

#include "DRV8313.hpp"

PWM Channel1(&htim2,TIM_CHANNEL_1);
PWM Channel2(&htim2,TIM_CHANNEL_2);
PWM Channel3(&htim2,TIM_CHANNEL_3);

DRV8313_c DRV8313;

void DRV8313_c::Init(){
    Channel1.PWM_Init();
    Channel2.PWM_Init();
    Channel3.PWM_Init();
}

void DRV8313_c::Open(){
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_3,GPIO_PIN_SET);
}

void DRV8313_c::Close(){
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_3,GPIO_PIN_RESET);
}


void DRV8313_c::Channel_Set(uint8_t channel,float percent){
    if (percent>1.0) percent = 1.0f;
    if (percent<0) percent = 0.0f;
    switch(channel){
        case Channel_1:Channel1.Set_Compare(percent);break;
        case Channel_2:Channel2.Set_Compare(percent);break;
        case Channel_3:Channel3.Set_Compare(percent);break;
        default:break;
    }
}
