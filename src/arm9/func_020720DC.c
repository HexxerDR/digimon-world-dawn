#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u16 h6;
    u8 pad8[0x4a];
    s16 h52;
    u8 b54[0x208];
    s32 w25c[0x83];
    u8 b468[0x108];
    s32 w570;
} O020720DC;

extern O020720DC g_arm9_0217FE7C[];
extern u16 sub_0205f7a4(u8 *, u16 *);

void func_arm9_020720DC(s16 idx, s32 kind, s16 val)
{
    O020720DC *o = &g_arm9_0217FE7C[idx];
    if ((o->b1 & 1) == 0) return;
    o->b1 |= 2;
    switch (kind) {
    case 0:
        o->h6 = sub_0205f7a4(o->b468, data_02139EC0);
        break;
    case 1:
        o->h6 = sub_0205f7a4(o->b468, data_02139EC0);
        break;
    }
    o->h52 = val;
}
