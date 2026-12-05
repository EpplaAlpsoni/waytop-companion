#include <GLES2/gl2.h>
#include <cairo/cairo.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "overlay.h"
#include "player.h"
#include "ui.h"
static GLuint prog,tex;
static void init(void){
 if(prog)return;
 const char *v="attribute vec2 p; varying vec2 uv; void main(){gl_Position=vec4(p,0.,1.);uv=vec2((p.x+1.)*.5,(1.-p.y)*.5);}";
 const char *f="precision mediump float; varying vec2 uv; uniform sampler2D t; void main(){gl_FragColor=texture2D(t,uv).bgra;}";
 GLuint a=glCreateShader(GL_VERTEX_SHADER),b=glCreateShader(GL_FRAGMENT_SHADER);
 glShaderSource(a,1,&v,0);glCompileShader(a);glShaderSource(b,1,&f,0);glCompileShader(b);
 prog=glCreateProgram();glAttachShader(prog,a);glAttachShader(prog,b);glBindAttribLocation(prog,0,"p");glLinkProgram(prog);glDeleteShader(a);glDeleteShader(b);glGenTextures(1,&tex);
}
static void rect(cairo_t*c,double x,double y,double w,double h,double r,double g,double b,double a){cairo_set_source_rgba(c,r,g,b,a);cairo_rectangle(c,x,y,w,h);cairo_fill(c);}
static void text(cairo_t*c,double x,double y,const char*s,double size){cairo_set_source_rgb(c,.95,.95,.95);cairo_set_font_size(c,size);cairo_move_to(c,x,y);cairo_show_text(c,s);}
static void icon(cairo_t*c,double x,double y,int kind,int active){
 cairo_save(c);cairo_translate(c,x,y);cairo_set_source_rgba(c,1,1,1,.95);cairo_set_line_width(c,1.7);cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
 switch(kind){
 case 1: if(active){cairo_move_to(c,8,5);cairo_line_to(c,19,12);cairo_line_to(c,8,19);cairo_close_path(c);cairo_fill(c);}else{cairo_rectangle(c,7,5,3,14);cairo_rectangle(c,14,5,3,14);cairo_fill(c);}break;
 case 2: cairo_move_to(c,4,9);cairo_line_to(c,8,9);cairo_line_to(c,13,5);cairo_line_to(c,13,19);cairo_line_to(c,8,15);cairo_line_to(c,4,15);cairo_close_path(c);cairo_stroke(c);if(active){cairo_move_to(c,16,9);cairo_line_to(c,21,15);cairo_move_to(c,21,9);cairo_line_to(c,16,15);}else{cairo_arc(c,13,12,6,-.8,.8);}cairo_stroke(c);break;
 case 4: cairo_rectangle(c,6,11,12,9);cairo_stroke(c);if(active){cairo_arc(c,12,10,4,3.14159,6.28318);cairo_stroke(c);}else{cairo_arc(c,12,9,4,3.14159,5.8);cairo_stroke(c);}break;
 case 7: cairo_move_to(c,7,7);cairo_line_to(c,17,17);cairo_move_to(c,17,7);cairo_line_to(c,7,17);cairo_stroke(c);break;
 case 8: case 9: {int d=kind==8?-1:1;cairo_arc(c,12,12,8,kind==8?-2.4:-.7,kind==8?3.8:5.5);cairo_stroke(c);cairo_move_to(c,12+d*8,4);cairo_line_to(c,12+d*8,10);cairo_line_to(c,12+d*2,4);cairo_stroke(c);cairo_set_font_size(c,8);cairo_move_to(c,7,15);cairo_show_text(c,"10");break;}
 }cairo_restore(c);
}
static void button(cairo_t*c,struct overlay*o,int x,int y,int kind,int active){int hover=o->pointer_x>=x&&o->pointer_x<x+26&&o->pointer_y>=y&&o->pointer_y<y+26;cairo_set_source_rgba(c,0,0,0,hover?.78:.42);cairo_arc(c,x+13,y+13,13,0,6.283185);cairo_fill(c);icon(c,x+1,y+1,kind,active);}
static int min(int a,int b){return a<b?a:b;}
static int max(int a,int b){return a>b?a:b;}
static int volume_top(struct overlay*o){return max(8,o->height-165);}
int ui_volume_hover(struct overlay*o,int x,int y){return o->width>=160 && o->height>=90 && x>=0 && x<48 && (y>=o->height-36 || (o->volume_open && y>=volume_top(o)));}
double ui_volume_value(struct overlay*o,int y){return 100*fmin(1,fmax(0,(double)(o->height-67-y)/max(1,o->height-67-volume_top(o)-18)));}
static void menu_geom(struct overlay*o,int*x,int*y,int*w,int*r){
 *w=min(o->menu==2?100:170,o->width); *r=min(24,o->height/(o->menu==2?8:7));
 *x=max(0,min(o->menu_x+2,o->width-*w));
 *y=max(0,min(o->menu_y+2,o->height-(o->menu==2?8:7)*(*r)));
}
static void rounded(cairo_t*c,double x,double y,double w,double h,double r){
 r=fmin(r,fmin(w,h)/2);cairo_new_sub_path(c);
 cairo_arc(c,x+w-r,y+r,r,-1.570796,0);cairo_arc(c,x+w-r,y+h-r,r,0,1.570796);
 cairo_arc(c,x+r,y+h-r,r,1.570796,3.141593);cairo_arc(c,x+r,y+r,r,3.141593,4.712389);cairo_close_path(c);
}
int ui_action(struct overlay*o,int x,int y){
 if(o->menu){int a,b,w,r;menu_geom(o,&a,&b,&w,&r);if(r<=0||x<a||x>=a+w||y<b||y>=b+(o->menu==2?8:7)*r)return 0; int i=(y-b)/r; const int actions[]={1,2,4,5,6,7,11}; return o->menu==2?30+i:actions[i];}
 if(o->volume_open && x>=4 && x<46 && y>=volume_top(o) && y<o->height-36)return 21;
 if(!o->position_locked && x>=o->width-40&&y>=o->height-40)return 0;
 if(y<32&&x<32)return 4;
 if(y<32&&x>=o->width-32)return 7;
 if(o->height<90||o->width<160)return 0;
 if(y>=o->height-57&&y<o->height-40&&x>=12&&x<=o->width-12)return 10;
 if(y>=o->height-36){int d=x-o->width/2;if(abs(d)<17)return 1;if(d>=-55&&d<-17)return 8;if(d>17&&d<=55)return 9;if(x<32)return 2;if(o->width>=300&&x>=o->width-88&&x<o->width-40)return 20;}
 return 0;
}
void ui_draw(struct overlay*o,struct player*p,int unlocked){
 (void)unlocked; if(o->ui_alpha<=0)return;
 int w=o->width,h=o->height;if(w<1||h<1)return;
 cairo_surface_t*s=cairo_image_surface_create(CAIRO_FORMAT_ARGB32,w,h);cairo_t*c=cairo_create(s);cairo_select_font_face(c,"sans",CAIRO_FONT_SLANT_NORMAL,CAIRO_FONT_WEIGHT_NORMAL);
 cairo_push_group(c);
 int pause=0,mute=0;double vol=0,speed=1; mpv_get_property(p->mpv,"volume",MPV_FORMAT_DOUBLE,&vol);mpv_get_property(p->mpv,"speed",MPV_FORMAT_DOUBLE,&speed);double pos=0,dur=0;mpv_get_property(p->mpv,"pause",MPV_FORMAT_FLAG,&pause);mpv_get_property(p->mpv,"mute",MPV_FORMAT_FLAG,&mute);mpv_get_property(p->mpv,"time-pos",MPV_FORMAT_DOUBLE,&pos);mpv_get_property(p->mpv,"duration",MPV_FORMAT_DOUBLE,&dur);
 button(c,o,5,5,4,o->position_locked);button(c,o,w-31,5,7,0);
 if(w>=160&&h>=90){cairo_pattern_t*g=cairo_pattern_create_linear(0,h-85,0,h);cairo_pattern_add_color_stop_rgba(g,0,0,0,0,0);cairo_pattern_add_color_stop_rgba(g,1,0,0,0,.9);cairo_set_source(c,g);cairo_rectangle(c,0,h-85,w,85);cairo_fill(c);cairo_pattern_destroy(g);
 char t[64];int a=(int)fmax(0,pos),b=(int)fmax(0,dur);snprintf(t,sizeof(t),"%d:%02d / %d:%02d",a/60,a%60,b/60,b%60);text(c,12,h-60,t,11);
 rect(c,12,h-49,w-24,3,1,1,1,.3);rect(c,12,h-49,(w-24)*(dur>0?fmin(1,fmax(0,pos/dur)):0),3,1,1,1,1);
 icon(c,6,h-32,2,mute);icon(c,w/2-48,h-32,8,0);icon(c,w/2-12,h-32,1,pause);icon(c,w/2+24,h-32,9,0);
 if(w>=300){char label[24];snprintf(label,sizeof(label),"%.3gx",speed);rounded(c,w-88,h-30,46,22,5);cairo_set_source_rgba(c,0,0,0,.55);cairo_fill(c);cairo_text_extents_t e;cairo_set_font_size(c,12);cairo_text_extents(c,label,&e);text(c,w-65-e.width/2-e.x_bearing,h-15,label,12);}
 if(o->volume_open||o->volume_drag){int top=volume_top(o),bottom=h-67;rounded(c,4,top,42,h-36-top,7);cairo_set_source_rgba(c,.08,.08,.09,.97);cairo_fill(c);char v[20];snprintf(v,sizeof(v),"%.0f%%",vol);text(c,8,top+13,v,10);double a=top+18,b=max(a+1,bottom),k=b-(b-a)*fmin(1,fmax(0,vol/100));rect(c,23,a,4,b-a,1,1,1,.25);rect(c,23,k,4,b-k,1,1,1,.9);cairo_arc(c,25,k,5,0,6.283185);cairo_set_source_rgb(c,1,1,1);cairo_fill(c);}

 }
 if(!o->position_locked){cairo_set_source_rgba(c,1,1,1,.45);cairo_set_line_width(c,1.2);for(int i=8;i<=16;i+=8){cairo_move_to(c,w-i-5,h-5);cairo_line_to(c,w-5,h-i-5);}cairo_stroke(c);}
 if(o->menu){int x,y,mw,r;menu_geom(o,&x,&y,&mw,&r);int n=o->menu==2?8:7;const int actions[]={1,2,4,5,6,7,11};const char*labels[]={pause?"Resume":"Pause",mute?"Unmute":"Mute",o->position_locked?"Unlock position":"Lock position","Reset size","Reset position","Close overlay","Click-through"};const char*speeds[]={"0.25x","0.5x","0.75x","1x","1.25x","1.5x","1.75x","2x"};cairo_save(c);rounded(c,x,y,mw,n*r,8);cairo_clip(c);rect(c,x,y,mw,n*r,.075,.075,.085,.98);for(int i=0;i<n;i++){int action=o->menu==2?30+i:actions[i];if(ui_action(o,o->pointer_x,o->pointer_y)==action){rounded(c,x+4,y+i*r+2,mw-8,max(1,r-4),5);cairo_set_source_rgba(c,1,1,1,.12);cairo_fill(c);}text(c,x+12,y+i*r+r*.70,o->menu==2?speeds[i]:labels[i],fmin(12,r*.65));if(o->menu==2&&fabs(speed-(i+1)*.25)<.01){cairo_set_source_rgb(c,1,1,1);cairo_set_line_width(c,1.5);cairo_move_to(c,x+mw-23,y+i*r+r*.5);cairo_line_to(c,x+mw-19,y+i*r+r*.65);cairo_line_to(c,x+mw-12,y+i*r+r*.32);cairo_stroke(c);}}cairo_restore(c);}

 cairo_pop_group_to_source(c);cairo_paint_with_alpha(c,o->ui_alpha);
 cairo_destroy(c);cairo_surface_flush(s);init();glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,w,h);glDisable(GL_SCISSOR_TEST);glDisable(GL_DEPTH_TEST);glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC_ALPHA);glUseProgram(prog);glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,tex);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,cairo_image_surface_get_data(s));glUniform1i(glGetUniformLocation(prog,"t"),0);float v[]={-1,-1,1,-1,-1,1,1,1};glBindBuffer(GL_ARRAY_BUFFER,0);glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,0,v);glEnableVertexAttribArray(0);glDrawArrays(GL_TRIANGLE_STRIP,0,4);glDisableVertexAttribArray(0);glDisable(GL_BLEND);cairo_surface_destroy(s);
}
void ui_round(struct overlay*o){int w=o->width,h=o->height,r=min(12,min(w,h)/2);glBindFramebuffer(GL_FRAMEBUFFER,0);glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);glEnable(GL_SCISSOR_TEST);glClearColor(0,0,0,0);for(int y=0;y<r;y++){int n=(int)floor(r-sqrt(r*r-(r-y-.5)*(r-y-.5)));if(n<=0)continue;for(int j=0;j<2;j++)for(int k=0;k<2;k++){glScissor(j?w-n:0,k?h-1-y:y,n,1);glClear(GL_COLOR_BUFFER_BIT);}}glDisable(GL_SCISSOR_TEST);}
