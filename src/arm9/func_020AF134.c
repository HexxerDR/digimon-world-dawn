#include "types.h"

extern u8 data_0212B254[];
extern u8 g_arm9_0212B22C[];
extern u8 data_0212B274[];

void sub_02019ad4(void *, void *, s32, s32);
u32 sub_0201db5c(s32);
s32 sub_020af670(u8 *);
void sub_020af44c(u8 *);
void sub_020af5f4(u8 **, s32, s32 *);
void sub_020af598(u8 **, s32, s32 *);
void sub_020af618(u8 **, s32, s32 *);
void sub_020af564(u8 **, s32, s32, s32 *);
s32 sub_020b15e0(s32, s32, s32, s32);
void sub_020af014(u8 *);
void *sub_0209ba14(s32);

s32 func_arm9_020AF134(u8 *self, s32 a, s32 b, u32 c, s32 p5)
{
    u16 hdr;
    u16 w;
    s32 len;
    u8 *ptr;
    u8 msg[0x300];
    s32 r;

    if (*(s32 *)self != 1) {
        sub_02019ad4(data_0212B254, g_arm9_0212B22C, 0, 0x20a);
    }
    if (a == 0) {
        a = (s32)data_0212B274;
    }
    if (b == 0) {
        b = (s32)data_0212B274;
    }
    if (sub_0201db5c(a) > 0x100) {
        return 6;
    }
    if (sub_0201db5c(b) > 0x100) {
        return 6;
    }
    r = sub_020af670(self);
    if (r != 0) {
        return r;
    }
    *(u32 *)(self + 0x5c4) = c;
    sub_020af44c(self);
    len = 2;
    ptr = msg + 2;
    sub_020af5f4(&ptr, 0, &len);
    sub_020af5f4(&ptr, 1, &len);
    sub_020af5f4(&ptr, 3, &len);
    sub_020af598(&ptr, *(s32 *)(self + 0x4b8), &len);
    sub_020af618(&ptr, (s32)(self + 0xc), &len);
    sub_020af618(&ptr, (s32)(self + 0x30), &len);
    sub_020af564(&ptr, (s32)(self + 0x74), 8, &len);
    sub_020af618(&ptr, b, &len);
    sub_020af618(&ptr, a, &len);
    sub_020af598(&ptr, ((c << 24) & 0xff000000) | (((c << 8) & 0xff0000) | (((c >> 24) & 0xff) | ((c >> 8) & 0xff00))), &len);
    if ((*(u32 *)(self + 0x5c4) & 8) != 0) {
        sub_020af598(&ptr, *(s32 *)(self + 0x4a4), &len);
    }
    if ((*(u32 *)(self + 0x5c4) & 0x80) != 0) {
        sub_020af598(&ptr, p5, &len);
    }
    w = (u16)len;
    hdr = (u16)(((w >> 8) & 0xff) | ((w << 8) & 0xff00));
    __memcpy(msg, &hdr, 2);
    r = sub_020b15e0(*(s32 *)(self + 0x4b0), (s32)msg, len, 0);
    if (r <= 0) {
        sub_020af014(self);
        return 3;
    }
    *(s32 *)self = 3;
    *(s32 *)(self + 0x5c8) = 0;
    if (*(s32 *)(self + 0x7c) == 0) {
        *(s32 *)(self + 0x7c) = (s32)sub_0209ba14(0x1000);
        if (*(s32 *)(self + 0x7c) == 0) {
            return 5;
        }
        *(s32 *)(self + 0x80) = 0;
    }
    return 0;
}





