#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x54 - 8];
    u16 ids[4];
} F0203450C;

typedef struct {
    u8 pad0[0x30];
    u16 ids[4];
} E0203450C;

extern F0203450C *func_arm9_02032AE4(void);
extern s32 sub_02032aa4(s32);
extern E0203450C *sub_02032BA4(s32 a);
extern u8 *func_arm9_02032E4C(u16 id);
extern u8 g_arm9_0213D300[] __attribute__((aligned(4)));

s32 func_arm9_0203450C(s32 a, s32 b)
{
    s32 idx;
    F0203450C *f;
    E0203450C *e;
    s32 i;
    s32 j;
    u8 *q;
    s32 res;

    res = 0;
    f = func_arm9_02032AE4();
    if (f == 0) return res;
    idx = sub_02032aa4(a);
    if (idx < 0 || idx >= 0x28) return 0;
    e = sub_02032BA4(f->w4);
    if (e == 0) return res;
    for (i = 0; i < 4; i++) {
        if (e->ids[i] == 0xffff) continue;
        q = func_arm9_02032E4C(e->ids[i]);
        if (q == 0) return 0;
        if (q[0x18] != b) continue;
        for (j = 0; j < 4; j++) {
            if (f->ids[j] == e->ids[i]) break;
        }
        if (j < 4) continue;
        g_arm9_0213D300[idx] |= 1 << i;
        res = 1;
    }
    return res;
}
