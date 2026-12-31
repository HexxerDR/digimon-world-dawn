#include "types.h"

void *sub_0209ba14(s32);
void sub_02019ad4(void *, void *, s32, s32);
typedef struct {
    s32 a;
    s32 b;
} PairS;

void sub_020b4e10(void *, PairS, void *, s32, s32);
extern u8 data_0212BAA0[];
extern u8 data_0212BA6C[];
extern u8 data_0212BAB4[];
extern u8 data_0212BACC[];

typedef struct {
    u8 pad0[0x1a4];
    s32 f1a4;
    s32 f1a8;
    u8 pad1[0x418 - 0x1ac];
    s32 f418;
    s32 f41c;
} InnerS;

typedef struct {
    InnerS *inner;
} OuterS;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
} NodeS;

void func_arm9_020B4EBC(OuterS *p, s32 x, s32 y)
{
    InnerS *in;
    PairS pair;
    NodeS *nd;

    in = p->inner;
    if (in == 0) {
        sub_02019ad4(data_0212BAA0, data_0212BA6C, 0, 0x23);
    }
    if (x == 0) {
        sub_02019ad4(data_0212BAB4, data_0212BA6C, 0, 0x24);
    }
    if (y != 1 && y != 0) {
        sub_02019ad4(data_0212BACC, data_0212BA6C, 0, 0x25);
    }
    if (y == 1) {
        in->f41c = 1;
    }
    pair = *(PairS *)&in->f1a4;
    if (pair.a == 0) {
        return;
    }
    nd = (NodeS *)sub_0209ba14(0x10);
    if (nd != 0) {
        nd->f0 = x;
        nd->fc = y;
        nd->f4 = in->f418;
        nd->f8 = (s32)in;
    }
    sub_020b4e10(p, pair, nd, 0, 1);
}
