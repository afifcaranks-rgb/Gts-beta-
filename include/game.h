#pragma once
#include "animation.h"
enum GTsMode { MODE_DOWNHILL_RACE=0, MODE_FREE_RIDE=1, MODE_TIME_TRIAL=2 };
enum GTsQuality { QUALITY_LOW=0, QUALITY_MEDIUM=1, QUALITY_HIGH=2 };
struct BikeState {
 float speed;
 float distance;
 float steering;
 float elapsed;
 float crash_timer;
 int crash_count;
 int collectibles;
 int checkpoint;
 float boost;
 bool airborne;
 bool crashed;
 bool finished;
 RiderPose rider;
};
void game_init();
void game_update(float dt,float steer,bool accelerate,bool brake,bool jump,GTsMode mode);
const BikeState& game_state();
