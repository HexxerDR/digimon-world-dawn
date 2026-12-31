#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[0x10]; s32 f30; } Obj0228FB2C;
extern Obj0228FB2C *sub_0228fa88(void);
extern void sub_020cfd94(s32, s32);
extern void sub_020cfd04(s32, s32);

void func_ov06_0228FB2C(s32 a)
{
    Obj0228FB2C *o = sub_0228fa88();
    switch (a) {
    case 100:
        sub_020cfd94(o->f30, 0);
        sub_020cfd94(o->f30, 1);
        o->f1c = 0;
        break;
    case 101:
        sub_020cfd04(o->f30, 0);
        sub_020cfd04(o->f30, 1);
        o->f1c = 1;
        break;
    }
}
