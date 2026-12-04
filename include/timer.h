#pragma once

class Timer {
public:
    Timer();
    
    void init();
    void start(void (*callback)());
    void stop();
};
