#pragma once
#include "animation.h"
enum GTsMode { MODE_DOWNHILL_RACE=0, MODE_FREE_RIDE=1, MODE_TIME_TRIAL=2 };
struct BikeState {
 float speed; float distance; float steering; bool airborne; RiderPose rider;
};
void game_init();
void game_update(float dt,float steer,bool accelerate,bool brake,bool jump);
const BikeState& game_state();
