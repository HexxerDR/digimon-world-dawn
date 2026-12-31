#include "types.h"
#include "arm9_ca.h"

extern s32 sub_020cc230(s32, s32);
extern void sub_02030480(s32, u16 *);
extern void sub_0203d840(u16 *, u16 *);
extern void sub_02033d74(void);

void func_arm9_0202E7AC(void)
{
    u16 buf[10];
    s32 h;
    u8 *o;
    s32 i;

    for (i = 0; i < 0x28; i++) {
        o = (u8 *)sub_02032B4C(i);

        if (*(s32 *)o == 0 || *(s32 *)(o + 4) == 0x9c) {
            continue;
        }
        h = sub_020cc230(*(s32 *)(o + 4), 2);
        sub_0203d840((u16 *)(o + 8), buf);
        sub_02030d44(h, o);
        *(u16 *)(o + 0x56) = 0xffff;
        *(u16 *)(o + 0x58) = 0xffff;
        *(u16 *)(o + 0x5a) = 0xffff;
        *(s32 *)(o + 0x9c) = sub_02055848(*(s32 *)o, *(s16 *)(o + 0x76));
        sub_02030480(*(s32 *)o, buf);
        sub_020330b8(h);
        sub_02034194(o);
        sub_02033d74();
    }
}
