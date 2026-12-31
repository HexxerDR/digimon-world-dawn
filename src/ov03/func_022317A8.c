#include "types.h"

extern u8 data_0225027C[];
extern u8 *data_02253A3C;
extern s32 data_0224F898[];
extern u8 data_0224F84C[];
extern u32 data_0224F878[];
extern u32 data_0224F888[];
extern u32 data_0225067C[];
extern u32 data_0224F870[];
extern u8 data_0224F848[];

s32 sub_0224bdf8(void *);
void sub_0224b6b8(void *, void *, void *);
void sub_02244d90(s32);

void func_ov03_022317A8(void)
{
    u32 buf[3];
    s32 i;

    if (sub_0224bdf8(data_0225027C) == 0) {
        return;
    }
    *(s8 *)(data_02253A3C + 0x11e) = -1;
    for (i = 0; i < 0x2f; i++) {
        sub_0224b6b8(&data_0224F898[i], data_0224F84C, buf);
        if (sub_0224bdf8(buf) != 0) {
            if (data_02253A3C[0x124] == 0) {
                sub_02244d90(9);
                return;
            }
            sub_02244d90(0);
            data_02253A3C[0x11e] = (u8)i;
            return;
        }
    }

    for (i = 0; i < 4; i++) {
        sub_0224b6b8(&data_0224F878[i], &data_0224F888[i], buf);
        if (sub_0224bdf8(buf) != 0) {
            if (i == 3 && data_02253A3C[0x123] == 0) {
                goto nine;
            }
            if (i == 2 && data_02253A3C[0x124] == 0) {
                goto nine;
            }
            goto generic;
nine:
            sub_02244d90(9);
            return;
generic:
            sub_02244d90(data_0225067C[i]);
            data_02253A3C[0x11e] = (u8)(i + 0x2f);
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        sub_0224b6b8(&data_0224F870[i], data_0224F848, buf);
        if (sub_0224bdf8(buf) != 0) {
            sub_02244d90(0);
            data_02253A3C[0x11e] = (u8)(i + 0x33);
            return;
        }
    }
}
