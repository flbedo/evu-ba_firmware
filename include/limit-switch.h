#pragma once
#include "board-pin.h"
#include "bmcu_gpio.h"

class LimitSwitch {
public:
    LimitSwitch();

    void init(BoardPin pin);
    bool isTriggered();

private:
    BoardPin pin_;
    GPIO_TypeDef* port_ = nullptr;
};