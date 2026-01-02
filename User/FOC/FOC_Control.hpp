//
// Created by Snoopy on 25-12-26.
//

#ifndef FOC_FOC_CONTROL_HPP
#define FOC_FOC_CONTROL_HPP

#include "pid.hpp"

#define PI 3.14


class FOC_Control {
public:
    void Init();
    void Loop();
    void Voltage_Set(float Voltage);
private:
    void Speed_OpenLoop(float Target_Spd);
    void Position_Loop(float Target_Pos,float Current_Pos);
    float ElectricalAngle_Set(float Shaft_Angle,uint8_t Pole_Pairs);
    float Angle_Normalize(float angle);
    void PhaseVoltage_Set(float uq,float ud,float Ele_Angle);
    float Value_Limit(float value,float min,float max);
    float Deg_to_Rad(float Degree);
    float Rad_to_Deg(float Radian);
    float Target_Angle;
    float Uq;
    float Voltage_Supply;
    struct{
        float Ualpha;
        float Ubeta;
    }U_Park;

    struct{
        float Ua;
        float Ub;
        float Uc;
    }U_Clarke;

    PIDc Pos_PID{};

};

extern FOC_Control FOC;

#endif //FOC_FOC_CONTROL_HPP
