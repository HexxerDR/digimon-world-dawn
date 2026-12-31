#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[8]; u8 mode; u8 pad31[0xf]; s32 f40; } Obj0228CEE0;
typedef struct { u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; } Pos0228CEE0;
extern s32 g_02298ae8;
extern Obj0228CEE0 *sub_02082478(s32);
extern Pos0228CEE0 *sub_020d1054(s32, s32);

BOOL func_ov06_0228CEE0(s16 *out)
{
    Obj0228CEE0 *o;
    Pos0228CEE0 *p;
    if (out == NULL) {
        return 0;
    }
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->mode != 1) {
        return 0;
    }
    p = sub_020d1054((o->flags & 1) == 0, o->f40);
    out[0] = p->x;
    out[1] = p->y;
    return 1;
}
