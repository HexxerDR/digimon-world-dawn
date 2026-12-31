#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; u8 f30; u8 pad31[0x1f]; s32 a50[8]; s32 f70; u8 pad74[0x14]; s32 f88; s32 a8c[16]; s32 fcc; s32 fd0; } Obj0228CB04;
extern s32 g_02298ae8;
extern Obj0228CB04 *sub_02082478(s32);
extern void sub_0228caa0(void);

s32 func_ov06_0228CB04(void)
{
    Obj0228CB04 *o;
    s32 i;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    sub_0228caa0();
    o->fd0 = 0;
    for (i = 0; i < o->f70 && o->fd0 < 16; i++) {
        o->a8c[o->fd0++] = o->a50[i];
    }
    o->fcc = 0;
    o->f88 = 0xB4;
    o->f30 = 2;
    return 1;
}
