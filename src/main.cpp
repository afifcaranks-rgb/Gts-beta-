#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <libpad.h>
#include <gsKit.h>
#include "game.h"

static unsigned char pad_buffer[256] __attribute__((aligned(64)));
static padButtonStatus buttons;

int main(int, char**) {
    SifInitRpc(0);
    padInit(0);
    padPortOpen(0, 0, pad_buffer);

    GSGLOBAL* gs = gsKit_init_global();
    gs->PSM = GS_PSM_CT32;
    gs->ZBuffering = GS_SETTING_OFF;
    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);

    game_init();
    u32 old_buttons = 0;

    while (true) {
        int state = padGetState(0, 0);
        if (state == PAD_STATE_STABLE || state == PAD_STATE_FINDCTP1) {
            padRead(0, 0, &buttons);
        }

        const u32 pressed = buttons.btns;
        const float steer = (buttons.ljoy_h - 128) / 128.0f;
        const bool accelerate = !(pressed & PAD_CROSS);
        const bool brake = !(pressed & PAD_SQUARE);
        const bool jump = (!(pressed & PAD_CIRCLE) && (old_buttons & PAD_CIRCLE));
        old_buttons = pressed;

        game_update(1.0f / 60.0f, steer, accelerate, brake, jump);

        gsKit_clear(gs, GS_SETREG_RGBAQ(22, 38, 30, 0x80, 0));
        gsKit_sync_flip(gs);
    }
    return 0;
}
