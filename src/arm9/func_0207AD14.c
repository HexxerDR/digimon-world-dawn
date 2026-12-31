#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x18];
    u16 h18;
    u16 h1a;
    u8 pad1c[0xa];
    u16 h26;
    u8 pad28[0x30];
} E0207AD14;

typedef struct {
    u8 pad0[0x54];
    u16 h54[8];
    u8 pad64[8];
    s8 b6c[8];
    u8 pad74[0x10];
    u8 b84[8];
} S0207AD14;

extern E0207AD14 g_arm9_02184A68[];
extern s32 sub_0207b10c_r(s32);
extern S0207AD14 *sub_0207b154_r(s32);
extern void sub_0207be2c(s32, s32);
extern void sub_0207aec0(s32);

void func_arm9_0207AD14(s32 idx)
{
    E0207AD14 *e;
    S0207AD14 *s;
    s32 k;
    u16 old;

    if (idx < 0) {
        return;
    }
    if (idx >= 0x83) {
        return;
    }
    e = &g_arm9_02184A68[idx];
    if ((e->h1a & 1) == 0) {
        return;
    }
    k = e->h26;
    s = sub_0207b154_r(sub_0207b1f4((s16)(u16)sub_0207b10c_r(e->h18)));
    if (s == 0) {
        return;
    }
    sub_0207be2c(e->h18, k);
    if (s->b6c[k] == 0) {
        sub_0204b99c(4, s->h54[k]);
        old = s->h54[k];
        s->h54[k] = 0xffff;
        s->b84[k] = 0;
        sub_0207aec0(old);
    }
    sub_0201A154((u8 *)e, 0, 0x58);
}
