/* Console library layout; included by ui_menu.c to share the real input state. */
static int design_sidebar(void) { return 0; }
static void design_art(ui_state_t *st,int index,ui_surface_t *s,int x,int y,int w,int h,int radius) {
    if(!strcasecmp(st->apps[index].name,"Desktop") || !strcasecmp(st->apps[index].name,"Playnite")) {
        ui_round_rect(s,x,y,w,h,radius,COL_PANEL);
        /* Quiet, original cover for Desktop; no oversized monitor or 3D ornament. */
        ui_moonlight_logo(s,x+w/2,y+h/2-28,w/6,COL_TEXT);
        ui_label(s,x+(w-ui_label_w(24,0,st->apps[index].name))/2,y+h*3/4,24,0,COL_TEXT,st->apps[index].name);
    } else ui_art_draw_round(st->server,st->apps[index].id,s,x,y,w,h,radius);
}
static void design_play(ui_surface_t *s,int x,int y,int resume) {
    ui_round_rect(s,x,y,240,72,10,COL_TEXT);
    /* Image sits on a dark circular key so it stays legible in every theme. */
    ui_control_image(s,UI_CROSS,x+17,y+13,46);
    ui_label(s,x+84,y+12,34,0,COL_BG,resume?"Resume":"Play");
}
static void design_footer(ui_state_t *st,ui_surface_t *s) {
    if (st->cfg->ui_theme) ui_overlay(s,0,974,UI_W,106,COL_BG,240);
    ui_rect(s,64,974,1792,1,st->cfg->ui_theme ? COL_PANEL : 0xff627fa3);
    ui_control_image(s,UI_DPAD,96,1000,44);ui_label(s,155,1006,25,0,COL_DIM,"Navigate");
    ui_control_image(s,UI_CROSS,382,1000,44);ui_label(s,441,1006,25,0,COL_DIM,st->tab==TAB_APPS?(st->apps_err?"Select":"Play / resume"):st->tab==TAB_PCS?"Connect":st->set_list?"Change":"Open");
    ui_control_image(s,UI_CIRCLE,650,1000,44);ui_label(s,709,1006,25,0,COL_DIM,"Back");
    if(st->tab!=TAB_SETTINGS) {
        ui_control_image(s,UI_TRIANGLE,890,1000,44);ui_label(s,949,1006,25,0,COL_DIM,"Refresh");
    }
    if(st->tab==TAB_APPS && st->server && st->server->currentGame) {
        ui_control_image(s,UI_SQUARE,1180,1000,44);ui_label(s,1239,1006,25,0,COL_DIM,"Resume");
        ui_control_image(s,UI_OPTIONS,1460,1000,44);ui_label(s,1519,1006,25,0,COL_DIM,"Close session");
    } else {
        ui_control_image(s,UI_L1,1640,1000,44);
        ui_control_image(s,UI_R1,1694,1000,44);
        ui_label(s,1752,1006,25,0,COL_DIM,"Tabs");
    }
}
/* Adapted from the Orbis layout in raferrazz/Moonlight-ps4 (1622a0d).
 * Draw the ribbons in narrow strips. No textures or per-frame allocation. */
static void orbis_header(ui_state_t *st, ui_surface_t *s) {
    int phase = (int)(st->wave_tick % 240);
    int drift = phase < 120 ? phase : 240 - phase;
    for (int x=0; x<UI_W; x+=2) {
        int p=x-690-drift*2, q=x-350+drift;
        int y=282-p*p/5100+drift/6;
        int lower=800-q*q/3700-drift/5;
        ui_overlay(s,x,y,2,60+drift/5,0xff00112e,48);
        if (y>180) ui_overlay(s,x,y,2,2,0xff69b7ef,y<241?(y-180)*2:122);
        ui_overlay(s,x,lower,2,40,0xff000c23,85);
    }
    ui_label(s,64,42,30,0,COL_TEXT,"M O O N L I G H T");
    const char *tabs[]={"PCs","Games","Settings"};
    int x=64;
    for(int i=0;i<3;i++) {
        int active=(int)st->tab==i;
        int width=ui_label_w(28,active,tabs[i]);
        ui_label(s,x,112,28,active,active?COL_TEXT:COL_DIM,tabs[i]);
        if(active)ui_rect(s,x,157,width,3,COL_TEXT);
        x+=width+62;
    }
    ui_rect(s,64,178,UI_W-128,1,0xff617fa5);
    const char *status=st->server?"Connected":st->scan?"Searching":"Offline";
    int left=UI_W-64-ui_label_w(23,0,status);
    ui_circle(s,left-20,61,6,st->server?COL_ACCENT:COL_DIM);
    ui_label(s,left,45,23,0,COL_DIM,status);
    if(st->server && st->server->currentGame)
        for(int i=0;i<st->napps;i++)if(st->apps[i].id==st->server->currentGame) {
            char label[180];
            snprintf(label,sizeof(label),"Session  /  %s",st->apps[i].name);
            int width=ui_label_w(22,0,label);
            ui_label_fit(s,UI_W-64-(width>810?810:width),90,22,0,COL_DIM,label,810);
            break;
        }
}

static void design_shell(ui_state_t *st,ui_surface_t *s) {
    ui_theme_background(s);
    if (!st->cfg->ui_theme) { orbis_header(st,s); return; }
    if(st->tab==TAB_APPS && st->napps && strcasecmp(st->apps[st->sel_app].name,"Desktop") &&
       strcasecmp(st->apps[st->sel_app].name,"Steam Big Picture") && strcasecmp(st->apps[st->sel_app].name,"Playnite")) {
        ui_art_draw(st->server,st->apps[st->sel_app].id,s,0,0,UI_W,974);
        for(int x=0;x<UI_W;x+=16)ui_overlay(s,x,0,16,974,COL_BG,242-x*170/UI_W);
        for(int y=400;y<974;y+=8)ui_overlay(s,0,y,UI_W,8,COL_BG,(y-400)*245/574);
    }
    ui_overlay(s,0,0,UI_W,144,COL_BG,150);
    ui_moonlight_logo(s,118,84,23,COL_TEXT);
    ui_label(s,165,57,36,0,COL_TEXT,"moonlight");
    const char *tabs[]={"Computers","Library","Settings"};
    ui_control_image(s,UI_L1,698,61,46);
    for(int i=0;i<3;i++) {
        int x=784+i*288,selected=(int)st->tab==i;
        ui_label(s,x,63,30,0,selected?COL_TEXT:COL_DIM,tabs[i]);
        if(selected)ui_rect(s,x,116,ui_label_w(30,0,tabs[i]),3,COL_TEXT);
    }
    ui_control_image(s,UI_R1,1648,61,46);
    ui_label(s,1774,67,24,0,COL_DIM,"PS4");
}
static int design_first(int selected,int count) {
    int first=selected>0?selected-1:0;
    int last=count>5?count-5:0;
    return first<last?first:last;
}
static void orbis_games(ui_state_t *st,ui_surface_t *s) {
    float focus=st->motion_ready?st->focus_position:(float)st->sel_app;
    int base=(int)focus;
    float progress=focus-base;
    int x=64-(int)(progress*232);
    for(int i=base; i<st->napps && x<UI_W; i++) {
        float d=i-focus;
        if(d<0)d=-d;
        int size=208+(d<1?(int)((1-d)*240):0);
        int y=304;
        if(!strcasecmp(st->apps[i].name,"Desktop") || !st->server) {
            ui_landscape(s,x,y,size,size,10);
            ui_icon(s,x+size/2-42,y+size/2-42,84,0,COL_TEXT);
        } else design_art(st,i,s,x,y,size,size,10);
        if(i==st->sel_app) {
            const char *action=st->server && st->server->currentGame==st->apps[i].id?"Resume":"Play";
            ui_overlay(s,x,y+size-70,size,70,0xff000b1b,200);
            ui_rect(s,x,y+size-70,size,1,COL_DIM);
            ui_label(s,x+(size-ui_label_w(29,1,action))/2,y+size-54,29,1,COL_TEXT,action);
            ui_focus(s,x,y,size,size,10,COL_TEXT,8);
        }
        x+=size+24;
    }
    char info[96];
    snprintf(info,sizeof(info),"%d of %d    /    %dp   %d FPS",st->sel_app+1,st->napps,
             st->cfg->stream.height,st->cfg->stream.fps);
    /* Keep text to the right of the expanding second tile once it reaches
     * the title band. At rest the title returns to the normal left edge. */
    int offset=(int)((1-progress)*232);
    if (offset>progress*1600) offset=(int)(progress*1600);
    ui_label_fit(s,564+offset,554,54,0,COL_TEXT,st->apps[st->sel_app].name,1280-offset);
    ui_label(s,566+offset,652,24,0,COL_DIM,info);
}

static void design_apps(ui_state_t *st,ui_surface_t *s) {
    if(st->apps_err || !st->napps) {
        ui_label(s,96,270,58,0,COL_TEXT,st->apps_err?"Let's reconnect.":"Your library starts here.");
        ui_label(s,100,365,28,0,COL_DIM,"Refresh your library or choose a computer to get started.");
        ui_round_rect(s,96,470,290,72,10,st->error_action?COL_PANEL:COL_TEXT);
        ui_label(s,140,484,30,0,st->error_action?COL_TEXT:COL_BG,"Retry");
        ui_round_rect(s,420,470,430,72,10,st->error_action?COL_TEXT:COL_PANEL);
        ui_label(s,460,484,30,0,st->error_action?COL_BG:COL_TEXT,"Choose computer");
        return;
    }
    if (!st->cfg->ui_theme) { orbis_games(st,s); return; }
    ui_label(s,98,188,23,0,COL_DIM,st->server && st->server->currentGame==st->apps[st->sel_app].id?"CONTINUE WHERE YOU LEFT OFF":"READY WHEN YOU ARE");
    ui_label_fit(s,92,241,72,0,COL_TEXT,st->apps[st->sel_app].name,1680);
    design_play(s,96,365,st->server && st->server->currentGame==st->apps[st->sel_app].id);
    if(!st->motion_ready) {
        st->rail_position=(float)design_first(st->sel_app,st->napps);
        st->focus_position=(float)st->sel_app;st->motion_ready=1;
    }
    int first=(int)st->rail_position-1;if(first<0)first=0;
    for(int index=first;index<first+7 && index<st->napps;index++) {
        float distance=(float)index-st->focus_position;if(distance<0)distance=-distance;
        float emphasis=distance<1?1-distance:0;
        int x=96+(int)(((float)index-st->rail_position)*352);
        if(x>1824 || x+294<64)continue;
        int y=532-(int)(32*emphasis),w=266+(int)(28*emphasis),h=399+(int)(42*emphasis);
        ui_round_rect(s,x+4,y+13,w,h,10,0xff05080e);
        design_art(st,index,s,x,y,w,h,8);
        if(index==st->sel_app)ui_focus(s,x,y,w,h,8,COL_TEXT,0);
        else ui_overlay(s,x,y,w,h,COL_BG,(int)(72*(1-emphasis)));
    }
}
static int design_animate(ui_state_t *st,uint64_t elapsed) {
    if(st->tab!=TAB_APPS || !st->napps)return 0;
    float rail=(float)design_first(st->sel_app,st->napps),focus=(float)st->sel_app;
    if(!st->motion_ready){st->rail_position=rail;st->focus_position=focus;st->motion_ready=1;return 1;}
    float blend=st->cfg->reduced_motion?1:(float)elapsed*16/1000000;
    if(blend>1)blend=1;
    float dr=rail-st->rail_position,df=focus-st->focus_position;
    if (!st->cfg->ui_theme && (df>2 || df< -2)) blend=1;
    int moving=dr>0.002f || dr< -0.002f || df>0.002f || df< -0.002f;
    if(moving){st->rail_position+=dr*blend;st->focus_position+=df*blend;}
    else {st->rail_position=rail;st->focus_position=focus;}
    return moving;
}
