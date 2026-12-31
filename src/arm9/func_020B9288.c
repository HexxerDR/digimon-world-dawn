#include "types.h"

void sub_02019ad4(void *, void *, s32, s32);
void sub_020bcd8c(void *, void *);
s32 sub_020b0a28(s32);
s32 *sub_020b09b8(s32, s32);
void sub_020b351c(void *, s32, s32, s32);
void sub_020b0740(s32, s32);
void sub_020b939c(void *, s32 *);

extern u8 data_0212C340[];
extern u8 data_0212C350[];
extern u8 data_0212C454[];
extern u8 data_0212C458[];

void func_arm9_020B9288(s32 **p0, s32 *p1) {
    s32 *o = p0[0];
    s32 *cur;
    s32 *nx;
    s32 *mid;
    s32 z;

    if (p1 == NULL) {
        sub_02019ad4(data_0212C340, data_0212C350, 0, 0x213);
    }
    cur = (s32 *)o[0x434 / 4];
    if (cur == p1) {
        o[0x434 / 4] = p1[0x3c / 4];
    } else {
        nx = (s32 *)cur[0x3c / 4];
        while (nx != p1) {
            if (nx == NULL) {
                sub_02019ad4(data_0212C454, data_0212C350, 0, 0x225);
                sub_020bcd8c(p0, data_0212C458);
                return;
            }
            cur = nx;
            nx = (s32 *)cur[0x3c / 4];
        }
        cur[0x3c / 4] = p1[0x3c / 4];
    }
    if (sub_020b0a28(p1[0x38 / 4]) != 0) {
        z = 0;
        do {
            mid = sub_020b09b8(p1[0x38 / 4], z);
            if (mid[0x10 / 4] < 0x64) {
                sub_020b351c(p0, p1[0xc / 4], mid[0x10 / 4], mid[0] + mid[0x14 / 4]);
            }
            sub_020b0740(p1[0x38 / 4], z);
        } while (sub_020b0a28(p1[0x38 / 4]) != 0);
    }
    sub_020b939c(p0, p1);
}
