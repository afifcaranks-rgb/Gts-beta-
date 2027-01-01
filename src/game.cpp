#include "game.h"
#include <math.h>

static BikeState bike;
static float air_time=0.0f;

void game_init(){
 bike.speed=0.0f;
 bike.distance=0.0f;
 bike.steering=0.0f;
 bike.elapsed=0.0f;
 bike.airborne=false;
 bike.finished=false;
 air_time=0.0f;
 rider_anim_init();
 rider_anim_update(0.0f,0.0f,false,bike.rider);
}

void game_update(float dt,float steer,bool accelerate,bool brake,bool jump,GTsMode mode){
 if(dt<0.0f)dt=0.0f;
 if(dt>0.05f)dt=0.05f;
 if(bike.finished)return;

 bike.elapsed+=dt;
 bike.steering=steer;
 if(bike.steering<-1.0f)bike.steering=-1.0f;
 if(bike.steering>1.0f)bike.steering=1.0f;

 if(accelerate)bike.speed+=10.0f*dt;
 if(brake)bike.speed-=19.0f*dt;
 if(!accelerate&&!brake)bike.speed-=1.4f*dt;
 if(bike.speed<0.0f)bike.speed=0.0f;
 if(bike.speed>48.0f)bike.speed=48.0f;

 if(jump&&bike.speed>7.0f&&!bike.airborne){
  bike.airborne=true;
  air_time=0.0f;
 }
 if(bike.airborne){
  air_time+=dt;
  if(air_time>0.72f){bike.airborne=false;air_time=0.0f;}
 }

 float speed_factor=bike.speed*dt;
 bike.distance+=speed_factor;
 // Arcade handling: steering slightly scrubs speed at high lean.
 bike.speed-=fabsf(steer)*bike.speed*0.035f*dt;
 if(bike.speed<0.0f)bike.speed=0.0f;

 // Race modes finish at the end of the downhill course. Free Ride is endless.
 if(mode!=MODE_FREE_RIDE&&bike.distance>=1200.0f){
  bike.distance=1200.0f;
  bike.finished=true;
 }
 rider_anim_update(dt,bike.speed,brake,bike.rider);
}

const BikeState& game_state(){return bike;}
