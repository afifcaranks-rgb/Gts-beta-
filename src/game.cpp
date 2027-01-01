#include "game.h"

static BikeState bike;

void game_init() {
    bike.speed = 0.0f;
    bike.distance = 0.0f;
    bike.steering = 0.0f;
    bike.airborne = false;
}

void game_update(float dt, float steer, bool accelerate, bool brake, bool jump) {
    if (dt < 0.0f) dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f;

    bike.steering = steer;
    if (accelerate) bike.speed += 8.0f * dt;
    if (brake) bike.speed -= 15.0f * dt;
    if (!accelerate && !brake) bike.speed -= 1.2f * dt;

    if (bike.speed < 0.0f) bike.speed = 0.0f;
    if (bike.speed > 42.0f) bike.speed = 42.0f;

    if (jump && bike.speed > 5.0f) bike.airborne = true;
    if (bike.airborne) {
        // Placeholder airtime timer; landing/collision will be added with physics.
        static float air_time = 0.0f;
        air_time += dt;
        if (air_time > 0.65f) {
            bike.airborne = false;
            air_time = 0.0f;
        }
    }

    bike.distance += bike.speed * dt;
}

const BikeState& game_state() {
    return bike;
}
