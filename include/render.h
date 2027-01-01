#pragma once
#include <gsKit.h>
#include "game.h"
void render_init(GSGLOBAL* gs);
void render_menu(GSGLOBAL* gs,int selected,float elapsed);
void render_frame(GSGLOBAL* gs,const BikeState& bike,float elapsed,GTsMode mode);
