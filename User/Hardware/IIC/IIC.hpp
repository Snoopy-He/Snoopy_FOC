//
// Created by Snoopy on 25-12-26.
//

#ifndef FOC_IIC_HPP
#define FOC_IIC_HPP

#include "i2c.h"


class IIC {
public:
    explicit IIC(I2C_HandleTypeDef *hi2cx){ThisIIC = hi2cx;}

    void IIC_Read(uint16_t Dev_Add,uint16_t Reg_Add,uint8_t *pdata,uint8_t Length){
        HAL_I2C_Mem_Read(this->ThisIIC,Dev_Add,Reg_Add,I2C_MEMADD_SIZE_8BIT,pdata,Length,50);
    }
private:
    I2C_HandleTypeDef *ThisIIC{};
};


#endif //FOC_IIC_HPP
