/* Enable the console callback declarations without linking a console SDK. */
#define __ORBIS__ 1
#include "../src/stream.c"
#include <assert.h>

void log_printf(const char *fmt, ...) { (void)fmt; }
void log_notify(const char *fmt, ...) { (void)fmt; }
void input_reset(void) {}
void input_request_quit(void) {}
void video_present_begin_session(int depth) { (void)depth; }
void video_stats_begin_session(void) {}
const char *LiGetStageName(int stage) { (void)stage; return "RTSP"; }

int LiStartConnection(PSERVER_INFORMATION server, PSTREAM_CONFIGURATION stream,
                      PCONNECTION_LISTENER_CALLBACKS cl, PDECODER_RENDERER_CALLBACKS dr,
                      PAUDIO_RENDERER_CALLBACKS ar, void *video, int vf, void *audio, int af) {
    (void)server; (void)stream; (void)cl; (void)dr; (void)ar;
    (void)video; (void)vf; (void)audio; (void)af;
    assert(!handshake_error[0]);
    cl_connection_started();
    assert(atomic_load(&connection_state) == STREAM_ACTIVE);
    cl_connection_terminated(-1);
    cl_connection_started(); /* a late callback must not erase a drop */
    return 0;
}

static int response;
int http_get_timeout(const char *host, unsigned short port, int tls, const char *path,
                     http_resp_t *resp, unsigned flags, unsigned timeout) {
    (void)host; (void)port; (void)tls; (void)path;
    (void)resp; (void)flags; (void)timeout;
    return response;
}
void http_resp_free(http_resp_t *resp) { (void)resp; }

static void finish_catalog(unsigned generation, int rc) {
    catalog_job_t *job = malloc(sizeof(*job));
    assert(job);
    *job = catalog;
    job->generation = generation;
    response = rc;
    catalog_worker(job);
}

int main(void) {
    connect_slot_t *old = connect_reserve("192.168.1.139", 47989);
    assert(old && !connect_reserve("192.168.1.139", 47989));
    connect_slot_t *live = connect_reserve("192.168.1.74", 47989);
    assert(live && live != old && !strcmp(old->host, "192.168.1.139"));
    atomic_store(&old->busy, 0);
    assert(!connect_reserve("192.168.1.74", 47989));
    atomic_store(&live->busy, 0);
    app_config_t cfg = {0};
    cl_stage_failed(1, 42);
    assert(strstr(handshake_error, "42"));
    assert(start_connection(&cfg) == 0);
    assert(atomic_load(&connection_state) == STREAM_DROPPED);
    catalog.generation = 2;
    strcpy(catalog.host, "192.168.0.2");
    finish_catalog(1, GS_OK);
    assert(!stream_take_catalog_update());
    finish_catalog(2, GS_OK);
    assert(stream_take_catalog_update() && !stream_take_catalog_update());
    finish_catalog(2, GS_IO_ERROR);
    assert(!catalog.host[0] && !stream_take_catalog_update());
    puts("Session callbacks, fresh errors and catalog isolation passed");
}
