#include "ui_stream.h"
#include "ui_art.h"
#include <math.h>
#include <stdio.h>

#define PANEL 0xff08182eu
#define TEXT 0xfff3f1ecu
#define DIM 0xffb9d5f3u
#define RULE 0xff314965u
static int scale(const ui_surface_t *s,int value){return value*s->h/1080;}
static void right_label(ui_surface_t *s,int x,int y,int width,int size,uint32_t color,const char *text){
    int measured=ui_label_w(size,0,text);
    if(measured<=width)ui_label(s,x+width-measured,y,size,0,color,text);
    else ui_label_fit(s,x,y,size,0,color,text,width);
}
static void control_hint(ui_surface_t *s,int button,int x,int y,const char *text){
    int key=scale(s,38);
    ui_control_image(s,button,x,y,key);
    ui_label(s,x+key+scale(s,10),y+scale(s,5),scale(s,22),0,TEXT,text);
}

void ui_stream_menu(ui_surface_t *s,const qm_view_t *m){
    if(!m || !m->open || s->h<360)return;
    int margin=scale(s,42),w=scale(s,650),h=scale(s,820);
    int x=s->w-margin-w,y=(s->h-h)/2,pad=scale(s,32);
    ui_round_rect_alpha(s,x,y,w,h,scale(s,20),PANEL,248);
    ui_moonlight_logo(s,x+pad+scale(s,12),y+scale(s,38),scale(s,12),TEXT);
    ui_label(s,x+pad+scale(s,36),y+scale(s,20),scale(s,24),0,TEXT,"moonlight");
    ui_label(s,x+pad,y+scale(s,78),scale(s,36),0,TEXT,"Stream controls");
    ui_label(s,x+pad,y+scale(s,134),scale(s,21),0,DIM,"Game input is paused");
    ui_rect(s,x+pad,y+scale(s,187),w-pad*2,scale(s,1),RULE);
    static const char *names[QM_ROW_COUNT]={"Touchpad mouse","Statistics","Bitrate","Return to library","Close game on PC"};
    for(int i=0;i<QM_ROW_COUNT;i++){
        int row_y=y+scale(s,211+i*78+(i>=3?28:0));
        int selected=m->sel==i;
        if(selected)ui_round_rect(s,x+scale(s,18),row_y,w-scale(s,36),scale(s,66),scale(s,10),TEXT);
        if(i==3)ui_rect(s,x+pad,row_y-scale(s,18),w-pad*2,scale(s,1),RULE);
        uint32_t fg=selected?PANEL:TEXT;
        int has_value=i<=QM_ROW_BITRATE;
        int value_w=scale(s,164),text_w=w-pad*2-(has_value?value_w+scale(s,16):0);
        ui_label_fit(s,x+pad,row_y+scale(s,12),scale(s,31),0,fg,names[i],text_w);
        char value[24];
        if(i==QM_ROW_TOUCHPAD || i==QM_ROW_OVERLAY){
            int on=i==QM_ROW_TOUCHPAD?m->touchpad:m->overlay;
            snprintf(value,sizeof(value),"%s",on?"On":"Off");
        }else if(i==QM_ROW_BITRATE)snprintf(value,sizeof(value),"%d Mbps",m->bitrate/1000);
        else continue;
        right_label(s,x+w-pad-value_w,row_y+scale(s,14),value_w,scale(s,28),fg,value);
    }
    int info_y=y+scale(s,657);
    if(m->sel==QM_ROW_BITRATE){
        ui_label(s,x+pad,info_y,scale(s,20),0,DIM,"Left / right adjusts the bitrate.");
        ui_label(s,x+pad,info_y+scale(s,28),scale(s,20),0,DIM,"Reconnects when you resume.");
    }else if(m->sel==QM_ROW_QUIT_APP){
        ui_label(s,x+pad,info_y,scale(s,20),0,DIM,"Closes the running game on your PC.");
    }else if(m->sel==QM_ROW_QUIT){
        ui_label(s,x+pad,info_y,scale(s,20),0,DIM,"Your game keeps running on the PC.");
    }
    control_hint(s,UI_CROSS,x+pad,y+h-scale(s,63),"Select");
    control_hint(s,UI_CIRCLE,x+scale(s,278),y+h-scale(s,63),"Resume");
}

static float metric(float value){return isfinite(value)&&value>0?fminf(value,9999.0f):0;}
void ui_stream_stats(ui_surface_t *s,const video_live_stats_t *v){
    if(!v || s->h<360)return;
    int x=scale(s,32),y=scale(s,32),w=scale(s,350),h=scale(s,374),pad=scale(s,24);
    ui_round_rect_alpha(s,x,y,w,h,scale(s,14),PANEL,237);
    char text[48];snprintf(text,sizeof(text),"%.1f",(double)fminf(metric(v->fps),999.9f));
    ui_label(s,x+pad,y+scale(s,17),scale(s,44),0,TEXT,text);
    int fps_width=ui_label_w(scale(s,44),0,text);
    ui_label(s,x+pad+fps_width+scale(s,8),y+scale(s,42),scale(s,18),0,DIM,"FPS");
    snprintf(text,sizeof(text),"%dp",s->h);
    right_label(s,x+w-pad-scale(s,90),y+scale(s,27),scale(s,90),scale(s,20),DIM,text);
    ui_rect(s,x+pad,y+scale(s,88),w-pad*2,scale(s,1),RULE);
    static const char *labels[]={"Decode","Convert","Present","Receive","Host","Video bitrate"};
    const float values[]={v->decode_ms,v->convert_ms,v->present_ms,v->net_recv_ms,v->host_ms,v->rx_mbps};
    for(int i=0;i<6;i++){
        int row_y=y+scale(s,105+i*31);
        ui_label(s,x+pad,row_y,scale(s,20),0,DIM,labels[i]);
        if(i==4 && metric(values[i])==0)snprintf(text,sizeof(text),"--");
        else snprintf(text,sizeof(text),"%.1f %s",(double)metric(values[i]),i==5?"Mbps":"ms");
        right_label(s,x+w-pad-scale(s,128),row_y,scale(s,128),scale(s,20),TEXT,text);
    }
    int gx=x+pad,gy=y+scale(s,310),gw=w-pad*2,gh=scale(s,35);
    ui_rect(s,gx,gy,gw,gh,0xff1c1e20);
    int count=v->frame_count;if(count<0)count=0;if(count>VIDEO_STATS_HISTORY)count=VIDEO_STATS_HISTORY;
    int bar=scale(s,2);if(bar<1)bar=1;
    int capacity=gw/(bar+1),shown=count<capacity?count:capacity;
    float maximum=33.4f;
    for(int i=count-shown;i<count;i++)maximum=fmaxf(maximum,metric(v->frame_ms[i]));
    for(int i=0;i<shown;i++){
        float ms=metric(v->frame_ms[count-shown+i]);
        int bh=(int)(ms/maximum*(gh-2));if(bh<1)bh=1;
        uint32_t color=ms>33.4f?0xffc98686:ms>17.5f?0xffc7ba91:0xffb9c3bc;
        ui_rect(s,gx+gw-shown*(bar+1)+i*(bar+1),gy+gh-bh,bar,bh,color);
    }
}

static void shortcut(ui_surface_t *s,int x,int y,const char **keys,int count,const char *label){
    int font=scale(s,28),height=scale(s,54),gap=scale(s,34);
    for(int i=0;i<count;i++){
        int width=scale(s,i==2?156:78);
        ui_round_rect(s,x,y,width,height,scale(s,10),0xff314965);
        int tw=ui_label_w(font,1,keys[i]);
        ui_label(s,x+(width-tw)/2,y+(height-font*4/3)/2,font,1,TEXT,keys[i]);
        x+=width;
        if(i+1<count){
            ui_label(s,x+(gap-ui_label_w(font,0,"+"))/2,y+(height-font*4/3)/2,font,0,DIM,"+");
            x+=gap;
        }
    }
    int size=scale(s,32);
    ui_label(s,x+scale(s,24),y+(height-size*4/3)/2,size,0,TEXT,label);
}

void ui_stream_hint(ui_surface_t *s,unsigned opacity){
    if(s->h<360 || !opacity)return;
    const char *menu[]={"L3","R3"},*steam[]={"L1","R1","OPTIONS"};
    int w=scale(s,1320),h=scale(s,104),x=(s->w-w)/2,y=s->h-h-scale(s,76);
    ui_round_rect_alpha(s,x,y,w,h,scale(s,18),PANEL,opacity);
    int top=y+scale(s,25);
    shortcut(s,x+scale(s,34),top,menu,2,"Hold for stream menu");
    ui_rect(s,x+scale(s,630),top,scale(s,2)+1,scale(s,54),0xff49617d);
    shortcut(s,x+scale(s,666),top,steam,3,"Steam menu");
}
void ui_stream_hold(ui_surface_t *s,int progress){
    if(progress<=0 || s->h<360)return;
    if(progress>1000)progress=1000;
    int w=scale(s,440),h=scale(s,104),x=(s->w-w)/2,y=s->h-h-scale(s,76);
    ui_round_rect_alpha(s,x,y,w,h,scale(s,18),0xff08182e,240);
    int size=scale(s,30);
    ui_label(s,(s->w-ui_label_w(size,0,"Opening stream menu"))/2,y+scale(s,16),size,0,TEXT,"Opening stream menu");
    ui_rect(s,x+scale(s,32),y+scale(s,74),w-scale(s,64),scale(s,6),0xff314965);
    ui_rect(s,x+scale(s,32),y+scale(s,74),(w-scale(s,64))*progress/1000,scale(s,6),TEXT);
}
