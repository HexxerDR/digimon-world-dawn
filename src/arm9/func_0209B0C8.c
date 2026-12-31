#include "types.h"

/* DWCi_NetCheck_Destroy (NitroDWC auth_netcheck.c) */
typedef void (*NasFreeFunc)(const char *, void *, s32);

typedef struct {
    u8 pad[0x110c];
    NasFreeFunc free;
    u8 pad1110[4];
    void *body302;
    void *bodyWayport;
} NetCheckWork;


void sub_020996A4(void *a);
void sub_02098174(void);
extern NetCheckWork *data_021F502C;
extern void *data_021F5038;
extern char data_02129B40[];
extern char data_02129A18[];
extern char data_02129ACC[];
extern char data_02129B50[];

void func_arm9_0209B0C8(void)
{
    NasFreeFunc cb = data_021F502C->free;
    if (data_021F5038) {
        sub_020996A4(data_021F5038);
        cb(data_02129B40, data_021F5038, 0);
        data_021F5038 = 0;
    }
    sub_02098174();
    if (!data_021F502C) {
        return;
    }
    if (data_021F502C->body302) {
        cb(data_02129A18, data_021F502C->body302, 0);
        data_021F502C->body302 = 0;
    }
    if (data_021F502C->bodyWayport) {
        cb(data_02129ACC, data_021F502C->bodyWayport, 0);
        data_021F502C->bodyWayport = 0;
    }
    cb(data_02129B50, data_021F502C, 0);
    data_021F502C = 0;
}

