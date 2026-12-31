#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u32 w24;
    u8 pad28[0x130 - 0x28];
} E02061B58;

extern E02061B58 g_arm9_02176A10[];
extern void sub_020640d8_r(s32);

void func_arm9_02061B58(u32 idx, u32 f)
{
    E02061B58 *e;
    u32 k;

    if (idx >= 0x30) {
        return;
    }
    e = &g_arm9_02176A10[idx];
    if ((e->w24 & 1) == 0) {
        return;
    }
    k = f & 0xf0;
    if (k != 0) {
        e->w24 = e->w24 & ~0xf0;
    }
    e->w24 = e->w24 | f;
    switch (k) {
    case 0x10:
        sub_02063a24((s32 *)e);
        break;
    case 0x20:
    case 0x30:
    case 0x40:
        e->w24 = e->w24 | 0x400;
        sub_02063ee8((s32 *)e);
        break;
    case 0x50:
        sub_020640d8_r(e->w20);
        break;
    }
}


