#include "animation.h"
#include <math.h>
static float clip_time=0.0f;
static RiderClip active_clip=RIDER_RIDE_CROUCH;
static float loop_phase(float t,float p){while(t>=p)t-=p;while(t<0)t+=p;return t/p;}
void rider_anim_init(){clip_time=0.0f;active_clip=RIDER_RIDE_CROUCH;}
void rider_anim_update(float dt,float speed,bool braking,RiderPose& p){
 if(dt<0)dt=0;if(dt>0.05f)dt=0.05f;
 RiderClip wanted=braking?RIDER_BRAKE_LEAN:(speed>3.0f?RIDER_PEDAL_CYCLE:RIDER_RIDE_CROUCH);
 if(wanted!=active_clip){active_clip=wanted;clip_time=0.0f;}else clip_time+=dt;
 float phase=loop_phase(clip_time,0.82f)*6.2831853f;
 float wave=phase*(speed>0.5f?(0.65f+speed/42.0f):0.65f);
 p.clip=active_clip;p.time=clip_time;
 if(active_clip==RIDER_BRAKE_LEAN){
  p.spine=16;p.chest=-17;p.arm=13;p.thigh_left=12;p.thigh_right=-12;p.shin_left=-8;p.shin_right=8;p.head=-5;
 }else if(active_clip==RIDER_PEDAL_CYCLE){
  p.spine=6+1.5f*sinf(wave*2);p.chest=-8;p.arm=9;
  p.thigh_left=30*sinf(wave);p.thigh_right=30*sinf(wave+3.1415926f);
  p.shin_left=-22*sinf(wave+0.65f);p.shin_right=-22*sinf(wave+3.7915926f);p.head=-2;
 }else{
  p.spine=5;p.chest=-7;p.arm=8;p.thigh_left=7;p.thigh_right=-7;p.shin_left=-3;p.shin_right=3;p.head=0;
 }
}
