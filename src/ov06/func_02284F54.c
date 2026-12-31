#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0xe]; s16 w; s16 h; } Rect02284F54;
typedef struct { s32 pad0; s32 f4; } Party02284F54;
typedef struct { u8 pad0[0x28]; s32 f28; u8 pad2c[4]; u8 f30; u8 pad31[5]; u16 f36; } Obj02284F54;
extern Rect02284F54 *sub_0204fbdc(u8);
extern Party02284F54 *sub_02032ae4(s32);
extern u16 sub_020306ec(s32);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207d298(s32, u16);

void func_ov06_02284F54(Obj02284F54 *o)
{
    Rect02284F54 *r = sub_0204fbdc(o->f30);
    Party02284F54 *p = sub_02032ae4(o->f28);
    u16 v = sub_020306ec(p->f4);
    o->f36 = sub_0207aaa8(v, (r->w + 1) * 8, (r->h + 2) * 8, 12, 0);
    sub_0207d298(o->f36, 0);
}
