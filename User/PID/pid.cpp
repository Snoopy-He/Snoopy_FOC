//
// Created by Snoopy on 2024/9/21.
//

#include "pid.hpp"
#include "debug.hpp"

/*
* @name   PID_SpeedParamInit
* @brief  初始化PID速度环的参数
* @param  WhichPID PID结构体指针
* @retval None
*/
void PIDc::PID_Init(PID_t *WhichPID)
{ //初始化PID的默认参数
    WhichPID->Kp1 = 0.0f;
    WhichPID->Ki1 = 0.0f;
    WhichPID->Kd1 = 0.0f;

    WhichPID->PID_Precision = PID_DEFAULT_PRECISION;
    WhichPID->PID_ErrAllMax = PID_DEFAULT_ERRALL_MAX;
    WhichPID->PID_OutMax = PID_DEFAULT_OUTPUT_MAX;
    WhichPID->PID_OutStep = PID_DEFAULT_OUTPUT_STEP_MAX;
}



/*
* @name   PID_Update
* @brief  更新PID的数据，即更新PID的输入值
* @param  WhichPID PID结构体指针,NowInput 当前PID输入值
* @retval None
*/
void PIDc::PID_Update(PID_t *WhichPID,float NowInput,float Target)
{
    WhichPID->PID_Input = NowInput;
    WhichPID->PID_Target = Target;
    WhichPID->PID_Err_lastlast = WhichPID->PID_Err_last;
    WhichPID->PID_Err_last = WhichPID->PID_Err_now;
    WhichPID->PID_Err_now = WhichPID->PID_Target - WhichPID->PID_Input;

    if (WhichPID->PID_Err_now < WhichPID->PID_Precision && WhichPID->PID_Err_now > -WhichPID->PID_Precision)
    {
        WhichPID->PID_Err_now = 0;
    }  //数值在PID最小精度之内

    WhichPID->PID_Err_all += WhichPID->PID_Err_now;

    if (WhichPID->PID_Err_all > WhichPID->PID_ErrAllMax)   //积分限幅
    {
        WhichPID->PID_Err_all = WhichPID->PID_ErrAllMax;
    }
    else if (WhichPID->PID_Err_all < -WhichPID->PID_ErrAllMax)
    {
        WhichPID->PID_Err_all = -WhichPID->PID_ErrAllMax;
    }

}

/*
* @name   PID_Ramp_Update
* @brief  更新PID的数据，即更新PID的输入值，同时使用斜坡函数
* @param  WhichPID PID结构体指针,NowInput 当前PID输入值
* @retval None
*/
void PIDc::PID_Ramp_Update(PID_t *WhichPID,float NowInput,float Target,float Step)
{
    WhichPID->PID_Input = NowInput;
    WhichPID->RampTargetStep = Step;
    WhichPID->RampTarget = Target;
    if (WhichPID->Ramp_State == Ramp)
    {
            if (WhichPID->PID_Target < WhichPID->RampTarget)
            { //斜坡函数还没计数完，
                WhichPID->PID_Target += WhichPID->RampTargetStep;
                if (WhichPID->PID_Target >= WhichPID->RampTarget)
                {
                    WhichPID->PID_Target = WhichPID->RampTarget;
                    WhichPID->Ramp_State = Normal;
                }
            }
            else if (WhichPID->PID_Target > WhichPID->RampTarget)
            {
                WhichPID->PID_Target -= WhichPID->RampTargetStep;
                if (WhichPID->PID_Target <= WhichPID->RampTarget)
                {
                    WhichPID->PID_Target = WhichPID->RampTarget;
                    WhichPID->Ramp_State = Normal;
                }
            }
            else
            { //斜坡函数计数已经完成，要退出斜坡函数模式
                WhichPID->Ramp_State = Normal;
            }
    }
    WhichPID->PID_Err_lastlast = WhichPID->PID_Err_last;
    WhichPID->PID_Err_last = WhichPID->PID_Err_now;
    WhichPID->PID_Err_now = WhichPID->PID_Target - WhichPID->PID_Input;

    if (WhichPID->PID_Err_now < WhichPID->PID_Precision && WhichPID->PID_Err_now > -WhichPID->PID_Precision)
    {
        WhichPID->PID_Err_now = 0;
    }  //数值在PID最小精度之内

    WhichPID->PID_Err_all += WhichPID->PID_Err_now;

    if (WhichPID->PID_Err_all > WhichPID->PID_ErrAllMax)   //积分限幅
    {
        WhichPID->PID_Err_all = WhichPID->PID_ErrAllMax;
    }
    else if (WhichPID->PID_Err_all < -WhichPID->PID_ErrAllMax)
    {
        WhichPID->PID_Err_all = -WhichPID->PID_ErrAllMax;
    }

}

/*
* @name   PID_PositionPID
* @brief  位置式PID
* @param  WhichPID PID结构体指针
* @retval None
*/
float PIDc::PID_PositionPID(PID_t *WhichPID)
{
    WhichPID->PID_Out =
            WhichPID->Kp1 * WhichPID->PID_Err_now +
            WhichPID->Kd1 * (WhichPID->PID_Err_now - WhichPID->PID_Err_last);
    WhichPID->PID_Out += (WhichPID->PID_Err_all * WhichPID->Ki1);

    if (WhichPID->PID_Out >= WhichPID->PID_OutMax)   //PID输出限幅
        WhichPID->PID_Out = WhichPID->PID_OutMax;
    if (WhichPID->PID_Out <= -WhichPID->PID_OutMax)
        WhichPID->PID_Out = -WhichPID->PID_OutMax;

    if (WhichPID->PID_Out - WhichPID->PID_lastout > WhichPID->PID_OutStep)    //PID输出步长限制
    {
        WhichPID->PID_Out = WhichPID->PID_lastout + WhichPID->PID_OutStep;
    }
    if (WhichPID->PID_Out - WhichPID->PID_lastout < -WhichPID->PID_OutStep)
    {
        WhichPID->PID_Out = WhichPID->PID_lastout + -WhichPID->PID_OutStep;
    }

    WhichPID->PID_lastout = WhichPID->PID_Out;

    return WhichPID->PID_Out;
}

/*
* @name   Double_Param_PID
* @brief  串级PID
* @param  WhichPID PID结构体指针
* @retval None
*/
float PIDc::Double_Pos_Spd_PID(PID_t *SpdParam,PID_t *PosParam, float Pos_Input, float Pos_Target, const float Spd_Input)
{
    PID_Update(PosParam,Pos_Input,Pos_Target);
    PID_PositionPID(PosParam);
    PID_Update(SpdParam,Spd_Input,PosParam->PID_Out);  //Target如此赋值是为让位置环的Erroe_Now和input相等，Error_Now=Target - NowInput
    PID_PositionPID(SpdParam);
    return SpdParam->PID_Out;
}

/*
 * 单环位置式PID
 */
float PIDc::Single_Position_PID(PID_t *PosParam, float Pos_Input, float Pos_Target)
{
    PID_Update(PosParam,Pos_Input,Pos_Target);
    PID_PositionPID(PosParam);

    return PosParam->PID_Out;
}

/*
 * 单环位置式PID
 */
float PIDc::Single_Speed_PID(PID_t *SpdParam, float Spd_Input, float Spd_Target)
{
    PID_Update(SpdParam,Spd_Input,Spd_Target);
    PID_PositionPID(SpdParam);
    return SpdParam->PID_Out;
}

/*
 * 单环位置式PID
 */
float PIDc::Single_SpeedRamp_PID(PID_t *SpdParam, float Spd_Input, float Spd_Target,float Step)
{
    PID_Ramp_Update(SpdParam,Spd_Input,Spd_Target,Step);
    PID_PositionPID(SpdParam);
    return SpdParam->PID_Out;
}
