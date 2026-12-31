#include "types.h"

extern u8 data_0225027C[];
extern u32 data_0224FB7C[];
extern u8 data_0224FB14[];
extern u32 data_0224FB44[];
extern u8 data_0224FB1C[];
extern u32 data_0224FB4C[];
extern u8 data_0224FB20[];
extern u8 *data_02253A40;

s32 sub_0224be64(void *);
void sub_0224b6b8(void *, void *, void *);
void sub_02232b04(s32);
void sub_02244d90(s32);

void func_ov03_02232B50(void)
{
    u32 buf[3];
    s32 i;

    if (sub_0224be64(data_0225027C) == 0) {
        goto E;
    }
    for (i = 0; i < 10; i++) {
        sub_0224b6b8(&data_0224FB7C[i], data_0224FB14, buf);
        if (sub_0224be64(buf) != 0) {
            if (*(s8 *)(data_02253A40 + 0x61) != i) {
                goto E;
            }
            sub_02232b04(i);
            goto F;
        }
    }
    for (i = 0; i < 2; i++) {
        sub_0224b6b8(&data_0224FB44[i], data_0224FB1C, buf);
        if (sub_0224be64(buf) != 0) {
            if (*(s8 *)(data_02253A40 + 0x61) != i + 0xa) {
                goto E;
            }
            sub_02232b04(i + 0xa);
            if (i != 0) {
                goto F;
            }
            data_02253A40[0x65]++;
            if (data_02253A40[0x65] < 0x28) {
                return;
            }
            if (data_02253A40[0x66] == 0) {
                sub_02244d90(9);
                *(s8 *)(data_02253A40 + 0x61) = -1;
                return;
            }
            data_02253A40[0x60] = 0x10;
            data_02253A40[0x65] -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        sub_0224b6b8(&data_0224FB4C[i], data_0224FB20, buf);
        if (sub_0224be64(buf) != 0) {
            if (*(s8 *)(data_02253A40 + 0x61) != i + 0xc) {
                goto E;
            }
            sub_02232b04(i + 0xc);
            goto F;
        }
    }

E:
    sub_02232b04(-1);
F:
    data_02253A40[0x65] = 0;
}
