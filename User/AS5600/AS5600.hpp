//
// Created by Snoopy on 25-12-26.
//

#ifndef FOC_AS5600_HPP
#define FOC_AS5600_HPP

#include "IIC.hpp"
#include "filter.hpp"

class AS5600_C :public IIC{
public:
    explicit AS5600_C(I2C_HandleTypeDef *hi2cx): IIC(hi2cx){}
    void Init();
    void AS5600_SelfCheck();
    void Get_Data();
    struct{
        float Angle;
        float Speed;   //单位rpm
        uint16_t Magnitude;
        uint8_t AGC;
        bool Mag_Status;
    }Rx_Data{};

private:
    void Read_Angle();
    void Read_Magnitude();
    void Read_AGC();
    void Read_Status();
    void Read_Speed();
    uint8_t Buffer[16] = {0};
    float Last_Angle = 0.0f;
    cFilter Speed_Filter{};
};

extern AS5600_C AS5600;

#endif //FOC_AS5600_HPP
