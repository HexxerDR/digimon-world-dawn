#include "types.h"

extern u8 g_arm9_02006C00[];
extern u8 g_arm9_02080B78[];
extern u8 g_arm9_02080828[];
extern u16 g_arm9_0214C324;
extern u16 g_arm9_027FFFA8;

void sub_02080548(void);
u8 *sub_02082320(char *, s32);
void sub_020dd26c(s32);
void sub_02049b14(void);
void sub_0204bbe8(void);
void sub_0203e12c(void);
void sub_0202a5b0(void);
void sub_0207d87c(void);
void sub_020498a0(void);
void sub_0202a56c(void);
void sub_020cf2e0(void);
void sub_0203e5e0(s32, s32);
void sub_02049a58(void);
void sub_020821c0(void);
u32 sub_02080aac(void);
void sub_02049a88(void);
void sub_0200d6b4(s32, s32, s32);
void sub_020ee444(void);

void func_arm9_02000C34(void)
{
    u16 *cfg;
    u32 f;

    sub_02080548();
    sub_02082320((char *)g_arm9_02006C00, 0xf006);
    sub_020dd26c(0x10);
    sub_02082320((char *)g_arm9_02080B78, 0xf009);
    sub_02082320((char *)g_arm9_02080828, 0xf009);
    sub_02049b14();
    sub_0204bbe8();
    sub_0203e12c();
    sub_0202a5b0();
    sub_0207d87c();
    sub_020498a0();
    sub_0202a56c();
    sub_020cf2e0();
    sub_0203e5e0(0, 1);
    sub_02049a58();

    cfg = (u16 *)0x027FFFA8;

    for (;;) {
        sub_020821c0();
        if (sub_02080aac() == 0x30c) {
            f = g_arm9_0214C324;
            if ((f & 2) && (f & 0x100)) {
                sub_02049a88();
            }
        }
        f = g_arm9_0214C324;
        if (!(f & 0x80) && !(f & 8) && (s32)((s32)(*cfg & 0x8000) >> 15)) {
            g_arm9_0214C324 = f | 0x10;
            if (g_arm9_0214C324 & 4) {
                sub_0200d6b4(0xc, 0, 0);
            } else {
                sub_020ee444();
            }
        }
    }
}
