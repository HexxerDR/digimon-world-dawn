#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[8]; u8 f30; u8 pad31[0x1f]; s32 a50[8]; s32 f70; s32 f74; u8 pad78[0xc]; s32 f84; } Obj0228DCA0;
typedef struct { s16 x; s16 y; s16 w; s16 h; } R4;
extern void sub_020d1348(R4 *, s32, s32);
extern void sub_0207c3c8(s32, u16, u16);
extern void sub_0207c37c(s32, u16, u16);

void func_ov06_0228DCA0(Obj0228DCA0 *o)
{
    R4 r;
    s32 x = 9999;
    s32 y = 9999;
    if (o->f84 < 0) {
        return;
    }
    if (o->f70 > 0 && o->f30 == 1 && o->f74 >= 0) {
        sub_020d1348(&r, (o->flags & 1) == 0, o->a50[o->f74]);
        x = r.x + r.w / 2;
        y = r.y + r.h;
    }
    if (o->flags & 1) {
        sub_0207c3c8(o->f84, x, y);
    } else {
        sub_0207c37c(o->f84, x, y);
    }
}
