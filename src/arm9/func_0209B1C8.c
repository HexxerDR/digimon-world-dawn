#include "types.h"

/* DWCi_NetCheck_Start (NitroDWC auth_netcheck.c) */

typedef void *(*NasAllocFunc)(void *name, s32 size);

typedef struct NetCheckCallbacks {
    NasAllocFunc alloc;
    void *free;
    void *param;
} NetCheckCallbacks;

typedef struct NetCheckWork {
    u8 threadStack[0x1000];
    s32 state;
    s32 error;
    u8 unk_1008[0x100];
    NetCheckCallbacks callbacks;
    char *body302;
    char *bodyWayport;
    u8 thread[0xc0];
    u8 mutex[0x18];
} NetCheckWork;


void sub_02007528(void *p, u8 v, s32 n);
void sub_02005c24(void *p);
void sub_0209af60(void);
extern NetCheckWork *data_021F502C;
extern s32 data_021F5034;
extern void *data_021F5038;
extern u8 data_02129B64[];
extern u8 data_02129B78[];

s32 func_arm9_0209B1C8(NetCheckCallbacks *callbacks)
{
    NasAllocFunc alloc = callbacks->alloc;
    if (data_021F502C) {
        return 4;
    }
    data_021F502C = alloc(data_02129B64, 0x11f4);
    if (!data_021F502C) {
        return 4;
    }
    sub_02007528(data_021F502C, 0, 0x11f4);
    data_021F502C->error = -99999;
    data_021F502C->callbacks = *callbacks;
    if (data_021F5038) {
        return 4;
    }
    data_021F5038 = alloc(data_02129B78, 0x1c10);
    if (!data_021F5038) {
        return 4;
    }
    data_021F5034 = 0;
    sub_02005c24(&data_021F502C->mutex);
    sub_0209af60();
    return 0;
}
