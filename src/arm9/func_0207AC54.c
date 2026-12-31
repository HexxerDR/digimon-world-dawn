#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x18];
    u16 h18;
    u16 h1a;
    u8 pad1c[0xa];
    u16 h26;
    u8 pad28[0x30];
} E0207AC54;

typedef struct {
    u8 pad0[0x44];
    u16 h44[8];
    u8 pad54[0x10];
    s8 b64[8];
    u8 pad6c[0x10];
    u8 b7c[8];
} S0207AC54;

extern E0207AC54 g_arm9_02187770[];
extern s32 sub_0207b10c_r(s32);
extern S0207AC54 *sub_0207b154_r(s32);
extern void sub_0207bc2c(s32, s32);
extern void sub_0207add4(s32);

void func_arm9_0207AC54(s32 idx)
{
    E0207AC54 *e;
    S0207AC54 *s;
    s32 k;
    u16 old;

    if (idx < 0) {
        return;
    }
    if (idx >= 0x83) {
        return;
    }
    e = &g_arm9_02187770[idx];
    if ((e->h1a & 1) == 0) {
        return;
    }
    k = e->h26;
    s = sub_0207b154_r(sub_0207b1f4((s16)(u16)sub_0207b10c_r(e->h18)));
    if (s == 0) {
        return;
    }
    sub_0207bc2c(e->h18, k);
    if (s->b64[k] == 0) {
        sub_0204b934(4, s->h44[k]);
        old = s->h44[k];
        s->h44[k] = 0xffff;
        s->b7c[k] = 0;
        sub_0207add4(old);
    }
    sub_0201A154((u8 *)e, 0, 0x58);
}
