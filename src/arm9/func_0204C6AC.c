#include "types.h"
#include "arm9_bb.h"

extern u8 g_arm9_02153D20[];
extern u8 g_arm9_0215A920[];
extern u16 g_arm9_0214D1C0[];
extern u16 g_arm9_0214E3C0[];
extern u8 g_arm9_0214D3C0[];
extern u8 g_arm9_0214E5C0[];
extern u16 g_arm9_02153DE0[];
extern u16 g_arm9_02154FE0[];
extern u8 g_arm9_02153FE0[];
extern u8 g_arm9_021551E0[];

extern void sub_02005ce4(u16 *, u32);
extern void sub_02003758(void *, s32, s32);
extern void sub_02003688(void *, s32, s32);
extern s32 sub_020011a8(void);
extern void sub_02002d18(void);
extern void sub_02002c98(void *, s32, s32);
extern void sub_02002c34(void);
extern s32 sub_02001198(void);
extern void sub_02002bc4(void);
extern void sub_02002b50(void *, s32, s32);
extern void sub_02002af8(void);
extern void sub_020036f0(void *, s32, s32);
extern void sub_02003620(void *, s32, s32);
extern s32 sub_02001188(void);
extern void sub_02002ad4(void);
extern void sub_02002a60(void *, s32, s32);
extern void sub_02002a14(void);
extern s32 sub_02001178(void);
extern void sub_020029f0(void);
extern void sub_0200297c(void *, s32, s32);
extern void sub_02002930(void);

void func_arm9_0204C6AC(void)
{
    if ((*(u16 *)(g_arm9_02153D20 + 0xa0) & 4) == 0) {
        if ((*(u16 *)(g_arm9_02153D20 + 0xa0) & 1) != 0) {
            sub_02005ce4(g_arm9_0214D1C0, 0x200);
            sub_02003758(g_arm9_0214D1C0, 0, 0x200);
            sub_02005ce4(g_arm9_0214E3C0, 0x200);
            sub_02003688(g_arm9_0214E3C0, 0, 0x200);
        }
        if ((*(u16 *)(g_arm9_02153D20 + 0xa0) & 2) != 0) {
            if (sub_020011a8() != 0) {
                sub_02002d18();
                sub_02002c98(g_arm9_0214D3C0, 0, 0x1000);
                sub_02002c98(g_arm9_0214D3C0, 0x2000, 0x1000);
                sub_02002c98(g_arm9_0214D3C0, 0x4000, 0x1000);
                sub_02002c98(g_arm9_0214D3C0, 0x6000, 0x1000);
                sub_02002c34();
            }
            if (sub_02001198() != 0) {
                sub_02002bc4();
                sub_02002b50(g_arm9_0214E5C0, 0, 0x1000);
                sub_02002af8();
            }
        }
        *(u16 *)(g_arm9_02153D20 + 0xa0) = *(u16 *)(g_arm9_02153D20 + 0xa0) & ~3;
    }
    if ((*(u16 *)(g_arm9_0215A920 + 0xc0) & 4) != 0) return;
    if ((*(u16 *)(g_arm9_0215A920 + 0xc0) & 1) != 0) {
        sub_02005ce4(g_arm9_02153DE0, 0x200);
        sub_020036f0(g_arm9_02153DE0, 0, 0x200);
        sub_02005ce4(g_arm9_02154FE0, 0x200);
        sub_02003620(g_arm9_02154FE0, 0, 0x200);
    }
    if ((*(u16 *)(g_arm9_0215A920 + 0xc0) & 2) != 0) {
        if (sub_02001188() != 0) {
            sub_02002ad4();
            sub_02002a60(g_arm9_02153FE0, 0, 0x1000);
            sub_02002a60(g_arm9_02153FE0, 0x2000, 0x1000);
            sub_02002a60(g_arm9_02153FE0, 0x4000, 0x1000);
            sub_02002a60(g_arm9_02153FE0, 0x6000, 0x1000);
            sub_02002a14();
        }
        if (sub_02001178() != 0) {
            sub_020029f0();
            sub_0200297c(g_arm9_021551E0, 0, 0x1000);
            sub_02002930();
        }
    }
    *(u16 *)(g_arm9_0215A920 + 0xc0) = *(u16 *)(g_arm9_0215A920 + 0xc0) & ~3;
}
