#pragma once
#include <gsKit.h>
#include "game.h"
void render_init(GSGLOBAL* gs);
void render_loading(GSGLOBAL* gs,float progress,float elapsed);
void render_menu(GSGLOBAL* gs,int selected,float elapsed);
void render_settings(GSGLOBAL* gs,int selected,GTsQuality quality,bool camera_shake,bool show_hud,bool sound_enabled,float elapsed);
void render_frame(GSGLOBAL* gs,const BikeState& bike,float elapsed,GTsMode mode,GTsQuality quality,bool camera_shake,bool show_hud);

void render_tutorial(GSGLOBAL* gs,float elapsed);
