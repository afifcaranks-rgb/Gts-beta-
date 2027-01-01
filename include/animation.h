#pragma once
enum RiderClip { RIDER_RIDE_CROUCH=0, RIDER_PEDAL_CYCLE=1, RIDER_BRAKE_LEAN=2 };
struct RiderPose {
 float spine, chest, arm, thigh_left, thigh_right, shin_left, shin_right, head;
 RiderClip clip; float time;
};
void rider_anim_init();
void rider_anim_update(float dt,float speed,bool braking,RiderPose& pose);
