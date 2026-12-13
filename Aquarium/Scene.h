// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Canvas.h"
namespace world {
class Scene:public Canvas {
public:
    bool begin(int w,int h);
    void update(uint32_t dt);
    size_t memoryBytes() const { return sizeof(*this)+2*W*H; }
    void feed();
    void toggleNight() { night_=!night_; }
    int eaten() const { return eaten_; }
private:
    struct Fish { float x,y,vx,vy; };
    struct Pellet { float x,y; bool live; };
    Fish fish_[config::FishCount]{};
    Pellet food_[18]{};
    bool night_=false;
    int eaten_=0, batch_=0;
    uint32_t ms_=0,carry_=0;
    void step();
    void draw();
    void plant(int x,int y,int h,int id);
    void fish(int id);
};
}
