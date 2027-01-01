#pragma once
#include "animation.h"
struct BikeState {
 float speed; float distance; float steering; bool airborne; RiderPose rider;
};
void game_init();
void game_update(float dt,float steer,bool accelerate,bool brake,bool jump);
const BikeState& game_state();
