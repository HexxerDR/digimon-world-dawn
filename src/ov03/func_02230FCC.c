#include "types.h"

extern u8 *data_02253A3C;
extern u32 data_02250664[];
extern u8 data_0224F868[];
extern u8 data_0224F83C[];

s32 sub_0224bef4(s32);
void sub_02230658(s32);
s32 sub_0224bf18(s32);
s32 sub_0224bed0(s32);
void sub_02244d90(s32);
void sub_02230c94(s32);
void sub_02231488(void);
void sub_02231450(void);

void func_ov03_02230FCC(void)
{
    s32 r4;

    if (sub_0224bef4(0x20)) {
        sub_02230658(0);
    }
    if (sub_0224bef4(0x40)) {
        sub_02230658(1);
    }
    if (sub_0224bef4(0x10)) {
        sub_02230658(2);
    }
    if (sub_0224bef4(0x80)) {
        sub_02230658(3);
    }
    if (sub_0224bf18(1) == 0) {
        goto L148;
    }

    r4 = (s8)data_02253A3C[0x121];
    if (r4 >= 0x2f) {
        goto SWITCH;
    }
    if (data_02253A3C[0x124] == 0) {
        sub_02244d90(9);
        return;
    }
    data_02253A3C[0x11c] = ((u8 *)data_02250664[data_02253A3C[0x11d]])[r4];
    if (data_02253A3C[0x11d] != 1) {
        return;
    }
    sub_02230c94(0);
    return;

SWITCH:
    if (r4 - 0x2f >= 4) {
        goto L138;
    }
    switch (r4 - 0x2f) {
    case 0:
        sub_02231488();
        return;
    case 1:
        sub_02231450();
        return;
    case 2:
        if (data_02253A3C[0x124] != 0) {
            goto L108;
        }
        sub_02244d90(9);
        return;
    case 3:
        if (data_02253A3C[0x123] != 0) {
            goto L108;
        }
        sub_02244d90(9);
        return;
    }

L108:
    if (data_02253A3C[0x11d] == 1) {
        sub_02230c94(0);
    }
    data_02253A3C[0x11c] = data_0224F868[r4 - 0x2f];
    return;

L138:
    data_02253A3C[0x11c] = data_0224F83C[r4 - 0x33];

L148:
    if (sub_0224bef4(2) == 0) {
        goto L1A0;
    }
    if (data_02253A3C[0x123] != 0) {
        goto L194;
    }
    if (data_02253A3C[0x125] != 0) {
        return;
    }
    sub_02244d90(9);
    data_02253A3C[0x125] = 1;
    return;

L194:
    data_02253A3C[0x11c] = 0x80;
    goto L1BC;

L1A0:
    if (sub_0224bed0(2) != 0) {
        data_02253A3C[0x125] = 0;
    }

L1BC:
    if (sub_0224bf18(0x400) != 0) {
        sub_02231488();
    }
    if (sub_0224bf18(0x800) == 0) {
        return;
    }
    sub_02231450();
}
