#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <libpad.h>
#include <gsKit.h>
#include "game.h"
#include "render.h"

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
    game_init(); render_init(gs);

    int selected=0;
    int setting_selected=0;
    bool playing=false;
    bool settings_screen=false;
    GTsMode mode=MODE_DOWNHILL_RACE;
    GTsQuality quality=QUALITY_HIGH;
    bool camera_shake=true;
    bool show_hud=true;
    u32 old_buttons=0;
    float elapsed=0.0f;

    while(true) {
        const int state=padGetState(0,0);
        if(state==PAD_STATE_STABLE || state==PAD_STATE_FINDCTP1) padRead(0,0,&buttons);
        const u32 pressed=buttons.btns;
        const u32 just_pressed=pressed & ~old_buttons;
        const float dt=1.0f/60.0f;
        elapsed+=dt;

        if(settings_screen) {
            if(just_pressed & PAD_UP) setting_selected=(setting_selected+2)%3;
            if(just_pressed & PAD_DOWN) setting_selected=(setting_selected+1)%3;
            if(just_pressed & PAD_LEFT) {
                if(setting_selected==0) quality=(GTsQuality)((quality+2)%3);
                if(setting_selected==1) camera_shake=!camera_shake;
                if(setting_selected==2) show_hud=!show_hud;
            }
            if(just_pressed & PAD_RIGHT) {
                if(setting_selected==0) quality=(GTsQuality)((quality+1)%3);
                if(setting_selected==1) camera_shake=!camera_shake;
                if(setting_selected==2) show_hud=!show_hud;
            }
            if(just_pressed & PAD_CROSS) {
                if(setting_selected==0) quality=(GTsQuality)((quality+1)%3);
                if(setting_selected==1) camera_shake=!camera_shake;
                if(setting_selected==2) show_hud=!show_hud;
            }
            if(just_pressed & PAD_START) settings_screen=false;
        } else if(!playing) {
            if(just_pressed & PAD_UP) selected=(selected+4)%5;
            if(just_pressed & PAD_DOWN) selected=(selected+1)%5;
            if(just_pressed & PAD_CROSS) {
                if(selected<3) {
                    mode=(GTsMode)selected;
                    game_init();
                    playing=true;
                } else if(selected==3) {
                    settings_screen=true;
                } else {
                    // Exit to the PS2 browser by returning from the main loop.
                    break;
                }
            }
        } else {
            if(just_pressed & PAD_START) playing=false;
            const float steer=(buttons.ljoy_h-128)/128.0f;
            const bool accelerate=!(pressed & PAD_CROSS);
            const bool brake=!(pressed & PAD_SQUARE);
            const bool jump=(just_pressed & PAD_CIRCLE)!=0;
            game_update(dt,steer,accelerate,brake,jump,mode);
            if(game_state().finished && (just_pressed & PAD_CROSS)) playing=false;
        }
        old_buttons=pressed;
        if(playing) render_frame(gs,game_state(),elapsed,mode,quality,camera_shake,show_hud);
        else if(settings_screen) render_settings(gs,setting_selected,quality,camera_shake,show_hud,elapsed);
        else render_menu(gs,selected,elapsed);
        gsKit_sync_flip(gs);
    }
    return 0;
}
