#include "render.h"
#include <math.h>

static u64 rgba(int r, int g, int b) {
    return GS_SETREG_RGBAQ(r, g, b, 0x80, 0);
}

static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void render_init(GSGLOBAL*) {}

void render_frame(GSGLOBAL* gs, const BikeState& bike, float elapsed) {
    const float w = (float)gs->Width;
    const float h = (float)gs->Height;
    const float horizon = h * 0.34f;
    const float sway = bike.steering * 13.0f;

    gsKit_clear(gs, rgba(105, 157, 190));

    // Distant mountain silhouettes.
    gsKit_prim_triangle(gs, 0, horizon + 80, w * .30f, horizon - 65, w * .55f, horizon + 80, 8, rgba(67, 91, 83));
    gsKit_prim_triangle(gs, w * .28f, horizon + 80, w * .62f, horizon - 105, w, horizon + 80, 8, rgba(76, 101, 88));

    // Forest slopes and the downhill dirt corridor.
    gsKit_prim_triangle(gs, 0, horizon, w * .43f, h, w * .57f, h, 10, rgba(39, 79, 48));
    gsKit_prim_triangle(gs, w * .57f, h, w * .72f, horizon, w, h, 10, rgba(34, 70, 44));
    gsKit_prim_triangle(gs, w * .43f, h, w * .50f, horizon + 18, w * .57f, h, 5, rgba(115, 87, 55));

    // Track perspective markers.
    for (int i = 0; i < 7; ++i) {
        float t = (float)(i + 1) / 8.0f;
        float y = horizon + t * (h - horizon);
        float half = 7.0f + t * w * .17f;
        float center = w * .5f + sway * t;
        gsKit_prim_line_3d(gs, center - half, y, 4, center - half * .88f, y + 2.0f + t * 8.0f, 4, rgba(191, 155, 103));
        gsKit_prim_line_3d(gs, center + half, y, 4, center + half * .88f, y + 2.0f + t * 8.0f, 4, rgba(191, 155, 103));
    }

    // Simple stylized rider and bike silhouette, drawn as original primitives.
    const float cx = w * .5f + sway;
    const float by = h * .78f + (bike.airborne ? -24.0f : 0.0f);
    const u64 tire = rgba(20, 23, 25);
    const u64 frame = rgba(205, 48, 35);
    const u64 rider = rgba(31, 56, 112);
    const float wheel = clampf(w * .055f, 13.0f, 24.0f);
    gsKit_prim_line_3d(gs, cx - wheel * 1.6f, by, 2, cx + wheel * 1.6f, by, 2, tire);
    gsKit_prim_line_3d(gs, cx - wheel * 1.6f, by, 2, cx - wheel * .15f, by - wheel * 1.25f, 2, frame);
    gsKit_prim_line_3d(gs, cx + wheel * 1.6f, by, 2, cx - wheel * .15f, by - wheel * 1.25f, 2, frame);
    gsKit_prim_line_3d(gs, cx - wheel * .15f, by - wheel * 1.25f, 2, cx + wheel * 1.0f, by - wheel * 1.15f, 2, frame);
    gsKit_prim_line_3d(gs, cx - wheel * .15f, by - wheel * 1.25f, 2, cx + wheel * .2f, by - wheel * 2.45f, 2, rider);
    gsKit_prim_line_3d(gs, cx + wheel * .2f, by - wheel * 2.45f, 2, cx + wheel * 1.2f, by - wheel * 1.65f, 2, rider);
    gsKit_prim_line_3d(gs, cx + wheel * 1.2f, by - wheel * 1.65f, 2, cx + wheel * .9f, by - wheel * 1.15f, 2, rider);
    gsKit_prim_sprite(gs, cx - 4, by - wheel * 2.9f, cx + 4, by - wheel * 2.65f, 2, rgba(226, 177, 129));

    // Speed HUD bars.
    const float speed = clampf(bike.speed / 42.0f, 0.0f, 1.0f);
    gsKit_prim_sprite(gs, 18, 18, 178, 31, 1, rgba(16, 24, 24));
    gsKit_prim_sprite(gs, 20, 20, 20 + 156 * speed, 29, 1, rgba(220, 185, 70));
    gsKit_prim_sprite(gs, w - 150, 18, w - 18, 31, 1, rgba(16, 24, 24));
    gsKit_prim_sprite(gs, w - 148, 20, w - 148 + 128 * (bike.distance / 120.0f), 29, 1, rgba(75, 165, 100));
    (void)elapsed;
}
