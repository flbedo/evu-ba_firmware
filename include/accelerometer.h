#pragma once

class Accelerometer {
private:
    float offsetX_, offsetY_, offsetZ_;
    float filteredAngle_;
    float filteredVelocity_;

public:
    Accelerometer();
    
    void init();
    float readAngle();
    float readAngularVelocity();
};