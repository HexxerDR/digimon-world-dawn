#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u16 h4;
    u8 pad6[0x14 - 6];
} E020CDE3C;

typedef struct {
    u8 pad[0x3c14];
    E020CDE3C arr[0x32];
} G020CDE3C;

extern G020CDE3C g_arm9_021357C8;
extern E020CDE3C g_arm9_021393DC[];
extern s32 sub_0202e9d0(void);

s32 func_arm9_020CDE3C(u16 id)
{
    s32 i;
    E020CDE3C *q;
    for (i = 0; i < 0x32; i++) {
        if (g_arm9_021357C8.arr[i].w0 == 0) break;
    }
    if (i == 0x32) return 0;
    q = &g_arm9_021393DC[i];
    g_arm9_021393DC[i].w0 = sub_0202e9d0();
    q->h4 = id;
    return g_arm9_021393DC[i].w0;
}

