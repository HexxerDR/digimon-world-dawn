#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1e];
    u16 h1e;
    u8 pad20[4];
    u32 w24;
    u8 pad28[0xc];
    u8 b34[0x88 - 0x34];
    u16 h88;
    u8 pad8a[0xbe - 0x8a];
    u16 hbe;
    u8 padc0[0xd0 - 0xc0];
    u16 hd0;
    u8 padd2[0x130 - 0xd2];
} E02061CA8;

typedef struct {
    u8 pad0[0x12];
    s16 h12;
} G02061CA8;

extern E02061CA8 g_arm9_0217A310[];
extern G02061CA8 g_arm9_02170F38;
extern void sub_0206622c_r(s32);
extern void sub_020626d0(void *);
extern void sub_0207d67c(void *);
extern void sub_02062174(u16);
extern void sub_02066fa4(s16);

void func_arm9_02061CA8(u32 idx)
{
    E02061CA8 *e;

    if (idx >= 0x30) {
        return;
    }
    e = &g_arm9_0217A310[idx];
    if ((e->w24 & 1) == 0) {
        return;
    }
    sub_020626d0(e);
    sub_0206622c_r(idx);
    sub_0207d67c(e->b34);
    sub_02062174(e->h1e);
    sub_02066fa4(e->h88 - g_arm9_02170F38.h12);
    if (e->hbe != 0xffff) {
        sub_02062174(e->hbe);
        sub_02066fa4(e->hd0 - g_arm9_02170F38.h12);
    }
    sub_02007528(e, 0, 0x130);
}

