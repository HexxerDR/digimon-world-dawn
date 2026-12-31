#include "types.h"

/* DWC utility keyboard: touch (dwcutilui keyboard.c, older version) */

typedef struct {
    u16 x;
    u16 y;
} KbdPos;

extern u8 data_0225027C[];
extern KbdPos data_0224F898[];
extern u16 data_0224F84C[];
extern u8 *data_02253A3C;
extern KbdPos data_0224F878[];
extern KbdPos data_0224F888[];
extern KbdPos data_0224F870[];
extern u16 data_0224F848[];

s32 sub_0224be64(void *);
void sub_0224b6b8(void *, void *, void *);
void sub_022311f8(s32);
void sub_02244d90(s32);

void func_ov03_0223124C(void)
{
    u16 rect[6];
    s32 i;

    if (sub_0224be64(data_0225027C) == 0) {
        goto E;
    }
    for (i = 0; i < 0x2f; i++) {
        sub_0224b6b8(&data_0224F898[i], data_0224F84C, rect);
        if (sub_0224be64(rect) != 0) {
            if (*(s8 *)(data_02253A3C + 0x11e) != i) {
                goto E;
            }
            sub_022311f8(i);
            goto F;
        }
    }
    for (i = 2; i < 4; i++) {
        sub_0224b6b8(&data_0224F878[i], &data_0224F888[i], rect);
        if (sub_0224be64(rect) != 0) {
            if (*(s8 *)(data_02253A3C + 0x11e) != i + 0x2f) {
                goto E;
            }
            sub_022311f8(i + 0x2f);
            if (i != 3) {
                return;
            }
            data_02253A3C[0x122]++;
            if (data_02253A3C[0x122] < 0x28) {
                return;
            }
            if (data_02253A3C[0x123] == 0) {
                sub_02244d90(9);
                *(s8 *)(data_02253A3C + 0x11e) = -1;
                return;
            }
            data_02253A3C[0x11c] = 0x80;
            data_02253A3C[0x122] -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        sub_0224b6b8(&data_0224F870[i], data_0224F848, rect);
        if (sub_0224be64(rect) != 0) {
            if (*(s8 *)(data_02253A3C + 0x11e) != i + 0x33) {
                goto E;
            }
            sub_022311f8(i + 0x33);
            goto F;
        }
    }

E:
    sub_022311f8(-1);
F:
    data_02253A3C[0x122] = 0;
}
