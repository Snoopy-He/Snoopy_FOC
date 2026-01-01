//
// Created by Snoopy on 25-12-25.
//

#include "main.h"
#include "Debug.hpp"
#include "i2c.h"
#include "AS5600.hpp"
#include "DRV8313.hpp"
#include "ADC.hpp"

int main(){
    Main_Init();
    //AS5600.Init();
    //usart_printf("Init_Ok2222!\r\n");
    //AS5600.AS5600_SelfCheck();
    DRV8313.Init();
    DRV8313.Open();
    adc.Init();
    usart_printf("Init_Ok!\r\n");
    OS_Init();
    while (1){

    }
}
