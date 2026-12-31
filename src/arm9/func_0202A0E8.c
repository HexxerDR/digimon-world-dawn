#include "types.h"
#include "arm9_d.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 pad_c[3];
    s32 (*cb)();
    u32 *w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 pad_2c[2];
    u32 w34;
    s32 w38;
    s32 pad_3c[4];
    s32 w4c;
    s32 w50;
} G0202A0E8;

extern G0202A0E8 data_02134984;
extern u8 data_021349D8[];
extern void sub_0200bdd8(u8 *);
extern void sub_0200bce4(u8 *, u32 *, s32);
extern void sub_0200bc20(u32 *, u8 *);
extern void sub_02029ddc(void);
extern s32 sub_02029da4(void);

void func_arm9_0202A0E8(void)
{
    u32 *p;
    u32 r;
    s32 n;
    s32 i;

    switch (data_02134984.w4c) {
    case 10:
        n = data_02134984.w20;
        {u32 q = ((u32)data_02134984.w38 % data_02134984.w34); r = q * n;}
        data_02134984.w4 = data_02134984.cb(r, data_02134984.w1c, n);
        if (data_02134984.w4 != 0) {
            data_02134984.w0 = -1;
            data_02134984.w4c = 0;
        } else {
            data_02134984.w4c = 1;
            data_02134984.w50 = 9;
        }
        if (data_02134984.w38 > -1) {
            data_02134984.w38 = data_02134984.w38 - 1;
        }
        return;
    case 7:
    case 8:
        p = data_02134984.w1c;
        n = data_02134984.w38;
        if (n == -1) {
            data_02134984.w38 = p[6];
        } else {
            data_02134984.w38 = n + 1;
            p[6] = n + 1;
        }
        {u32 q = ((u32)data_02134984.w38 % data_02134984.w34); r = q * data_02134984.w20;}
        i = 0;
        do {
            p[i] = 0;
            i = i + 1;
        } while (i < 4);
        sub_0200bdd8(data_021349D8);
        sub_0200bce4(data_021349D8, data_02134984.w1c, data_02134984.w28);
        sub_0200bc20(p, data_021349D8);
        data_02134984.w4 = data_02134984.cb(r, data_02134984.w1c, data_02134984.w20);
        if (data_02134984.w4 != 0) {
            data_02134984.w0 = -1;
            data_02134984.w4c = 0;
            return;
        }
        data_02134984.w4c = 1;
        data_02134984.w50 = 9;
        return;
    case 9:
        if (data_02134984.w8 == 0) {
            data_02134984.w0 = 2;
            data_02134984.w4 = 0;
        } else {
            sub_02029ddc();
        }
        data_02134984.w4c = 0;
        data_02134984.w50 = 0;
        data_02134984.w24 = 0;
        data_02134984.w28 = 0;
        return;
    case 1:
        if (sub_02029da4() != 0) {
            data_02134984.w4c = data_02134984.w50;
        }
        return;
    case 0:
        return;
    case 2:
        return;
    case 3:
        return;
    case 4:
        return;
    case 5:
        return;
    case 6:
        return;
    }
}
