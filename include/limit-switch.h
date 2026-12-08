#pragma once

class LimitSwitch {
public:
    LimitSwitch();

    void init(int pin);
    bool isTriggered();

private:
    int pin;
};