#include "config.h"
#include "log.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <errno.h>

#ifdef __ORBIS__
#include <orbis/libkernel.h>
#endif

static int parse_port(const char *text, unsigned short *port) {
    unsigned value = 0;
    for (; *text; text++) {
        if (*text < '0' || *text > '9') return -1;
        value = value * 10 + (*text - '0');
        if (value > 65535) return -1;
    }
    if (!value) return -1;
    *port = (unsigned short)value;
    return 0;
}

int config_split_host(char *host, unsigned short *port) {
    char *colon = strchr(host, ':');
    if (!colon) return 0;
    if (colon == host || parse_port(colon + 1, port)) return -1;
    *colon = 0;
    return 0;
}

void config_set_defaults(app_config_t *cfg) {
    memset(cfg, 0, sizeof(*cfg));
    LiInitializeStreamConfiguration(&cfg->stream);
    cfg->http_port = GS_DEFAULT_HTTP_PORT;
    cfg->stream.width = 1920;
    cfg->stream.height = 1080;
    cfg->stream.fps = 60;
    cfg->stream.bitrate = 20000;
    /* Moonlight default. Smaller payloads mean more packets/s for the same
     * bitrate and a proportionally smaller SO_RCVBUF request upstream. */
    cfg->stream.packetSize = 1392;
    cfg->stream.streamingRemotely = STREAM_CFG_LOCAL;
    cfg->stream.audioConfiguration = AUDIO_CONFIGURATION_STEREO;
    cfg->stream.supportedVideoFormats = VIDEO_FORMAT_H264;
    cfg->stream.encryptionFlags = ENCFLG_NONE;
    cfg->stream.colorSpace = COLORSPACE_REC_709;
    cfg->stream.colorRange = COLOR_RANGE_LIMITED;
    cfg->stream.clientRefreshRateX100 = 5994;
    cfg->sops = true;
    cfg->local_audio = false;
    cfg->prefer_hw = true;
    cfg->videodec2_spike = false;
    cfg->prefer_ycbcr = false;
    cfg->enable_file_log = true; // default ON for fresh configs; saved configs keep their value
    cfg->show_stats = false;
    cfg->controller_deadzone = 8;
    cfg->dec_pipeline_depth = 2;
    cfg->dec_thread_prio = 700;
    cfg->slices_per_frame = 2;
    cfg->dec_au_onion = true;
    cfg->dec_fb_garlic = false;
    cfg->bgra_workers = 4;
    cfg->bgra_nt = -1;
    cfg->autostart = false;
    cfg->ui_theme = 0;
    cfg->wol_mac[0] = '\0';      /* WOL off until the user sets a MAC */
    cfg->wol_auto = false;        /* provenance flag (host vs. manual) */
    cfg->surround51 = false;     /* stereo is the safe default on any TV/AVR */
    cfg->touchpad_mouse = true;  /* natural for Desktop; games never touch it */
    cfg->gyro_motion = true;     /* motion aiming works out of the box */
    snprintf(cfg->app_name, sizeof(cfg->app_name), "Steam Big Picture");
}

void config_ensure_dir(const char *dir) {
#ifdef __ORBIS__
    // Create basic parent dirs if missing (/data).
    sceKernelMkdir("/data", 0777);
    sceKernelMkdir(dir, 0777);
#else
    mkdir(dir, 0755);
#endif
    (void)errno;
}

static char *trim(char *s) {
    while (*s == ' ' || *s == '\t')
        s++;
    char *e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n'))
        *--e = '\0';
    return s;
}

static int parse_bool(const char *v) {
    return !strcasecmp(v, "true") || !strcmp(v, "1") || !strcasecmp(v, "yes");
}

int config_load(app_config_t *cfg, const char *dir) {
    char path[512];
    char line[2048];

    config_set_defaults(cfg);
    LOGI("config_load: dir=%s", dir);

    // Compat: host.txt / debug_host.txt from phases 0-2
    snprintf(path, sizeof(path), "%s/host.txt", dir);
    FILE *f = fopen(path, "r");
    if (f) {
        if (fgets(cfg->host, sizeof(cfg->host), f))
            cfg->host[strcspn(cfg->host, " \r\n")] = '\0';
        fclose(f);
        LOGI("config: host.txt => '%s'", cfg->host);
    }
    snprintf(path, sizeof(path), "%s/debug_host.txt", dir);
    f = fopen(path, "r");
    if (f) {
        if (fgets(cfg->debug_host, sizeof(cfg->debug_host), f))
            cfg->debug_host[strcspn(cfg->debug_host, " \r\n")] = '\0';
        fclose(f);
        LOGI("config: debug_host.txt => '%s'", cfg->debug_host);
    }

    snprintf(path, sizeof(path), "%s/moonlight.ini", dir);
    f = fopen(path, "r");
    if (!f) {
        LOGW("config: no hay %s", path);
        if (config_split_host(cfg->host, &cfg->http_port)) cfg->host[0] = 0;
        return cfg->host[0] ? 0 : -1;
    }
    LOGI("config: leyendo %s", path);

    int cfg_rev = 1; /* files without the key predate the rev-2 decode defaults */
    while (fgets(line, sizeof(line), f)) {
        char *p = trim(line);
        if (!*p || *p == '#' || *p == ';' || *p == '[')
            continue;
        char *eq = strchr(p, '=');
        if (!eq)
            continue;
        *eq = '\0';
        char *key = trim(p);
        char *val = trim(eq + 1);

        if (!strcmp(key, "cfg_rev"))
            cfg_rev = atoi(val);
        else if (!strcmp(key, "host"))
            snprintf(cfg->host, sizeof(cfg->host), "%s", val);
        else if (!strcmp(key, "http_port")) {
            if (parse_port(val, &cfg->http_port)) cfg->http_port = 0;
        }
        else if (!strcmp(key, "paired_before"))
            cfg->paired_before = parse_bool(val);
        else if (!strcmp(key, "app"))
            snprintf(cfg->app_name, sizeof(cfg->app_name), "%s", val);
        else if (!strcmp(key, "last_app"))
            snprintf(cfg->last_app, sizeof(cfg->last_app), "%s", val);
        else if (!strcmp(key, "reduced_motion"))
            cfg->reduced_motion = parse_bool(val);
        else if (!strcmp(key, "swap_face_buttons"))
            cfg->swap_face_buttons = parse_bool(val);
        else if (!strcmp(key, "steam_big_picture"))
            cfg->steam_big_picture = parse_bool(val);
        else if (!strcmp(key, "controller_deadzone")) {
            int deadzone=atoi(val);
            if(deadzone>=0 && deadzone<=25)cfg->controller_deadzone=deadzone;
        }
        else if (!strcmp(key, "debug_host"))
            snprintf(cfg->debug_host, sizeof(cfg->debug_host), "%s", val);
        else if (!strcmp(key, "width"))
            cfg->stream.width = atoi(val);
        else if (!strcmp(key, "height"))
            cfg->stream.height = atoi(val);
        else if (!strcmp(key, "fps"))
            cfg->stream.fps = atoi(val);
        else if (!strcmp(key, "bitrate"))
            cfg->stream.bitrate = atoi(val);
        else if (!strcmp(key, "packet_size"))
            cfg->stream.packetSize = atoi(val);
        else if (!strcmp(key, "sops"))
            cfg->sops = parse_bool(val);
        else if (!strcmp(key, "local_audio"))
            cfg->local_audio = parse_bool(val);
        else if (!strcmp(key, "prefer_hw"))
            cfg->prefer_hw = parse_bool(val);
        else if (!strcmp(key, "videodec2_spike"))
            cfg->videodec2_spike = parse_bool(val);
        else if (!strcmp(key, "prefer_ycbcr"))
            cfg->prefer_ycbcr = parse_bool(val);
        else if (!strcmp(key, "enable_file_log"))
            cfg->enable_file_log = parse_bool(val);
        else if (!strcmp(key, "show_stats"))
            cfg->show_stats = parse_bool(val);
        else if (!strcmp(key, "autostart"))
            cfg->autostart = parse_bool(val);
        else if (!strcmp(key, "ui_theme")) {
            int theme = atoi(val);
            cfg->ui_theme = theme >= 0 && theme < 6 ? theme : 0;
        }
        else if (!strcmp(key, "wol_mac")) {
            snprintf(cfg->wol_mac, sizeof(cfg->wol_mac), "%s", val);
        }
        else if (!strcmp(key, "wol_auto")) {
            cfg->wol_auto = parse_bool(val);
        }
        else if (!strcmp(key, "surround51"))
            cfg->surround51 = parse_bool(val);
        else if (!strcmp(key, "touchpad_mouse"))
            cfg->touchpad_mouse = parse_bool(val);
        else if (!strcmp(key,"motion_disabled_apps"))
            snprintf(cfg->motion_disabled_apps,sizeof(cfg->motion_disabled_apps),"%s",val);
        else if (!strcmp(key, "gyro_motion"))
            cfg->gyro_motion = parse_bool(val);
        else if (!strcmp(key, "dec_pipeline_depth"))
            cfg->dec_pipeline_depth = atoi(val);
        else if (!strcmp(key, "dec_thread_prio"))
            cfg->dec_thread_prio = atoi(val);
        else if (!strcmp(key, "slices_per_frame"))
            cfg->slices_per_frame = atoi(val);
        else if (!strcmp(key, "dec_au_onion"))
            cfg->dec_au_onion = parse_bool(val);
        else if (!strcmp(key, "dec_fb_garlic"))
            cfg->dec_fb_garlic = parse_bool(val);
        else if (!strcmp(key, "bgra_workers"))
            cfg->bgra_workers = atoi(val);
        else if (!strcmp(key, "bgra_nt"))
            cfg->bgra_nt = atoi(val);
        else
            LOGW("config: clave desconocida '%s'", key);
    }
    fclose(f);

    /*
     * One-shot migration: rev < 2 files were written when the decode-tuning
     * defaults were depth=1 + AU in WC_GARLIC, and config_save pins every
     * key, so a plain default change would never reach existing installs.
     * Rev 2 defaults (validated as the fast path): pipelined Decode (depth=2,
     * overlaps CPU parse with HW decode; +1 frame of latency) and the AU
     * bitstream in cacheable ONION. Explicit user overrides survive from
     * rev >= 2 onward (the file carries cfg_rev = 2 after the next save).
     */
    if (config_split_host(cfg->host, &cfg->http_port) || !cfg->http_port) {
        cfg->host[0] = 0;
        cfg->http_port = GS_DEFAULT_HTTP_PORT;
        cfg->paired_before = false;
    }
    if (cfg_rev < 2) {
        LOGW("config: rev %d < 2; aplicando nuevos defaults de decode "
             "(depth %d→2, au_onion %d→1)",
             cfg_rev, cfg->dec_pipeline_depth, cfg->dec_au_onion ? 1 : 0);
        cfg->dec_pipeline_depth = 2;
        cfg->dec_au_onion = true;
    }

    LOGI("config: host=%s app=%s debug=%s %dx%d@%d br=%d pkt=%d hw=%d ycbcr=%d file_log=%d",
         cfg->host, cfg->app_name, cfg->debug_host,
         cfg->stream.width, cfg->stream.height, cfg->stream.fps, cfg->stream.bitrate,
         cfg->stream.packetSize, cfg->prefer_hw, cfg->prefer_ycbcr,
         cfg->enable_file_log);
    return 0;
}

int config_save(const app_config_t *cfg, const char *dir) {
    char path[512];
    config_ensure_dir(dir);
    snprintf(path, sizeof(path), "%s/moonlight.ini.tmp", dir);
    FILE *f = fopen(path, "w");
    if (!f) {
        LOGE("config: could not write %s", path);
        return -1;
    }
    fprintf(f,
            "# moonlight-ps4\n"
            "cfg_rev = 3\n"
            "host = %s\n"
            "http_port = %u\n"
            "paired_before = %s\n"
            "app = %s\n"
            "last_app = %s\n"
            "reduced_motion = %s\n"
            "controller_deadzone = %d\n"
            "swap_face_buttons = %s\n"
            "steam_big_picture = %s\n"
            "debug_host = %s\n"
            "width = %d\n"
            "height = %d\n"
            "fps = %d\n"
            "bitrate = %d\n"
            "packet_size = %d\n"
            "sops = %s\n"
            "local_audio = %s\n"
            "prefer_hw = %s\n"
            "videodec2_spike = %s\n"
            "prefer_ycbcr = %s\n"
            "enable_file_log = %s\n"
            "show_stats = %s\n"
            "autostart = %s\n"
            "ui_theme = %d\n"
            "wol_mac = %s\n"
            "wol_auto = %s\n"
            "surround51 = %s\n"
            "touchpad_mouse = %s\n"
            "motion_disabled_apps = %s\n"
            "gyro_motion = %s\n"
            "dec_pipeline_depth = %d\n"
            "dec_thread_prio = %d\n"
            "slices_per_frame = %d\n"
            "dec_au_onion = %s\n"
            "dec_fb_garlic = %s\n"
            "bgra_workers = %d\n"
            "bgra_nt = %d\n",
            cfg->host, (unsigned)cfg->http_port, cfg->paired_before ? "true" : "false", cfg->app_name,
            cfg->last_app,cfg->reduced_motion?"true":"false",cfg->controller_deadzone,cfg->swap_face_buttons?"true":"false",
            cfg->steam_big_picture?"true":"false",cfg->debug_host,
            cfg->stream.width, cfg->stream.height, cfg->stream.fps, cfg->stream.bitrate,
            cfg->stream.packetSize,
            cfg->sops ? "true" : "false",
            cfg->local_audio ? "true" : "false",
            cfg->prefer_hw ? "true" : "false",
            cfg->videodec2_spike ? "true" : "false",
            cfg->prefer_ycbcr ? "true" : "false",
            cfg->enable_file_log ? "true" : "false",
            cfg->show_stats ? "true" : "false",
            cfg->autostart ? "true" : "false",
            cfg->ui_theme,
            cfg->wol_mac,
            cfg->wol_auto ? "true" : "false",
            cfg->surround51 ? "true" : "false",
            cfg->touchpad_mouse ? "true" : "false",
            cfg->motion_disabled_apps,
            cfg->gyro_motion ? "true" : "false",
            cfg->dec_pipeline_depth, cfg->dec_thread_prio, cfg->slices_per_frame,
            cfg->dec_au_onion ? "true" : "false",
            cfg->dec_fb_garlic ? "true" : "false",
            cfg->bgra_workers, cfg->bgra_nt);
    int failed=ferror(f);
    if(fclose(f)!=0)failed=1;
    char destination[512];snprintf(destination,sizeof(destination),"%s/moonlight.ini",dir);
    if(failed || rename(path,destination)!=0){remove(path);return -1;}
    return 0;
}

bool config_title_motion_enabled(const app_config_t *cfg,int app_id){
    const char *p=cfg->motion_disabled_apps;
    while(*p){char *end;long id=strtol(p,&end,10);if(end==p)break;
        if(id==app_id && (*end==',' || !*end))return false;
        if(*end!=',')break;p=end+1;
    }
    return true;
}
int config_toggle_title_motion(app_config_t *cfg,int app_id){
    if(app_id<=0)return -1;
    char result[sizeof(cfg->motion_disabled_apps)]={0};size_t used=0;
    const char *p=cfg->motion_disabled_apps;int removed=0;
    while(*p){char *end;long id=strtol(p,&end,10);if(end==p || (*end && *end!=','))return -1;
        if(id==app_id)removed=1;
        else if(id>0 && id<=2147483647L){int n=snprintf(result+used,sizeof(result)-used,"%s%ld",used?",":"",id);
            if(n<0 || (size_t)n>=sizeof(result)-used)return -1;used+=(size_t)n;}
        p=*end?end+1:end;
    }
    if(!removed){int n=snprintf(result+used,sizeof(result)-used,"%s%d",used?",":"",app_id);if(n<0 || (size_t)n>=sizeof(result)-used)return -1;}
    memcpy(cfg->motion_disabled_apps,result,sizeof(result));return 0;
}
