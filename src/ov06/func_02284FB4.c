#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0xe]; s16 w; s16 h; } Rect02284FB4;
typedef struct { u8 pad0[0x28]; s32 f28; u8 pad2c[4]; u8 f30; u8 pad31[3]; u16 f34; u8 pad36[2]; s32 f38; } Obj02284FB4;
extern Rect02284FB4 *sub_0204fbdc(u8);
extern u8 *sub_02032ae4(s32);
extern s32 sub_0203cc88(void *, s16, s16, s32, s32, s32, s32, s32);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207c078(u16, s32, s8);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(s32, u16);

void func_ov06_02284FB4(Obj02284FB4 *o)
{
    Rect02284FB4 *r = sub_0204fbdc(o->f30);
    u8 *m = sub_02032ae4(o->f28);
    o->f38 = sub_0203cc88(m + 8, (r->w + 3) * 8 - 8, r->h * 8, 0xd, 0, 0, 1, 0);
    o->f34 = sub_0207aaa8(0x15b, (r->w + 2) * 8 - 8, r->h * 8 - 2, 0xb, 0);
    sub_0207c078(o->f34, 2, -1);
    sub_0207d298(o->f34, 0);
    sub_0207d358(o->f34, 0x7e);
}
