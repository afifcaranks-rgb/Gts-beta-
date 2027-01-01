#include "render.h"
#include <math.h>
static u64 rgba(int r,int g,int b){return GS_SETREG_RGBAQ(r,g,b,0x80,0);}
static float clampf(float v,float a,float b){return v<a?a:(v>b?b:v);}
static void line(GSGLOBAL* gs,float x,float y,float X,float Y,u64 c){gsKit_prim_line_3d(gs,x,y,2,X,Y,2,c);}
static void wheel(GSGLOBAL* gs,float x,float y,float r,u64 tire,u64 spoke){
 const int n=24;float px=x+r,py=y;
 for(int i=1;i<=n;i++){float a=6.2831853f*i/n,nx=x+r*cosf(a),ny=y+r*sinf(a);line(gs,px,py,nx,ny,tire);px=nx;py=ny;}
 for(int i=0;i<12;i++){float a=6.2831853f*i/12;line(gs,x,y,x+r*.91f*cosf(a),y+r*.91f*sinf(a),spoke);}
}
void render_init(GSGLOBAL*){}
void render_frame(GSGLOBAL* gs,const BikeState& bike,float elapsed){
 const float w=gs->Width,h=gs->Height,horizon=h*.34f,sway=bike.steering*13;
 gsKit_clear(gs,rgba(105,157,190));
 gsKit_prim_triangle(gs,0,horizon+80,w*.30f,horizon-65,w*.55f,horizon+80,8,rgba(67,91,83));
 gsKit_prim_triangle(gs,w*.28f,horizon+80,w*.62f,horizon-105,w,horizon+80,8,rgba(76,101,88));
 gsKit_prim_triangle(gs,0,horizon,w*.43f,h,w*.57f,h,10,rgba(39,79,48));
 gsKit_prim_triangle(gs,w*.57f,h,w*.72f,horizon,w,h,10,rgba(34,70,44));
 gsKit_prim_triangle(gs,w*.43f,h,w*.50f,horizon+18,w*.57f,h,5,rgba(115,87,55));
 for(int i=0;i<7;i++){float t=(i+1)/8.0f,y=horizon+t*(h-horizon),half=7+t*w*.17f,c=w*.5f+sway*t;line(gs,c-half,y,c-half*.88f,y+2+t*8,rgba(191,155,103));line(gs,c+half,y,c+half*.88f,y+2+t*8,rgba(191,155,103));}
 // Detailed side-view downhill MTB: spoked wheels, frame triangle, fork, cockpit and drivetrain.
 float cx=w*.5f+sway,by=h*.80f+(bike.airborne?-22:0),r=clampf(w*.052f,13,23);
 float rx=cx-r*1.65f,fx=cx+r*1.65f,wy=by;
 u64 tire=rgba(18,20,22),metal=rgba(175,181,181),red=rgba(218,55,36),dark=rgba(45,48,51);
 wheel(gs,rx,wy,r,tire,metal);wheel(gs,fx,wy,r,tire,metal);
 float bbx=cx-r*.15f,bby=by-r*.05f,sx=cx-r*.72f,sy=by-r*1.15f,hx=cx+r*.82f,hy=by-r*1.18f,bx=cx+r*1.25f,yy=by-r*1.55f;
 line(gs,rx,wy,bbx,bby,dark);line(gs,rx,wy,sx,sy,red);line(gs,sx,sy,hx,hy,red);line(gs,bbx,bby,hx,hy,red);line(gs,bbx,bby,sx,sy,red);
 line(gs,hx,hy,fx,wy,metal);line(gs,hx+r*.1f,hy-r*.12f,fx,wy,metal);line(gs,hx,hy,bx,yy,metal);line(gs,bx-r*.22f,yy,bx+r*.22f,yy,dark);
 line(gs,sx-r*.22f,sy-r*.08f,sx+r*.18f,sy-r*.08f,dark);
 line(gs,bbx,bby,bbx+r*.2f,bby+r*.22f,metal);line(gs,bbx,bby,bbx-r*.2f,bby-r*.22f,metal);
 // Animated rider silhouette follows the active runtime clip.
 float bob=2*sinf(elapsed*8)*(bike.speed>2?1:.2f),lean=bike.rider.spine*.18f;
 float hipx=sx+r*.25f,hipy=sy-r*.20f+bob,shx=hipx-r*.05f+lean,shy=hipy-r*.95f,headx=shx+r*.08f,heady=shy-r*.28f;
 u64 jersey=rgba(35,72,145),pants=rgba(30,35,42);
 line(gs,hipx,hipy,shx,shy,jersey);line(gs,shx,shy,headx,heady,jersey);
 gsKit_prim_sprite(gs,headx-5,heady-6,headx+5,heady+5,2,rgba(225,177,132));
 line(gs,headx-6,heady-2,headx+6,heady-2,rgba(220,48,30));
 float elx=shx-r*.4f,ely=shy+r*.25f,erx=shx+r*.4f,ery=shy+r*.25f;
 line(gs,shx,shy,elx,ely,jersey);line(gs,elx,ely,bx-r*.12f,yy,jersey);
 line(gs,shx,shy,erx,ery,jersey);line(gs,erx,ery,bx+r*.12f,yy,jersey);
 float phase=bike.rider.time*8,klx=hipx-r*.18f,kry=hipy+r*.45f,krx=hipx+r*.18f;
 float flx=bbx+r*.28f*cosf(phase),fly=bby+r*.28f*sinf(phase),frx=bbx-r*.28f*cosf(phase),fry=bby-r*.28f*sinf(phase);
 line(gs,hipx,hipy,klx,kry,pants);line(gs,klx,kry,flx,fly,pants);
 line(gs,hipx,hipy,krx,kry,pants);line(gs,krx,kry,frx,fry,pants);
 float speed=clampf(bike.speed/42,0,1);
 gsKit_prim_sprite(gs,18,18,178,31,1,rgba(16,24,24));gsKit_prim_sprite(gs,20,20,20+156*speed,29,1,rgba(220,185,70));
 gsKit_prim_sprite(gs,w-150,18,w-18,31,1,rgba(16,24,24));gsKit_prim_sprite(gs,w-148,20,w-148+128*(bike.distance/120),29,1,rgba(75,165,100));
}
