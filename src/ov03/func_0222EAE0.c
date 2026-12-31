#include "types.h"

s32 func_02006B84(void);
void func_02006B98(s32 a);
void func_02007528(void *p, s32 v, s32 n);
s32 func_0208450C(u8 *p, u32 v, s32 w);
s32 func_0222EC38(void);
extern s32 data_022524DC[];
extern s32 data_02252510[];
extern u32 data_022524F4[];
extern u32 data_022524F8[];
extern u8 data_02252544[];
extern u8 data_022525A4[];
extern u8 data_0211BA28[];
extern u8 data_0211BA30[];

s32 func_ov03_0222EAE0(u8 *a, u8 *b, s32 c, s32 d)
{
    s32 r7;
    s32 i;
    u8 *src;
    u8 *dst;

    r7 = func_02006B84();
    data_02252510[0] = d;
    data_022524F4[0] = (u32)data_02252544;
    if (a != NULL) {
        src = a;
        dst = data_02252544;
        for (i = 0; i < 6; i++) {
            *dst++ = *src++;
        }
    } else {
        func_02007528(data_02252544, 0xff, 6);
        data_022524F4[0] = (u32)data_0211BA28;
    }
    data_022524F8[0] = (u32)data_022525A4;
    if (b != NULL && c > 0 && c < 0x20) {
        src = b;
        dst = data_022525A4;
        for (i = 0; i < c; i++) {
            *dst++ = *src++;
        }
        for (; i < 0x20; i++) {
            data_022525A4[i] = 0;
        }
    } else {
        func_02007528(data_022525A4, 0xff, 0x20);
        data_022524F8[0] = (u32)data_0211BA30;
    }
    if (data_022524DC[0] == 3) {
        if (func_0208450C(data_02252544, data_022524F8[0], data_02252510[0]) == 3) {
            data_022524DC[0] = 6;
            func_02006B98(r7);
            return 1;
        }
    } else {
        if (func_0222EC38() == 1) {
            data_022524DC[0] = 6;
            func_02006B98(r7);
            return 1;
        }
    }
    func_02006B98(r7);
    return 0;
}
