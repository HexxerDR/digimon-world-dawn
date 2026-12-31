#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    u32 attr;
    u8 pad8[2];
    u16 ha;
} E0203D06C;

typedef struct {
    u8 pad0[0x28];
    u16 h28;
    u8 pad2a[4];
    u16 h2e;
    u8 pad30[2];
    s16 h32;
    u8 pad34[2];
    s16 h36;
    E0203D06C *w38;
} O0203D06C;

extern O0203D06C *sub_0208245c(void);
extern void sub_020754a4(u32 *, u16);

void sub_020754a4__fit(u32 *, s32 p1);
void func_arm9_0203D06C(void)
{
    s32 i;
    O0203D06C *o;
    s32 x;
    E0203D06C *e;
    s32 y;

    o = sub_0208245c();
    for (i = 0; i < o->h2e; i++) {
        e = &o->w38[i];
        if (e->ha != 0xffff) {
            x = (s16)(o->h32 + e->x);
            y = (s16)(o->h36 + e->y);
            if (x < -0x40) {
                x = -0x40;
            } else if (x > 0x100) {
                x = 0x100;
            }
            if (y < -0x40) {
                y = -0x40;
            } else if (y > 0xc0) {
                y = 0xc0;
            }
            e->attr = (e->attr & 0xfe00ffff) | ((x & 0x1ff) << 16);
            e->attr = (e->attr & ~0xff) | (y & 0xff);
            sub_020754a4__fit(&e->attr, o->h28);
        }
    }
}

