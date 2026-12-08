#include "motor.h"
#include "encoder.h"
#include "controller.h"
#include "timer.h"


Motor motor;
Encoder encoder;
Controller controller;
Timer timer;

void timerCallback()
{
}

int main()
{
    motor.init();
    encoder.init();
    controller.init();
    timer.init();

    timer.start(timerCallback);

    
    return 0;
}