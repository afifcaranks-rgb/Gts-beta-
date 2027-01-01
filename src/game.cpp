#include "game.h"
#include <math.h>

static BikeState bike;
static float air_time=0.0f;
static float lateral=0.0f;
static const float obstacles[]={245.0f,498.0f,765.0f,1018.0f};
static const float pickup_positions[]={130.0f,355.0f,610.0f,875.0f,1090.0f};
static bool pickup_taken[5];

void game_init(){
 bike.speed=0.0f;
 bike.distance=0.0f;
 bike.steering=0.0f;
 bike.elapsed=0.0f;
 bike.crash_timer=0.0f;
 bike.crash_count=0;
 bike.collectibles=0;
 bike.checkpoint=0;
 bike.boost=0.0f;
 for(int i=0;i<5;i++)pickup_taken[i]=false;
 bike.airborne=false;
 bike.crashed=false;
 bike.finished=false;
 air_time=0.0f;
 lateral=0.0f;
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

 if(bike.crashed){
  bike.crash_timer-=dt;
  bike.speed*=0.90f;
  bike.airborne=false;
  if(bike.crash_timer<=0.0f){
   bike.crashed=false;
   bike.crash_timer=0.0f;
   bike.speed=0.0f;
  }
  rider_anim_update(dt,0.0f,true,bike.rider);
  return;
 }

 if(accelerate)bike.speed+=10.0f*dt;
 if(jump && bike.boost>0.15f){bike.speed+=bike.boost*7.0f;bike.boost=0.0f;}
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

 lateral+=steer*dt*1.65f;
 if(lateral<-1.0f)lateral=-1.0f;
 if(lateral>1.0f)lateral=1.0f;
 float previous=bike.distance;
 bike.distance+=bike.speed*dt;
 while(bike.checkpoint<4 && bike.distance>=(bike.checkpoint+1)*300.0f)bike.checkpoint++;
 for(int p=0;p<5;p++){
  if(!pickup_taken[p] && previous<pickup_positions[p] && bike.distance>=pickup_positions[p] && fabsf(lateral)<0.55f){
   pickup_taken[p]=true;bike.collectibles++;bike.boost+=0.20f;if(bike.boost>1.0f)bike.boost=1.0f;
  }
 }
 bike.speed-=fabsf(steer)*bike.speed*0.035f*dt;
 if(bike.speed<0.0f)bike.speed=0.0f;

 // Obstacles are placed on the middle line. Steering left or right avoids them.
 if(!bike.airborne){
  for(unsigned int i=0;i<sizeof(obstacles)/sizeof(obstacles[0]);i++){
   if(previous<obstacles[i] && bike.distance>=obstacles[i] && fabsf(lateral)<0.34f && bike.speed>9.0f){
    bike.crashed=true;
    bike.crash_timer=2.25f;
    bike.crash_count++;
    bike.speed=0.0f;
    break;
   }
  }
 }
 if(mode!=MODE_FREE_RIDE&&bike.distance>=1200.0f){
  bike.distance=1200.0f;
  bike.finished=true;
 }
 rider_anim_update(dt,bike.speed,brake,bike.rider);
}

const BikeState& game_state(){return bike;}
