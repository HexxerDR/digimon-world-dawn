#include "types.h"

typedef struct Lt05Block7 {
    s32 w[7];
} Lt05Block7;

void sub_02007528(u8 *p, u8 v, s32 n);
s32 sub_020992a8(u8 *self, s32 *q, s32 n);
s32 sub_02099040(u8 *self, s32 v);
s32 sub_020995e0(u8 *self);
extern s32 data_021299A4[];
extern s32 data_021299BC[];

s32 func_arm9_02099E60(u8 *self, u8 *a)
{
    s32 (*cb)(void *, s32);
    s32 r;
    Lt05Block7 blk;

    cb = (s32 (*)(void *, s32))*(s32 *)(a + 0xc);
    sub_02007528(self, 0, 0x1c10);
    *(s32 *)(self + 0x1000 + 0xa2c) = -1;
    *(s32 *)(self + 0x1000 + 0xa30) = -1;
    blk = *(Lt05Block7 *)a;
    *(Lt05Block7 *)(self + 0x1004) = blk;
    r = cb(data_021299A4, 0xb68);
    *(s32 *)(self + 0x19c8) = r;
    if (*(s32 *)(self + 0x19c8) == 0) {
        *(s32 *)(self + 0x1020) = 1;
        return 1;
    }
    r = cb(data_021299BC, 0x5ea);
    *(s32 *)(self + 0x19cc) = r;
    if (*(s32 *)(self + 0x19cc) == 0) {
        *(s32 *)(self + 0x1020) = 1;
        return 1;
    }
    r = sub_020992a8(self, (s32 *)(self + 0x19f4 + 0x10), *(s32 *)(self + 0x100c));
    if (r == 0) {
        *(s32 *)(self + 0x1020) = 1;
        return 1;
    }
    r = sub_02099040(self, *(s32 *)a);
    if (r == 0) {
        *(s32 *)(self + 0x1020) = 1;
        return 1;
    }
    r = sub_020995e0(self);
    *(s32 *)(self + 0x1020) = r;
    if (*(s32 *)(self + 0x1020) == 0) {
        *(u8 *)(self + 0x1000) = 0xff;
    }
    return *(s32 *)(self + 0x1020);
}
