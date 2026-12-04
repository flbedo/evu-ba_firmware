#pragma once

class Controller {
private:
    float k1_, k2_, k3_, k4_;
    float integral_;

public:
    Controller();
    
    void init();
    float compute(float angle, float angVel, float pos, float vel);
    void setGains(float k1, float k2, float k3, float k4);
};
