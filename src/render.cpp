#include "render.h"
#include <math.h>
static u64 rgba(int r,int g,int b){return GS_SETREG_RGBAQ(r,g,b,0x80,0);}
static float clampf(float v,float a,float b){return v<a?a:(v>b?b:v);}
static void line(GSGLOBAL* gs,float x,float y,float X,float Y,u64 c){gsKit_prim_line_3d(gs,x,y,2,X,Y,2,c);}
static void rect(GSGLOBAL* gs,float x,float y,float X,float Y,u64 c){gsKit_prim_sprite(gs,x,y,X,Y,1,c);}
static void wheel(GSGLOBAL* gs,float x,float y,float r,u64 tire,u64 spoke){
 const int n=24;float px=x+r,py=y;
 for(int i=1;i<=n;i++){float a=6.2831853f*i/n,nx=x+r*cosf(a),ny=y+r*sinf(a);line(gs,px,py,nx,ny,tire);px=nx;py=ny;}
 for(int i=0;i<12;i++){float a=6.2831853f*i/12;line(gs,x,y,x+r*.91f*cosf(a),y+r*.91f*sinf(a),spoke);}
}
static void mountain_bg(GSGLOBAL* gs,float w,float h,float t){
 gsKit_clear(gs,rgba(112,167,199));
 gsKit_prim_triangle(gs,0,h*.56f,w*.20f,h*.12f,w*.48f,h*.57f,8,rgba(75,99,101));
 gsKit_prim_triangle(gs,w*.27f,h*.58f,w*.56f,h*.08f,w*.88f,h*.58f,8,rgba(61,85,83));
 gsKit_prim_triangle(gs,w*.62f,h*.57f,w*.84f,h*.22f,w,h*.58f,8,rgba(83,108,99));
 gsKit_prim_triangle(gs,0,h*.55f,w*.5f,h*.42f,w,h*.56f,8,rgba(54,93,68));
 rect(gs,0,h*.58f,w,h,rgba(34,73,47));
 for(int i=0;i<13;i++){
  float x=(i*97+(int)(t*13))%(int)w;
  float y=h*.59f+(i%4)*h*.075f;
  line(gs,x,y,x-10,y+25,rgba(20,54,36));line(gs,x,y,x+10,y+25,rgba(20,54,36));line(gs,x-10,y+25,x+10,y+25,rgba(20,54,36));
 }
}
static void glyph(GSGLOBAL* gs,char ch,int x,int y,int s,u64 color){
 // Compact 5x7 bitmap font used for the menu and HUD.
 static const unsigned char font[27][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},{0,0,0,0,0,0,0}};
 if(ch>='a'&&ch<='z')ch-=32;
 int id=(ch>='A'&&ch<='Z')?ch-'A':26;
 for(int row=0;row<7;row++)for(int col=0;col<5;col++)if(font[id][row]&(1<<(4-col)))rect(gs,x+col*s,y+row*s,x+(col+1)*s-1,y+(row+1)*s-1,color);
}
static void label(GSGLOBAL* gs,const char* str,int x,int y,int scale,u64 color){
 for(int i=0;str[i];i++){if(str[i]!=' ')glyph(gs,str[i],x,y,scale,color);x+=6*scale;}
}
void render_init(GSGLOBAL*){}
void render_menu(GSGLOBAL* gs,int selected,float elapsed){
 float w=gs->Width,h=gs->Height;mountain_bg(gs,w,h,elapsed);
 rect(gs,w*.07f,h*.08f,w*.93f,h*.34f,rgba(7,17,23));
 label(gs,"GTS",w*.12f,h*.12f,5,rgba(244,247,242));
 label(gs,"DOWNHILL",w*.12f,h*.23f,2,rgba(220,225,219));
 const char* names[3]={"DOWNHILL RACE","FREE RIDE","TIME TRIAL"};
 for(int i=0;i<3;i++){
  float y=h*.48f+i*h*.105f;
  if(i==selected)rect(gs,w*.10f,y-5,w*.68f,y+30,rgba(186,52,34));
  else rect(gs,w*.10f,y-5,w*.68f,y+30,rgba(18,31,32));
  label(gs,names[i],w*.14f,y+3,2,rgba(245,245,235));
 }
 label(gs,"UP DOWN SELECT",w*.10f,h*.86f,1,rgba(235,239,229));
 label(gs,"CROSS START",w*.10f,h*.91f,1,rgba(235,239,229));
}
void render_frame(GSGLOBAL* gs,const BikeState& bike,float elapsed,GTsMode mode){
 const float w=gs->Width,h=gs->Height,horizon=h*.34f,sway=bike.steering*13;
 mountain_bg(gs,w,h,elapsed);
 gsKit_prim_triangle(gs,0,horizon,w*.43f,h,w*.57f,h,5,rgba(115,87,55));
 for(int i=0;i<7;i++){float t=(i+1)/8.0f,y=horizon+t*(h-horizon),half=7+t*w*.17f,c=w*.5f+sway*t;line(gs,c-half,y,c-half*.88f,y+2+t*8,rgba(191,155,103));line(gs,c+half,y,c+half*.88f,y+2+t*8,rgba(191,155,103));}
 float cx=w*.5f+sway,by=h*.80f+(bike.airborne?-22:0),r=clampf(w*.052f,13,23);
 float rx=cx-r*1.65f,fx=cx+r*1.65f,wy=by;
 u64 tire=rgba(18,20,22),metal=rgba(175,181,181),red=rgba(218,55,36),dark=rgba(45,48,51);
 wheel(gs,rx,wy,r,tire,metal);wheel(gs,fx,wy,r,tire,metal);
 float bbx=cx-r*.15f,bby=by-r*.05f,sx=cx-r*.72f,sy=by-r*1.15f,hx=cx+r*.82f,hy=by-r*1.18f,bx=cx+r*1.25f,yy=by-r*1.55f;
 line(gs,rx,wy,bbx,bby,dark);line(gs,rx,wy,sx,sy,red);line(gs,sx,sy,hx,hy,red);line(gs,bbx,bby,hx,hy,red);line(gs,bbx,bby,sx,sy,red);
 line(gs,hx,hy,fx,wy,metal);line(gs,hx+r*.1f,hy-r*.12f,fx,wy,metal);line(gs,hx,hy,bx,yy,metal);line(gs,bx-r*.22f,yy,bx+r*.22f,yy,dark);
 line(gs,sx-r*.22f,sy-r*.08f,sx+r*.18f,sy-r*.08f,dark);line(gs,bbx,bby,bbx+r*.2f,bby+r*.22f,metal);
 float bob=2*sinf(elapsed*8)*(bike.speed>2?1:.2f),lean=bike.rider.spine*.18f;
 float hipx=sx+r*.25f,hipy=sy-r*.20f+bob,shx=hipx-r*.05f+lean,shy=hipy-r*.95f,headx=shx+r*.08f,heady=shy-r*.28f;
 u64 jersey=rgba(35,72,145),pants=rgba(30,35,42);
 line(gs,hipx,hipy,shx,shy,jersey);line(gs,shx,shy,headx,heady,jersey);
 rect(gs,headx-5,heady-6,headx+5,heady+5,rgba(225,177,132));line(gs,headx-6,heady-2,headx+6,heady-2,rgba(220,48,30));
 float elx=shx-r*.4f,ely=shy+r*.25f,erx=shx+r*.4f,ery=shy+r*.25f;
 line(gs,shx,shy,elx,ely,jersey);line(gs,elx,ely,bx-r*.12f,yy,jersey);line(gs,shx,shy,erx,ery,jersey);line(gs,erx,ery,bx+r*.12f,yy,jersey);
 float phase=bike.rider.time*8,klx=hipx-r*.18f,kry=hipy+r*.45f,krx=hipx+r*.18f;
 float flx=bbx+r*.28f*cosf(phase),fly=bby+r*.28f*sinf(phase),frx=bbx-r*.28f*cosf(phase),fry=bby-r*.28f*sinf(phase);
 line(gs,hipx,hipy,klx,kry,pants);line(gs,klx,kry,flx,fly,pants);line(gs,hipx,hipy,krx,kry,pants);line(gs,krx,kry,frx,fry,pants);
 float speed=clampf(bike.speed/42,0,1);
 rect(gs,15,14,150,27,rgba(12,20,20));rect(gs,17,16,17+130*speed,25,rgba(221,181,62));
 rect(gs,w-145,14,w-15,27,rgba(12,20,20));rect(gs,w-143,16,w-143+126*clampf(bike.distance/120,0,1),25,rgba(75,165,100));
 label(gs,mode==MODE_DOWNHILL_RACE?"DOWNHILL RACE":(mode==MODE_FREE_RIDE?"FREE RIDE":"TIME TRIAL"),18,36,1,rgba(255,255,245));
}
