#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    u8 pad24[4];
    s32 w28;
    s32 w2c;
} O020DC5A4;

extern O020DC5A4 *g_arm9_021FA878;

void func_arm9_020DC5A4(s32 a, s32 b, s32 c)
{
    O020DC5A4 *p = g_arm9_021FA878;
    u32 ok = (p != 0);

    if (ok) {
        p->w20 = b;
        p->w28 = a;
        p->w2c = c;
    }
}
