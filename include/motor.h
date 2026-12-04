#pragma once

class Motor {
    private:
    float currentSpeed_;
    bool isEnabled_;

public:
    Motor();
    
    void init();
    void setSpeed(float speed);
    void stop(); 
};