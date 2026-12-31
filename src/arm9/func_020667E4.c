#include "types.h"
#include "arm9_d.h"

typedef union {
    s32 w;
    struct {
        s16 lo;
        s16 hi;
    } h;
} Fx020667E4;

extern u8 *func_arm9_02062338(s32);
extern float sub_020287b0(float);
extern void func_arm9_02061AA8(s32, s32);
extern u8 g_arm9_0218A4A0[];

void func_arm9_020667E4(s32 a, s32 sc)
{
    s16 y0;
    s16 y;
    Fx020667E4 A;
    Fx020667E4 B;
    u8 *p;
    s16 x0;
    s16 x;
    s16 n;

    p = func_arm9_02062338(a);
    if (sc != -1) {
        x = *(s16 *)(p + 2);
        x0 = *(s16 *)(g_arm9_0218A4A0 + 0x1a);
        y = *(s16 *)(p + 6);
        y0 = *(s16 *)(g_arm9_0218A4A0 + 0x26);
        A.h.hi = x - x0 - 0x80;
        B.h.hi = y - y0 - 0x60;
        n = (s16)sub_020287b0(((float)x - (float)x0) * ((float)x - (float)x0) +
                              ((float)y - (float)y0) * ((float)y - (float)y0));
        if (n == 0) {
            n = 1;
        }
        *(s32 *)(g_arm9_0218A4A0 + 0x44) = sc * (A.w / n);
        *(s32 *)(g_arm9_0218A4A0 + 0x48) = sc * (B.w / n);
        *(s32 *)(g_arm9_0218A4A0 + 0x3c) = A.w;
        *(s32 *)(g_arm9_0218A4A0 + 0x40) = B.w;
        *(u16 *)(g_arm9_0218A4A0 + 0x4c) = 0;
        *(u16 *)(g_arm9_0218A4A0 + 0x4e) = 0;
        if (A.h.hi > 0) {
            *(s16 *)(g_arm9_0218A4A0 + 0x4c) = -1;
        } else if (A.h.hi < 0) {
            *(u16 *)(g_arm9_0218A4A0 + 0x4c) = 1;
        }
        if (B.h.hi > 0) {
            *(s16 *)(g_arm9_0218A4A0 + 0x4e) = -1;
        } else if (B.h.hi < 0) {
            *(u16 *)(g_arm9_0218A4A0 + 0x4e) = 1;
        }
    } else {
        *(s32 *)(g_arm9_0218A4A0 + 0x3c) = 0;
        *(s32 *)(g_arm9_0218A4A0 + 0x40) = 0;
        *(s32 *)(g_arm9_0218A4A0 + 0x44) = 0;
        *(s32 *)(g_arm9_0218A4A0 + 0x48) = 0;
        *(u16 *)(g_arm9_0218A4A0 + 0x4c) = 0;
        *(u16 *)(g_arm9_0218A4A0 + 0x4e) = 0;
    }
    func_arm9_02061AA8(a, 2);
}
