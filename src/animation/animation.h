#pragma once
#include "../timer/timer.h"

class Animation
{
private:
    /* data */
    Timer timer;
    int frameCount;
public:
    Animation(): timer(0), frameCount(0) {};
    Animation(int frameCount, float length): timer(length), frameCount(frameCount) {}

    float getlength() const { return timer.getLength(); }
    int currentFrame() const { return static_cast<int>(timer.getTime() / (timer.getLength() / frameCount)) % frameCount; }
    void step(float deltaTime) { timer.step(deltaTime); }

};

