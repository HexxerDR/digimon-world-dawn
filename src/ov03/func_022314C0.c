#include "types.h"

extern u8 *data_02253A3C;
extern u8 data_0225027C[];
extern u32 data_0224F898[];
extern u8 data_0224F84C[];
extern u32 data_02250664[];
extern u32 data_0224F880[];
extern u32 data_0224F890[];
extern u8 data_0224F868[];
extern u32 data_0224F870[];
extern u8 data_0224F848[];
extern u8 data_0224F83C[];
extern u32 data_0224F878[];
extern u32 data_0224F888[];
extern u32 data_0224F87C[];
extern u32 data_0224F88C[];

s32 sub_0224bd20(void *);
void sub_0224b6b8(void *, void *, void *);
void sub_02230c94(s32);
void sub_02230adc(void);
void sub_02231488(void);
void sub_02231450(void);

void func_ov03_022314C0(void)
{
    u32 buf[3];
    u32 *q;
    u32 *p;
    s32 i;
    s32 j;
    s32 k;

    data_02253A3C[0x11c] = 0;
    if (sub_0224bd20(data_0225027C) == 0) {
        return;
    }
    for (i = 0; i < 0x2f; i++) {
        sub_0224b6b8(&data_0224F898[i], data_0224F84C, buf);
        if (sub_0224bd20(buf) != 0) {
            if (*(s8 *)(data_02253A3C + 0x11e) != i) {
                return;
            }
            data_02253A3C[0x11c] = ((u8 *)data_02250664[data_02253A3C[0x11d]])[i];
            if (data_02253A3C[0x11d] == 1) {
                sub_02230c94(0);
            }
            data_02253A3C[0x121] = (u8)i;
            sub_02230adc();
            return;
        }
    }

    q = data_0224F890;
    p = data_0224F880;
    for (j = 2; j < 4; j++) {
        sub_0224b6b8(p, q, buf);
        if (sub_0224bd20(buf) != 0) {
            if (*(s8 *)(data_02253A3C + 0x11e) != j + 0x2f) {
                return;
            }
            data_02253A3C[0x11c] = data_0224F868[j];
            if (data_02253A3C[0x11d] == 1) {
                sub_02230c94(0);
            }
            data_02253A3C[0x121] = (u8)(j + 0x2f);
            sub_02230adc();
            return;
        }
        q++;
        p++;
    }

    for (k = 0; k < 2; k++) {
        sub_0224b6b8(&data_0224F870[k], data_0224F848, buf);
        if (sub_0224bd20(buf) != 0) {
            if (*(s8 *)(data_02253A3C + 0x11e) != k + 0x33) {
                return;
            }
            data_02253A3C[0x11c] = data_0224F83C[k];
            data_02253A3C[0x121] = (u8)(k + 0x33);
            sub_02230adc();
            return;
        }
    }

    sub_0224b6b8(data_0224F878, data_0224F888, buf);
    if (sub_0224bd20(buf) != 0) {
        if (*(s8 *)(data_02253A3C + 0x11e) != 0x2f) {
            return;
        }
        sub_02231488();
        data_02253A3C[0x121] = 0x2f;
        sub_02230adc();
        return;
    }
    sub_0224b6b8(data_0224F87C, data_0224F88C, buf);
    if (sub_0224bd20(buf) == 0) {
        return;
    }
    if (*(s8 *)(data_02253A3C + 0x11e) != 0x30) {
        return;
    }
    sub_02231450();
    data_02253A3C[0x121] = 0x30;
    sub_02230adc();
}
