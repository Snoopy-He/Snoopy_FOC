//
// Created by 29358 on 25-12-26.
//

#ifndef FOC_DRV8313_HPP
#define FOC_DRV8313_HPP

#include "PWM.hpp"


class DRV8313_c {
public:
    void Init();
    void Open();
    void Close();
    void Channel_Set(uint8_t channel,float percent);

    enum{
        Channel_1,
        Channel_2,
        Channel_3
    }Channel;

private:

};

extern DRV8313_c DRV8313;

#endif //FOC_DRV8313_HPP
