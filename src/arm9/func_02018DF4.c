#include "types.h"
#include "nitro_hwreg.h"

typedef struct { u8 b[0x40]; } Blk40;

typedef struct { u16 h0; u8 b2[4]; u16 h6; u32 w8; } CInfo;

extern s32 sub_02003a3c(s32);
extern void sub_02018a58(u16, void *);
extern void sub_02018b0c(void *);
extern void sub_02005cac(void *, s32);
extern void sub_020072c0(s32, s32, void *, s32);
extern void sub_02018ad8(void *);
extern void sub_02018a30(u16, void *);
extern s32 sub_02018b54(void);
extern void sub_0200748c(s32, s32, s32);
extern void sub_02005c78(void);
extern void sub_020189cc(u32);
extern void func_arm9_0200043C(s32);
extern s32 g_arm9_02133E3C;
extern u16 g_arm9_02133E38[];
extern u8 g_arm9_02133E60[];
extern u8 g_arm9_02133E64[];

void func_arm9_02018DF4(void)
{
    u32 a[2];
    u32 b[3];
    s32 save;
    s32 ie;
    u32 ime;
    s32 one;
    u8 *p;

    if (g_arm9_02133E3C != 0) {
        return;
    }
    g_arm9_02133E3C = 1;
    if ((reg_OS_PAUSE & 1) == 0) {
        return;
    }
    save = sub_02003a3c(0x40000);
    ime = reg_OS_IME;
    reg_OS_IME = 1;
    sub_02018a58(g_arm9_02133E38[1], a);
    ie = (s32)(reg_MI_EXMEMCNT & 0x8000) >> 15;
    sub_02018b0c(b);
    reg_MI_EXMEMCNT = reg_MI_EXMEMCNT & ~0x8000;
    sub_02005cac(&((Blk40 *)g_arm9_02133E60)[2], 0x40);
    sub_020072c0(1, 0x8000080, &((Blk40 *)g_arm9_02133E60)[2], 0x40);
    reg_MI_EXMEMCNT = (reg_MI_EXMEMCNT & ~0x8000) | (ie << 15);
    sub_02018ad8(b);
    sub_02018a30(g_arm9_02133E38[1], a);
    if (*(u8 *)0x027FFF9B != 0 || *(u8 *)0x027FFF9A == 0) {
        s32 i;
        u8 *s = g_arm9_02133E60;
        CInfo *ci = (CInfo *)0x027FFC30;
        ci->h0 = *(u16 *)(s + 0xbe);
        for (i = 0; i < 3; i++) {
            *(u8 *)(0x027FFC32 + i) = (s + i)[0xb5];
        }
        ci->h6 = *(u16 *)(s + 0xb0);
        ci->w8 = *(u32 *)(s + 0xac);
        *(u8 *)0x027FFF9B = (sub_02018b54() != 0);
        *(u8 *)0x027FFF9A = 1;
    }
    sub_0200748c(0xffff0020, (s32)g_arm9_02133E64, 0x9c);
    sub_02005c78();
    sub_020189cc((((u32)g_arm9_02133E60 - 0x02000000) >> 5 << 6) | 1);
    one = 1;
    while (g_arm9_02133E38[0] != 1) {
        func_arm9_0200043C(one);
    }
    p = (u8 *)(u32)reg_OS_IME;
    reg_OS_IME = ime;
    sub_02003a3c(save);
}





