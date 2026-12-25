/* Launch ladder implementation - see launch_flow.h for the contract. */

#include "launch_flow.h"
#include "gs_errors.h"
#include "../log.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

static void progress_set(launch_progress_t *p, const char *fmt, ...) {
    if (!p)
        return;
    va_list ap;
    pthread_mutex_lock(&p->mutex);
    va_start(ap, fmt);
    vsnprintf(p->phase, sizeof(p->phase), fmt, ap);
    va_end(ap);
    pthread_mutex_unlock(&p->mutex);
}

void launch_progress_read(launch_progress_t *p,char *out,size_t cap){
    pthread_mutex_lock(&p->mutex);snprintf(out,cap,"%s",p->phase);pthread_mutex_unlock(&p->mutex);
}

/* Cancellation checkpoint: call between the ladder's steps. */
static int flow_stopped(launch_progress_t *p) {
    return p && p->cancelled;
}

static const char *game_or(const char *display_name) {
    return display_name && display_name[0] ? display_name : "the game";
}

int launch_app_flow(gs_server_t *server, STREAM_CONFIGURATION *stream,
                    int app_id, bool sops, bool local_audio,
                    const char *display_name, launch_progress_t *progress) {
    progress_set(progress, "Preparing...");
    int resuming = server->currentGame == app_id;
    if (flow_stopped(progress))
        goto cancelled;

    if (server->currentGame && server->currentGame != app_id) {
        progress_set(progress, "Another game is running. Close it from the library first.");
        return -1;
    }

    progress_set(progress, "Asking your PC to start '%s'...",
                 game_or(display_name));

    int rc = gs_start_app(server, stream, app_id, sops, local_audio, 0xf);
    if (rc == GS_OK)
        goto ok;

    LOGW("launch flow: attempt 1 FAIL: %s", gs_error ? gs_error : "?");
    if (flow_stopped(progress))
        goto cancelled;

    if (rc == GS_IO_ERROR) {
        /* Transport-level failure: the request may have reached the host.
         * Ask the server what actually happened before deciding. */
        progress_set(progress, "No answer - checking your PC...");
        if (gs_refresh_status(server) != GS_OK || !server->paired) {
            progress_set(progress, "Could not check the session. Try again.");
            return -1;
        }
        if (flow_stopped(progress))
            goto cancelled;
        if (resuming && !server->currentGame) {
            progress_set(progress, "The session ended. Return to the library.");
            return -1;
        }
        if (server->currentGame && server->currentGame != app_id) {
            progress_set(progress, "Another game is running on your PC.");
            return -1;
        }
        progress_set(progress, "No answer - retrying...");
        LOGI("launch flow: launch retry (fresh connection)");
        if (gs_start_app(server, stream, app_id, sops, local_audio, 0xf) == GS_OK)
            goto ok;
        LOGW("launch flow: attempt 2 FAIL: %s", gs_error ? gs_error : "?");
    }

    progress_set(progress, "Could not start the game. (%s)",
                 gs_error ? gs_error : "no answer");
    return -1;

ok:
    /* Leave any game running if cancellation raced the host response. */
    if (flow_stopped(progress))
        goto cancelled;
    progress_set(progress, "'%s' is starting on your PC...",
                 game_or(display_name));
    return 0;

cancelled:
    progress_set(progress, "Cancelled.");
    return -2;
}

int launch_refresh_flow(gs_server_t *server,int *app_id,const char *name,launch_progress_t *p){
    progress_set(p,"Refreshing games on your PC...");
    if(flow_stopped(p))return -2;
    (void)gs_refresh_status(server);
    if(flow_stopped(p))return -2;
    app_entry_t *apps=NULL;
    if(gs_applist(server,&apps)!=GS_OK){progress_set(p,"Could not refresh games: %s",gs_error?gs_error:"no answer");return -1;}
    int found=0;
    for(app_entry_t *a=apps;a;a=a->next)if(name && name[0] && !strcasecmp(a->name,name)){*app_id=a->id;found=1;break;}
    xml_applist_free(apps);
    if(flow_stopped(p))return -2;
    if(!found){progress_set(p,"This game is no longer in the PC's application list.");return -1;}
    return 0;
}
int launch_resume_flow(gs_server_t *server,STREAM_CONFIGURATION *stream,int app_id,bool sops,bool local_audio,const char *name,launch_progress_t *p){
    progress_set(p,"Reconnecting to your PC...");
    if(flow_stopped(p))return -2;
    if(gs_refresh_status(server)!=GS_OK){progress_set(p,"PC unavailable: %s",gs_error?gs_error:"no answer");return -1;}
    if(!server->paired){progress_set(p,"Could not verify the session. Reconnect to your PC.");return -1;}
    if(flow_stopped(p))return -2;
    if(!server->currentGame){progress_set(p,"The session ended. Start the game from the library.");return -1;}
    if(server->currentGame!=app_id){progress_set(p,"A different game is running on your PC.");return -1;}
    progress_set(p,"Resuming '%s'...",game_or(name));
    int rc=gs_start_app(server,stream,app_id,sops,local_audio,0xf);
    if(flow_stopped(p))return -2;
    if(rc!=GS_OK){progress_set(p,"Could not resume: %s",gs_error?gs_error:"no answer");return -1;}
    return 0;
}
