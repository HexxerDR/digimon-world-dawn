#include "types.h"

extern u8 g_arm9_0212A920[];
extern u8 g_arm9_0212A9A0[];

u8 *sub_0209FE30(void);
s32 sub_020a4ef8(s32, s32, s32, s32, s32);
s32 sub_020a4e54(s32, s32, s32, u8 *);
s32 sub_020048EC(u8 *, s32, void *, s32);
void sub_020075bc(u8 *, u8 *, s32);
unsigned long long sub_02006490(void);
void sub_0200748c(s32, u8 *, s32);

s32 func_arm9_020A5010(s32 a, s32 b, s32 c, s32 d, s32 *sl, s32 sb)
{
    u8 buf2[0x10];
    u8 buf[0x200];
    s32 r4;
    s32 r8;
    s32 r7;
    s32 hit;
    unsigned long long v;
    u8 *m;

    r8 = 0;
    hit = 0;
    if (sub_0209FE30()[0x15] == 0 || ((sub_0209FE30()[0x15] == 3 || sub_0209FE30()[0x1a6] != 0) && a == 6)) {
        r4 = sub_020a4ef8(a, c, d, (s32)sl, sb);
    } else {
        if (sl != 0 && sb != 0) {
            r8 = sub_020048EC(buf, 0x200, g_arm9_0212A920, sl[0]);
            r7 = 1;
            if (sb > 1) {
                do {
                    r4 = sub_020048EC(buf2, 0x10, g_arm9_0212A9A0, sl[r7]);
                    sub_020075bc(buf2, buf + r8, r4);
                    r7++;
                    r8 += r4;
                } while (r7 < sb);
            }
        }
        buf[r8] = 0;
        r4 = sub_020a4e54(*(s32 *)sub_0209FE30(), a, b, buf);
    }
    if (a == 2 || a == 6 || (u8)(a + 0xf8) <= 1) {
        m = sub_0209FE30();
        m[0x3cc] = (u8)a;
        m = sub_0209FE30();
        *(u16 *)(m + 0x3ce) = (u16)d;
        m = sub_0209FE30();
        *(s32 *)(m + 0x3d0) = c;
        m = sub_0209FE30();
        *(s32 *)(m + 0x454) = b;
        m = sub_0209FE30();
        *(s32 *)(m + 0x458) = sb;
        m = sub_0209FE30();
        v = sub_02006490();
        *(u32 *)(m + 0x45c) = (u32)v;
        *(u32 *)(m + 0x460) = (u32)(v >> 32);
        if (sl != 0 && sb != 0) {
            m = sub_0209FE30() + 0x3d4;
            sub_0200748c((s32)sl, m, sb << 2);
        }
    }
    return r4;
}
