#include "motor.h"
#include "encoder.h"
#include "accelerometer.h"
#include "controller.h"
#include "timer.h"


Motor motor;
Encoder encoder;
Accelerometer accelerometer;
Controller controller;
Timer timer;

void timerCallback()
{
    float motor_position = encoder.readPosition();
    float motor_velocity = encoder.readVelocity();
    float angle = accelerometer.readAngle();
    float angle_velocity = accelerometer.readAngularVelocity();
    
    float target_speed = controller.compute(angle, angle_velocity, motor_position, motor_velocity);
    
    motor.setSpeed(target_speed);
}

int main()
{
    motor.init();
    encoder.init();
    accelerometer.init();
    controller.init();
    timer.init();

    timer.start(timerCallback);

    
    return 0;
}