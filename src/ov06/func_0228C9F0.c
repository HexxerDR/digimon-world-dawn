#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[8]; u8 f30; u8 pad31[0xb]; s16 f3c; s16 f3e; s32 f40; } Obj0228C9F0;
typedef struct { u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; } Pos0228C9F0;
extern s32 g_02298ae8;
extern Obj0228C9F0 *sub_02082478(s32);
extern Pos0228C9F0 *sub_020d1054(s32, s32);

s32 func_ov06_0228C9F0(s32 mode, s16 *px, s16 *py)
{
    Obj0228C9F0 *o;
    Pos0228C9F0 *p;
    if (g_02298ae8 == 0) {
        return -2;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f30 != 1) {
        return -2;
    }
    p = sub_020d1054((o->flags & 1) == 0, o->f40);
    if (px != 0) {
        *px = p->x;
        if (mode == 0) {
            *px += o->f3c;
        }
    }
    if (py != 0) {
        *py = p->y;
        if (mode == 0) {
            *py += o->f3e;
        }
    }
    return -1;
}
