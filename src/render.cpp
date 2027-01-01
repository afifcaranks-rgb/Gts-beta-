#include "render.h"
#include <math.h>

static u64 rgba(int r,int g,int b){return GS_SETREG_RGBAQ(r,g,b,0x80,0);}
static float clampf(float v,float a,float b){return v<a?a:(v>b?b:v);}
static void line(GSGLOBAL* gs,float x,float y,float X,float Y,u64 c){gsKit_prim_line_3d(gs,x,y,2,X,Y,2,c);}
static void rect(GSGLOBAL* gs,float x,float y,float X,float Y,u64 c){gsKit_prim_sprite(gs,x,y,X,Y,1,c);}

static void wheel(GSGLOBAL* gs,float x,float y,float r,u64 tire,u64 spoke,int detail){
 const int n=detail==QUALITY_HIGH?32:(detail==QUALITY_MEDIUM?24:16);
 float px=x+r,py=y;
 for(int i=1;i<=n;i++){
  float a=6.2831853f*i/n,nx=x+r*cosf(a),ny=y+r*sinf(a);
  line(gs,px,py,nx,ny,tire);px=nx;py=ny;
 }
 int spokes=detail==QUALITY_HIGH?16:8;
 for(int i=0;i<spokes;i++){
  float a=6.2831853f*i/spokes;
  line(gs,x,y,x+r*.91f*cosf(a),y+r*.91f*sinf(a),spoke);
 }
}

static void mountain_bg(GSGLOBAL* gs,float w,float h,float t,GTsQuality quality){
 gsKit_clear(gs,rgba(112,167,199));
 gsKit_prim_triangle(gs,0,h*.56f,w*.20f,h*.12f,w*.48f,h*.57f,8,rgba(75,99,101));
 gsKit_prim_triangle(gs,w*.27f,h*.58f,w*.56f,h*.08f,w*.88f,h*.58f,8,rgba(61,85,83));
 gsKit_prim_triangle(gs,w*.62f,h*.57f,w*.84f,h*.22f,w,h*.58f,8,rgba(83,108,99));
 gsKit_prim_triangle(gs,0,h*.55f,w*.5f,h*.42f,w,h*.56f,8,rgba(54,93,68));
 rect(gs,0,h*.58f,w,h,rgba(34,73,47));
 int trees=quality==QUALITY_HIGH?34:(quality==QUALITY_MEDIUM?20:10);
 for(int i=0;i<trees;i++){
  float x=(i*97+(int)(t*13))%(int)w;
  float y=h*.59f+(i%5)*h*.065f;
  float s=quality==QUALITY_HIGH?1.0f:(quality==QUALITY_MEDIUM?.8f:.6f);
  line(gs,x,y,x-11*s,y+28*s,rgba(20,54,36));
  line(gs,x,y,x+11*s,y+28*s,rgba(20,54,36));
  line(gs,x-11*s,y+28*s,x+11*s,y+28*s,rgba(20,54,36));
  if(quality==QUALITY_HIGH){
   line(gs,x,y+8,x-15,y+31,rgba(27,66,40));
   line(gs,x,y+8,x+15,y+31,rgba(27,66,40));
  }
 }
}

static void glyph(GSGLOBAL* gs,char ch,int x,int y,int s,u64 color){
 static const unsigned char font[26][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31}};
 if(ch>='a'&&ch<='z')ch-=32;
 if(ch<'A'||ch>'Z')return;
 int id=ch-'A';
 for(int row=0;row<7;row++)for(int col=0;col<5;col++)
  if(font[id][row]&(1<<(4-col)))
   rect(gs,x+col*s,y+row*s,x+(col+1)*s-1,y+(row+1)*s-1,color);
}
static void label(GSGLOBAL* gs,const char* str,int x,int y,int scale,u64 color){
 for(int i=0;str[i];i++){if(str[i]!=' ')glyph(gs,str[i],x,y,scale,color);x+=6*scale;}
}
static const char* quality_name(GTsQuality q){
 return q==QUALITY_HIGH?"HIGH":(q==QUALITY_MEDIUM?"MEDIUM":"LOW");
}

void render_init(GSGLOBAL*){}

void render_loading(GSGLOBAL* gs,float progress,float elapsed){
 float w=gs->Width,h=gs->Height;
 mountain_bg(gs,w,h,elapsed,QUALITY_HIGH);
 rect(gs,w*.10f,h*.18f,w*.90f,h*.78f,rgba(7,17,23));
 label(gs,"GTS",w*.17f,h*.27f,6,rgba(245,246,238));
 label(gs,"LOADING RACE",w*.17f,h*.47f,2,rgba(225,231,220));
 rect(gs,w*.17f,h*.62f,w*.83f,h*.66f,rgba(55,65,62));
 rect(gs,w*.18f,h*.63f,w*.18f+w*.64f*clampf(progress,0,1),h*.65f,rgba(205,76,43));
 label(gs,"PREPARING TRACK",w*.17f,h*.71f,1,rgba(240,240,230));
}

void render_menu(GSGLOBAL* gs,int selected,float elapsed){
 float w=gs->Width,h=gs->Height;
 mountain_bg(gs,w,h,elapsed,QUALITY_HIGH);
 rect(gs,w*.07f,h*.06f,w*.93f,h*.34f,rgba(7,17,23));
 label(gs,"GTS",w*.12f,h*.10f,6,rgba(244,247,242));
 label(gs,"DOWNHILL",w*.12f,h*.24f,2,rgba(220,225,219));
 const char* names[6]={"DOWNHILL RACE","FREE RIDE","TIME TRIAL","SETTINGS","TUTORIAL","EXIT"};
 for(int i=0;i<5;i++){
  float y=h*.43f+i*h*.095f;
  if(i==selected)rect(gs,w*.10f,y-4,w*.68f,y+27,rgba(186,52,34));
  else rect(gs,w*.10f,y-4,w*.68f,y+27,rgba(18,31,32));
  label(gs,names[i],w*.14f,y+3,2,rgba(245,245,235));
 }
 label(gs,"UP DOWN SELECT",w*.10f,h*.91f,1,rgba(235,239,229));
}

void render_settings(GSGLOBAL* gs,int selected,GTsQuality quality,bool camera_shake,bool show_hud,bool sound_enabled,float elapsed){
 float w=gs->Width,h=gs->Height;
 mountain_bg(gs,w,h,elapsed,quality);
 rect(gs,w*.08f,h*.10f,w*.92f,h*.80f,rgba(7,17,23));
 label(gs,"SETTINGS",w*.14f,h*.17f,3,rgba(250,250,240));
 const char* names[4]={"GRAPHICS QUALITY","CAMERA SHAKE","HUD DISPLAY","SOUND"};
 const char* values[4]={quality_name(quality),camera_shake?"ON":"OFF",show_hud?"ON":"OFF",sound_enabled?"ON":"OFF"};
 for(int i=0;i<4;i++){
  float y=h*.34f+i*h*.115f;
  if(i==selected)rect(gs,w*.12f,y-7,w*.87f,y+34,rgba(186,52,34));
  label(gs,names[i],w*.16f,y,2,rgba(240,240,230));
  label(gs,values[i],w*.69f,y,2,rgba(255,220,140));
 }
 label(gs,"LEFT RIGHT CHANGE",w*.14f,h*.80f,1,rgba(235,239,229));
 label(gs,"START BACK",w*.14f,h*.86f,1,rgba(235,239,229));
}

void render_frame(GSGLOBAL* gs,const BikeState& bike,float elapsed,GTsMode mode,GTsQuality quality,bool camera_shake,bool show_hud){
 const float w=gs->Width,h=gs->Height,horizon=h*.34f;
 float shake=camera_shake&&bike.speed>20.0f?sinf(elapsed*31.0f)*2.0f:0.0f;
 float sway=bike.steering*16.0f+shake;
 mountain_bg(gs,w,h,elapsed,quality);
 gsKit_prim_triangle(gs,0,horizon,w*.43f,h,w*.57f,h,5,rgba(115,87,55));
 // Layered trail edges and perspective dirt ruts.
 int segments=quality==QUALITY_HIGH?14:(quality==QUALITY_MEDIUM?9:5);
 for(int i=0;i<segments;i++){
  float t=(i+1)/(float)(segments+1),y=horizon+t*(h-horizon);
  float half=7+t*w*.19f,c=w*.5f+sway*t;
  line(gs,c-half,y,c-half*.88f,y+2+t*8,rgba(191,155,103));
  line(gs,c+half,y,c+half*.88f,y+2+t*8,rgba(191,155,103));
  line(gs,c-half*.35f,y,c-half*.27f,y+10+t*9,rgba(132,99,64));
  line(gs,c+half*.35f,y,c+half*.27f,y+10+t*9,rgba(132,99,64));
 }
 if(quality!=QUALITY_LOW){
  for(int i=0;i<7;i++){
   float x=(i*83+(int)(elapsed*65))%(int)w;
   float y=h*.47f+(i%3)*h*.13f;
   rect(gs,x,y,x+5,y+3,rgba(91,82,65));
  }
 }
 float cx=w*.5f+sway,by=h*.80f+(bike.airborne?-25:0),r=clampf(w*.052f,13,24);
 float rx=cx-r*1.65f,fx=cx+r*1.65f,wy=by;
 u64 tire=rgba(18,20,22),metal=rgba(175,181,181),red=rgba(218,55,36),dark=rgba(45,48,51);
 wheel(gs,rx,wy,r,tire,metal,quality);wheel(gs,fx,wy,r,tire,metal,quality);
 float bbx=cx-r*.15f,bby=by-r*.05f,sx=cx-r*.72f,sy=by-r*1.15f,hx=cx+r*.82f,hy=by-r*1.18f,bx=cx+r*1.25f,yy=by-r*1.55f;
 line(gs,rx,wy,bbx,bby,dark);line(gs,rx,wy,sx,sy,red);line(gs,sx,sy,hx,hy,red);line(gs,bbx,bby,hx,hy,red);line(gs,bbx,bby,sx,sy,red);
 line(gs,hx,hy,fx,wy,metal);line(gs,hx+r*.1f,hy-r*.12f,fx,wy,metal);line(gs,hx,hy,bx,yy,metal);line(gs,bx-r*.22f,yy,bx+r*.22f,yy,dark);
 line(gs,sx-r*.22f,sy-r*.08f,sx+r*.18f,sy-r*.08f,dark);line(gs,bbx,bby,bbx+r*.2f,bby+r*.22f,metal);
 u64 jersey=rgba(35,72,145),pants=rgba(30,35,42);
 if(bike.crashed){
  float fallx=cx+r*2.0f, fally=by-r*.25f;
  line(gs,fallx-r*.85f,fally,fallx+r*.55f,fally+r*.08f,jersey);
  line(gs,fallx-r*.35f,fally,fallx-r*.75f,fally-r*.42f,jersey);
  line(gs,fallx+r*.10f,fally+r*.02f,fallx+r*.52f,fally+r*.38f,pants);
  line(gs,fallx-r*.12f,fally+r*.02f,fallx-r*.52f,fally+r*.38f,pants);
  rect(gs,fallx+r*.48f,fally-r*.16f,fallx+r*.78f,fally+r*.12f,rgba(225,177,132));
  line(gs,fallx+r*.42f,fally-r*.12f,fallx+r*.82f,fally-r*.12f,rgba(220,48,30));
 } else {
  float bob=2*sinf(elapsed*8)*(bike.speed>2?1:.2f),lean=bike.rider.spine*.18f;
  float hipx=sx+r*.25f,hipy=sy-r*.20f+bob,shx=hipx-r*.05f+lean,shy=hipy-r*.95f,headx=shx+r*.08f,heady=shy-r*.28f;
  line(gs,hipx,hipy,shx,shy,jersey);line(gs,shx,shy,headx,heady,jersey);
  rect(gs,headx-5,heady-6,headx+5,heady+5,rgba(225,177,132));
  line(gs,headx-6,heady-2,headx+6,heady-2,rgba(220,48,30));
  float elx=shx-r*.4f,ely=shy+r*.25f,erx=shx+r*.4f,ery=shy+r*.25f;
  line(gs,shx,shy,elx,ely,jersey);line(gs,elx,ely,bx-r*.12f,yy,jersey);
  line(gs,shx,shy,erx,ery,jersey);line(gs,erx,ery,bx+r*.12f,yy,jersey);
  float phase=bike.rider.time*8,klx=hipx-r*.18f,kry=hipy+r*.45f,krx=hipx+r*.18f;
  float flx=bbx+r*.28f*cosf(phase),fly=bby+r*.28f*sinf(phase),frx=bbx-r*.28f*cosf(phase),fry=bby-r*.28f*sinf(phase);
  line(gs,hipx,hipy,klx,kry,pants);line(gs,klx,kry,flx,fly,pants);
  line(gs,hipx,hipy,krx,kry,pants);line(gs,krx,kry,frx,fry,pants);
 }

 if(show_hud){
  rect(gs,12,12,145,27,rgba(12,20,20));
  rect(gs,14,14,14+129*clampf(bike.speed/48.0f,0,1),25,rgba(221,181,62));
  rect(gs,w-148,12,w-12,27,rgba(12,20,20));
  rect(gs,w-146,14,w-146+132*clampf(bike.distance/1200.0f,0,1),25,rgba(75,165,100));
  label(gs,mode==MODE_DOWNHILL_RACE?"DOWNHILL RACE":(mode==MODE_FREE_RIDE?"FREE RIDE":"TIME TRIAL"),16,34,1,rgba(255,255,245));
  label(gs,"PICKUPS",16,46,1,rgba(255,220,130));
  rect(gs,16,58,106,65,rgba(12,20,20));
  rect(gs,18,60,18+86*clampf(bike.boost,0,1),63,rgba(45,170,205));
 }
 if(bike.crashed){
  rect(gs,w*.24f,h*.32f,w*.76f,h*.62f,rgba(8,18,20));
  label(gs,"WIPEOUT",w*.34f,h*.39f,3,rgba(255,190,105));
  label(gs,"RIDER DOWN",w*.34f,h*.49f,1,rgba(245,245,235));
  label(gs,"RECOVERING",w*.34f,h*.55f,1,rgba(245,245,235));
 }
 if(bike.finished){
  rect(gs,w*.24f,h*.34f,w*.76f,h*.61f,rgba(8,18,20));
  label(gs,"FINISH",w*.36f,h*.40f,4,rgba(255,225,120));
  label(gs,"CROSS MENU",w*.34f,h*.52f,1,rgba(245,245,235));
 }
}

void render_tutorial(GSGLOBAL* gs,float elapsed){
 float w=gs->Width,h=gs->Height;
 mountain_bg(gs,w,h,elapsed,QUALITY_MEDIUM);
 rect(gs,w*.07f,h*.07f,w*.93f,h*.88f,rgba(7,17,23));
 label(gs,"HOW TO PLAY",w*.13f,h*.12f,3,rgba(250,250,240));
 label(gs,"LEFT STICK STEER",w*.13f,h*.28f,2,rgba(245,245,235));
 label(gs,"CROSS ACCELERATE",w*.13f,h*.39f,2,rgba(245,245,235));
 label(gs,"SQUARE BRAKE",w*.13f,h*.50f,2,rgba(245,245,235));
 label(gs,"CIRCLE JUMP",w*.13f,h*.61f,2,rgba(245,245,235));
 label(gs,"AVOID ROCKS AND TREES",w*.13f,h*.72f,1,rgba(255,211,130));
 label(gs,"COLLECT BOOST PICKUPS",w*.13f,h*.78f,1,rgba(255,211,130));
 label(gs,"START OR CROSS BACK",w*.13f,h*.85f,1,rgba(235,239,229));
}
