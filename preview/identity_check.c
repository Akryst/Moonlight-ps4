#include "../src/gamestream/certgen.h"
#include "../src/gamestream/gs_errors.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void log_printf(const char *fmt,...) { (void)fmt; }

int main(void) {
    char dir[]="/tmp/moonlight-pair-XXXXXX";
    assert(mkdtemp(dir));
    client_identity_t id;
    assert(identity_init(&id,dir)==GS_OK);
    char saved[sizeof(id.cert_pem)];
    strcpy(saved,id.cert_pem);
    identity_free(&id);
    assert(identity_init(&id,dir)==GS_OK && !strcmp(saved,id.cert_pem));
    identity_free(&id);
    char path[128];
    snprintf(path,sizeof(path),"%s/key.pem",dir);
    FILE *f=fopen(path,"wb");assert(f);
    fputs("incomplete",f);fclose(f);
    assert(identity_init(&id,dir)!=GS_OK);
    identity_free(&id);
    f=fopen(path,"rb");assert(f && fseek(f,0,SEEK_END)==0 && ftell(f)==10);
    fclose(f);
    assert(!unlink(path));
    snprintf(path,sizeof(path),"%s/cert.pem",dir);
    assert(!unlink(path) && !rmdir(dir));
    puts("Pairing identity survives restart and invalid keys are preserved");
}
