//
// Created by 29358 on 25-12-25.
//

#ifndef FOC_USART_BSP_HPP
#define FOC_USART_BSP_HPP

#include "usart.h"

class USART_BSP {
public:
    USART_BSP(UART_HandleTypeDef *huart_x) {
        __HAL_UART_ENABLE_IT(huart_x,UART_IT_IDLE);
        HAL_UART_Receive_DMA(huart_x, (uint8_t *)&RxBuffer,255);
    }
    void UsartCallback(){};
private:
    char RxBuffer[255] = {0};
    char TxBuffer[255] = {0};

};


#endif //FOC_USART_BSP_HPP
