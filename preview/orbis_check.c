#include <stdint.h>
int video_ui_begin(int w,int h);
int video_ui_present(const uint8_t *frame,int pitch);
void video_ui_end(void);
#include "../src/ui/ui_menu.c"
#include <assert.h>

int gs_appasset(gs_server_t *server,int id,unsigned char **bytes,size_t *length) {
    (void)server; (void)id; (void)bytes; (void)length;
    return GS_FAILED;
}
void log_printf(const char *fmt,...) { (void)fmt; }
void LiInitializeStreamConfiguration(PSTREAM_CONFIGURATION cfg) { memset(cfg,0,sizeof(*cfg)); }

int main(void) {
    app_config_t cfg;
    config_set_defaults(&cfg);
    strcpy(cfg.host,"192.0.2.10");
    cfg.http_port=49000;
    gs_server_t server={.currentGame=2};
    ui_state_t st={.cfg=&cfg,.server=&server,.napps=10,.tab=TAB_APPS};
    for(int i=0;i<st.napps;i++){
        st.apps[i].id=i+1;
        snprintf(st.apps[i].name,sizeof(st.apps[i].name),"Game %d",i+1);
    }
    strcpy(st.apps[0].name,"Desktop");
    strcpy(st.apps[1].name,"Northern Lights");
    pcs_seed_saved(&st);
    ui_surface_t s={calloc(UI_W*UI_H,4),UI_W*4,UI_W,UI_H};
    assert(s.fb);
    for(int i=0;i<4;i++) {
        st.tab=i==0?TAB_APPS:i==1?TAB_PCS:i==2?TAB_SETTINGS:TAB_APPS;
        if(i==3)st.sel_app=1;
        design_animate(&st,16000);
        draw_all(&st,&s);
        if(getenv("ML_RENDER")) {
            char path[80];
            snprintf(path,sizeof(path),"build-tests/orbis-%d.bgra",i);
            FILE *f=fopen(path,"wb");assert(f);
            assert(fwrite(s.fb,4,UI_W*UI_H,f)==UI_W*UI_H);
            fclose(f);
        }
    }
    assert(st.focus_position>0 && st.focus_position<1);
    cfg.reduced_motion=true;
    st.sel_app=9;design_animate(&st,16000);draw_all(&st,&s);
    assert(st.focus_position==9);
    osk_open(&st,SET_HOST);
    assert(!strcmp(st.osk_buf,"192.0.2.10:49000"));
    draw_all(&st,&s);
    char directory[]="/tmp/moonlight-orbis-XXXXXX";
    assert(mkdtemp(directory));
    st.config_dir=directory;
    cfg.paired_before=true;
    strcpy(st.osk_buf,"192.0.2.10:65536");
    osk_accept(&st);assert(st.osk_active && cfg.http_port==49000);
    strcpy(st.osk_buf,"192.0.2.10:49001");
    osk_accept(&st);assert(!st.osk_active && !cfg.paired_before && cfg.http_port==49001);
    assert(!config_load(&cfg,directory) && cfg.http_port==49001 && !strcmp(cfg.host,"192.0.2.10"));
    char path[128];snprintf(path,sizeof(path),"%s/moonlight.ini",directory);
    assert(!unlink(path) && !rmdir(directory));
    free(s.fb);
    puts("Orbis tabs, carousel, reduced motion and custom port display passed");
}
