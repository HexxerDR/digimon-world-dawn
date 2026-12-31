#include "types.h"

extern u8 g_arm9_020A0564[];
extern u8 g_arm9_020A0560[];
extern u8 g_arm9_020A055C[];
extern u8 g_arm9_020A04B4[];
extern u8 g_arm9_020A04AC[];
extern u8 g_arm9_020A04A0[];
extern u8 g_arm9_020A0478[];
extern u8 g_arm9_020A03C4[];
extern u8 g_arm9_020A02B0[];

u8 *sub_0209FE30(void);
s32 sub_020bedf8(s32);
s32 sub_020bee10(s32);
s32 sub_020abc30(u8 *, s32, s32, s32, s32, s32, s32, void *, void *, void *, void *, void *, void *, s32);
s32 sub_020a0f4c(s32);
void sub_020abbe8(s32, void *);
void sub_020abc18(s32, void *);
void sub_020abc00(s32, void *);
void sub_020ab988(s32);

s32 func_arm9_020A7B58(s32 a)
{
    s32 i;
    s32 r;
    s32 r7;
    s32 r8;
    u8 *sb;
    u8 *b;
    u8 *c;

    if (*(s32 *)(sub_0209FE30() + 0x10) != 0) {
        return 0;
    }
    *(s32 *)(sub_0209FE30() + 0x200) = a;
    for (i = 0; i < 5; i++) {
        sb = sub_0209FE30();
        r8 = sub_020bedf8(*(s32 *)(*(u8 **)(sub_0209FE30() + 4)));
        r7 = sub_020bee10(*(s32 *)(*(u8 **)(sub_0209FE30() + 4)));
        b = sub_0209FE30();
        c = sub_0209FE30();
        r = sub_020abc30(sb + 0x10, r8, r7, *(s32 *)(b + 0x2f4), *(s32 *)(c + 0x2f8), 1, 1,
                         g_arm9_020A0564, g_arm9_020A0560, g_arm9_020A055C, g_arm9_020A04B4,
                         g_arm9_020A04AC, g_arm9_020A04A0, 0);
        if (r == 0) {
            break;
        }
        if (r == 3) {
            if (i != 4) {
                continue;
            }
        }
        sub_020a0f4c(r);
        return r;
    }
    *(s32 *)(sub_0209FE30() + 0x1c) = 0;
    *(u16 *)(sub_0209FE30() + 0x1a) = 0;
    sub_020abbe8(*(s32 *)(sub_0209FE30() + 0x10), g_arm9_020A0478);
    sub_020abc18(*(s32 *)(sub_0209FE30() + 0x10), g_arm9_020A03C4);
    sub_020abc00(*(s32 *)(sub_0209FE30() + 0x10), g_arm9_020A02B0);
    sub_020ab988(*(s32 *)(sub_0209FE30() + 0x10));
    return r;
}
