//
// Created by Snoopy on 25-12-26.
//

#include <cstdint>
#include <cmath>
#include "FOC_Control.hpp"
#include "DRV8313.hpp"
#include "Debug.hpp"
#include "INA199.hpp"
#include "AS5600.hpp"

FOC_Control FOC;

void FOC_Control::Loop(){
    Speed_OpenLoop(30);
}

void FOC_Control::Init() {
    Pos_PID.PID_Init(&Pos_PID.PosParam,0.1f,0.0f,0.0f);
}

void FOC_Control::Voltage_Set(float Voltage){
    Voltage_Supply = Voltage;
}

void FOC_Control::Speed_OpenLoop(float Target_Spd){
    Target_Angle += Target_Spd * 2 * PI / 60 / 1000;
    Uq = Voltage_Supply/5;
    PhaseVoltage_Set(Uq,0, ElectricalAngle_Set(Target_Angle,7));
    DRV8313.Channel_Set(0,U_Clarke.Ua/Voltage_Supply);
    DRV8313.Channel_Set(1,U_Clarke.Ub/Voltage_Supply);
    DRV8313.Channel_Set(2,U_Clarke.Uc/Voltage_Supply);
    //usart_printf("%.3f\r\n",AS5600.Rx_Data.Speed);
    usart_printf("%.3f,%.3f\r\n",I1.voltage,I2.voltage);
    //usart_printf("%.2f,%.2f,%.2f\r\n",U_Clarke.Ua/Voltage_Supply,U_Clarke.Ub/Voltage_Supply,U_Clarke.Uc/Voltage_Supply);
}

void FOC_Control::Position_Loop(float Target_Pos,float Current_Pos){
    Target_Pos = Value_Limit(Deg_to_Rad(Target_Pos),0,2*PI);
    Current_Pos = Value_Limit(Deg_to_Rad(Current_Pos),0,2*PI);
    if (Target_Pos-Current_Pos>PI){
        Current_Pos += 2*PI;
    }
    if (Target_Pos-Current_Pos<-PI){
        Target_Pos += 2*PI;
    }
    Uq = Pos_PID.SingleLoop_PID(&Pos_PID.PosParam,Pos_PID.PosParam.PID_Target,Pos_PID.PosParam.PID_Input);
    PhaseVoltage_Set(Uq,0, ElectricalAngle_Set(Current_Pos/360*2*PI,7));
    DRV8313.Channel_Set(0,U_Clarke.Ua/Voltage_Supply);
    DRV8313.Channel_Set(1,U_Clarke.Ub/Voltage_Supply);
    DRV8313.Channel_Set(2,U_Clarke.Uc/Voltage_Supply);
}

float FOC_Control::ElectricalAngle_Set(float Shaft_Angle,uint8_t Pole_Pairs){
    return (Shaft_Angle*Pole_Pairs);
}

float FOC_Control::Angle_Normalize(float angle){
    float Angle = fmod(angle,2*PI);
    return Angle>=0?Angle:(Angle+2*PI);
}

void FOC_Control::PhaseVoltage_Set(float uq,float ud,float Ele_Angle){
    Ele_Angle = Angle_Normalize(Ele_Angle);
    U_Park.Ualpha = -Uq*sin(Ele_Angle);
    U_Park.Ubeta = Uq*cos(Ele_Angle);

    U_Clarke.Ua = U_Park.Ualpha + Voltage_Supply/2;
    U_Clarke.Ub = (sqrt(3)*U_Park.Ubeta-U_Park.Ualpha)/2 + Voltage_Supply/2;
    U_Clarke.Uc = (-U_Park.Ualpha-sqrt(3)*U_Park.Ubeta)/2 + Voltage_Supply/2;
}

float FOC_Control::Value_Limit(float value,float min,float max){
    if(value>max)
        value = max;
    if(value<min)
        value = min;
    return value;
}

float FOC_Control::Deg_to_Rad(float Degree){
    return Degree*2*PI/360;
}

float FOC_Control::Rad_to_Deg(float Radian){
    return Radian*360/2/PI;
}