//
// Created by Snoopy on 25-12-26.
//

#include "AS5600.hpp"
#include "AS5600_Reg.hpp"
#include "tim.h"
#include <cmath>

AS5600_C AS5600(&hi2c1);

void AS5600_C::Init(){
    Speed_Filter.cLowPass.Init(5,0.005);
}

void AS5600_C::AS5600_SelfCheck() {
    Read_Magnitude();
    Read_AGC();
    Read_Status();
}

void AS5600_C::Get_Data(){
    Read_Angle();
    Read_Speed();
}

void AS5600_C::Read_Angle() {
    IIC_Read(DEV_ADDR,ANG_ADDR,Buffer,2);
    Rx_Data.Angle = (float)((Buffer[0] & 0x0F) << 8 | Buffer[1]) * 360 /4096;
}

void AS5600_C::Read_Magnitude(){
    IIC_Read(DEV_ADDR,MAG_ADDR,Buffer+2,2);
    Rx_Data.Magnitude = (Buffer[2] & 0x0F) << 8 | Buffer[3];
}

void AS5600_C::Read_AGC(){
    IIC_Read(DEV_ADDR,AGC_ADDR,Buffer+4,1);
    Rx_Data.AGC = Buffer[4];
}

void AS5600_C::Read_Status(){
    IIC_Read(DEV_ADDR,STAT_ADDR,Buffer+5,1);
    Rx_Data.Mag_Status = Buffer[5] & 0x20;
}

void AS5600_C::Read_Speed(){
    if (Rx_Data.Angle-Last_Angle>180){//新的一圈
        Rx_Data.Speed = Speed_Filter.cLowPass.filter((Rx_Data.Angle-360-Last_Angle)*1000*60/360);
    }
    else if(Rx_Data.Angle-Last_Angle<-180){
        Rx_Data.Speed = Speed_Filter.cLowPass.filter((Rx_Data.Angle+360-Last_Angle)*1000*60/360);
    }
    else{
        Rx_Data.Speed = Speed_Filter.cLowPass.filter((Rx_Data.Angle-Last_Angle)*1000*60/360);
    }

    Last_Angle = Rx_Data.Angle;
}



