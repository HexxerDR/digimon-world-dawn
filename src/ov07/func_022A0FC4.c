#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x60];
    u8 id;
} Obj022A0FC4;

typedef struct {
    u8 pad0[0xe];
    s16 a;
    s16 b;
} Pos022A0FC4;

Pos022A0FC4 *sub_0204fbdc(u8);
void sub_0204fbf8(u8, s32, s32);
void sub_02002860(s32, s32, s32, s32, s32);

s32 func_ov07_022A0FC4(Obj022A0FC4 *o)
{
    Pos022A0FC4 *pos;
    s32 r;
    s16 v;
    s32 b;

    r = 0;
    pos = sub_0204fbdc(o->id);
    if (pos == 0) {
        return 1;
    }
    b = pos->b;
    v = pos->a + 2;
    if (v >= 1) {
        v = 1;
        r = v;
    }
    sub_0204fbf8(o->id, v, b);
    sub_02002860(0x4001050, 2, 0x3d, 10, 6);
    return r;
}
