#include "game.h"
static BikeState bike;
void game_init(){
 bike.speed=0;bike.distance=0;bike.steering=0;bike.airborne=false;
 rider_anim_init();rider_anim_update(0,0,false,bike.rider);
}
void game_update(float dt,float steer,bool accelerate,bool brake,bool jump){
 if(dt<0)dt=0;if(dt>0.05f)dt=0.05f;
 bike.steering=steer;
 if(accelerate)bike.speed+=8.0f*dt;
 if(brake)bike.speed-=15.0f*dt;
 if(!accelerate&&!brake)bike.speed-=1.2f*dt;
 if(bike.speed<0)bike.speed=0;if(bike.speed>42)bike.speed=42;
 if(jump&&bike.speed>5)bike.airborne=true;
 if(bike.airborne){static float air_time=0;air_time+=dt;if(air_time>0.65f){bike.airborne=false;air_time=0;}}
 bike.distance+=bike.speed*dt;
 rider_anim_update(dt,bike.speed,brake,bike.rider);
}
const BikeState& game_state(){return bike;}
