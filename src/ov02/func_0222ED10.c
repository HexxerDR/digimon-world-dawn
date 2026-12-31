#include "types.h"
#include "ov02_a.h"

/* 0x0222ED10: build "a/b" as two up-to-4-digit numbers (leading zeros blanked as tile 0) and show it */
void func_ov02_0222ED10(void *obj, u16 a, u16 b) {
    u16 buf[10];
    s32 i;
    u16 div;
    u16 val;
    u16 div2;
    u16 val2;

    val = a;
    div = 1000;
    for (i = 0; i < 4; i++) {
        if (val / div > 0) {
            break;
        }
        val = (u32)val % div;
        div = div / 10;
        buf[i] = 0;
    }
    if (i == 4) {
        i = 3;
    }
    func_0203D86C(a, 4 - i, &buf[i], 0);
    buf[4] = 0xB;
    val2 = b;
    div2 = 1000;
    for (i = 0; i < 4; i++) {
        if (val2 / div2 > 0) {
            break;
        }
        val2 = (u32)val2 % div2;
        div2 = div2 / 10;
        buf[5 + i] = 0;
    }
    if (i == 4) {
        i = 3;
    }
    func_0203D86C(b, 4 - i, &buf[5 + i], 0);
    func_02052E94(obj, buf);
}
