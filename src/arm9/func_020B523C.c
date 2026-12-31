#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020bcab8(void *, s32, s32 *);
void sub_020bc8bc(u8 *, s32, u8 *);
void sub_020b4ebc(u8 *, s32, s32);
extern u8 data_0212BB5C[];
extern u8 data_0212BB84[];
extern u8 data_0212BB9C[];

typedef struct {
    u8 pad0[0x1d4];
    s32 f1d4;
    s32 f1d8;
} InnerS;

typedef struct {
    InnerS *inner;
} OuterS;

s32 func_arm9_020B523C(OuterS *p)
{
    s32 v;
    s32 r;
    InnerS *in;

    in = p->inner;
    r = sub_020bcab8(p, in->f1d4, &v);
    if (r != 0) {
        return r;
    }
    if (v == 4) {
        sub_020bc8bc((u8 *)p, 0x107, data_0212BB5C);
        sub_020b4ebc((u8 *)p, 4, 1);
        return 4;
    }
    if (v == 0) {
        return 0;
    }
    if (v != 3) {
        sub_02019ad4(data_0212BB84, data_0212BB9C, 0, 0x2ef);
    }
    in->f1d8 = 2;
    return 0;
}
