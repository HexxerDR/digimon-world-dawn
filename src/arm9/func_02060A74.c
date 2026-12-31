#include "types.h"

extern u16 sub_020307b4(s32);
extern s32 sub_02061ed0(s32, s32);
extern void sub_02061f90(u16, u32);
extern void sub_0206208c(s32, s32);
extern void sub_02062128(u16);
extern void *sub_02062440(void *, u16, void *);
extern void sub_0207d54c(void *, s32);
extern void sub_02061ff0(u16, s32);

extern u8 g_arm9_0217A1E0[];
extern u32 g_arm9_02176A10[];
extern u8 g_arm9_020FEDD8[];
extern u32 g_arm9_02172FD8[];
extern u8 g_arm9_020FEDDA[];
extern u32 g_arm9_021721F0[];
extern u8 g_arm9_020FEDDC[];
extern u32 g_arm9_02174DC0[];
extern u8 *g_arm9_cb_0218A86C;

s32 func_arm9_02060A74(u16 a0, s16 a1, s16 a2, u16 a3)
{
    s32 r4;
    u8 *e;
    s32 i;
    u8 *p;
    u32 v;
    u16 s;
    u8 *cb;

    a0 = sub_020307b4(a0);

    i = 0x2f;
    p = g_arm9_0217A1E0;
    for (;;) {
        if (!(*(u32 *)(p + 0x24) & 1)) {
            r4 = i;
            break;
        }
        p -= 0x130;
        i--;
        if (i < 0) {
            break;
        }
    }
    if (i == 0x30) {
        return -1;
    }

    e = (u8 *)g_arm9_02176A10 + r4 * 0x130;
    *(s16 *)(e + 0x02) = a1;
    *(s16 *)(e + 0x06) = a2;
    *(u16 *)(e + 0x1e) = a0;
    *(s32 *)(e + 0x20) = r4;
    *(u16 *)(e + 0x7a) = 7;
    *(u16 *)(e + 0x78) = 0;
    *(u32 *)(e + 0x24) |= 1;
    *(u16 *)(e + 0x8e) = 0;
    *(u32 *)(e + 0x80) = 0;
    v = sub_02061ed0(a0, a3);
    *(u16 *)(e + 0x8a) = 0;
    *(u16 *)(e + 0x88) = v;

    v = g_arm9_02172FD8[*(u16 *)(g_arm9_020FEDD8 + *(u16 *)(e + 0x1e) * 8)];
    *(u32 *)(e + 0x90) = v;
    sub_02061f90(a0, v);

    *(u32 *)(e + 0x94) = g_arm9_021721F0[*(u16 *)(g_arm9_020FEDDA + *(u16 *)(e + 0x1e) * 8)];
    *(u32 *)(e + 0x98) = *(u32 *)(e + 0x94) + 0xa;
    *(u16 *)(e + 0x2e) = *(u16 *)(*(u32 *)(e + 0x98) + 4) >> 1;
    *(u16 *)(e + 0x30) = *(u16 *)(*(u32 *)(e + 0x98) + 6) >> 1;
    *(u16 *)(e + 0x2a) = *(u16 *)(*(u32 *)(e + 0x98) + 4) >> 1;
    *(u16 *)(e + 0x2c) = *(u16 *)(*(u32 *)(e + 0x98) + 6) >> 1;

    sub_0206208c(a0, a3);

    *(u32 *)(e + 0x9c) = (u32)((u8 *)g_arm9_02174DC0 + *(u16 *)(g_arm9_020FEDDC + *(u16 *)(e + 0x1e) * 8) * 8);
    sub_02062128(a0);

    switch (*(u16 *)*(u32 *)(e + 0x94)) {
    case 0:  *(u32 *)(e + 0x7c) = 0; break;
    case 1:  *(u32 *)(e + 0x7c) = 0x40000000; break;
    case 2:  *(u32 *)(e + 0x7c) = 0x80000000; break;
    case 3:  *(u32 *)(e + 0x7c) = 0xc0000000; break;
    case 4:  *(u32 *)(e + 0x7c) = 0x4000; break;
    case 5:  *(u32 *)(e + 0x7c) = 0x40004000; break;
    case 6:  *(u32 *)(e + 0x7c) = 0x80004000; break;
    case 7:  *(u32 *)(e + 0x7c) = 0xc0004000; break;
    case 8:  *(u32 *)(e + 0x7c) = 0x8000; break;
    case 9:  *(u32 *)(e + 0x7c) = 0x40008000; break;
    case 10: *(u32 *)(e + 0x7c) = 0x80008000; break;
    case 11: *(u32 *)(e + 0x7c) = 0xc0008000; break;
    default: *(u32 *)(e + 0x7c) = 0; break;
    }

    *(u32 *)(e + 0x98) = (u32)sub_02062440((void *)*(u32 *)(e + 0x94), *(u16 *)(e + 0x7a), e + 0x78);
    *(u16 *)(e + 0x74) = *(u16 *)(*(u32 *)(e + 0x98) + 0xa);
    *(s16 *)(e + 0x76) = -1;
    *(u16 *)(e + 0x8c) = a3;

    cb = g_arm9_cb_0218A86C;
    *(u16 *)(e + 0x84) = (cb != 0) ? *(u16 *)(cb + 0x28) : 3;
    *(u16 *)(e + 0x86) = 0x40;
    *(u32 *)(e + 0xec) = 0;
    sub_0207d54c(e + 0x34, 3);

    *(u16 *)(e + 0xbe) = 0xffff;
    if (*(u16 *)(*(u32 *)(e + 0x94) + 2) != 0xffff) {

    *(s16 *)(e + 0xa6) = a1;
    *(s16 *)(e + 0xaa) = a2 + *(s16 *)(e + 0x2c);
    *(u16 *)(e + 0xbe) = *(u16 *)(*(u32 *)(e + 0x94) + 2) + 0x82 + 0x300;
    *(u16 *)(e + 0xc6) = 0;
    *(u16 *)(e + 0xc4) = 0;

    v = sub_02061ed0(*(u16 *)(e + 0xbe), 0x2f);
    *(u16 *)(e + 0xd2) = 0;
    *(u16 *)(e + 0xd0) = v;

    sub_02061f90((u16)(*(u16 *)(*(u32 *)(e + 0x94) + 2) + 0x82 + 0x300), 0);
    sub_02061ff0((u16)(*(u16 *)(*(u32 *)(e + 0x94) + 2) + 0x82 + 0x300), 0x2f);
    sub_02062128((u16)(*(u16 *)(*(u32 *)(e + 0x94) + 2) + 0x82 + 0x300));

    *(u32 *)(e + 0xd8) = g_arm9_02172FD8[*(u16 *)(g_arm9_020FEDD8 + *(u16 *)(e + 0xbe) * 8)];
    *(u32 *)(e + 0xdc) = g_arm9_021721F0[*(u16 *)(g_arm9_020FEDDA + *(u16 *)(e + 0xbe) * 8)];
    *(u32 *)(e + 0xe0) = *(u32 *)(e + 0xdc) + 0xa;
    *(u32 *)(e + 0xe4) = (u32)((u8 *)g_arm9_02174DC0 + *(u16 *)(g_arm9_020FEDDC + *(u16 *)(e + 0xbe) * 8) * 8);

    switch (*(u16 *)*(u32 *)(e + 0xdc)) {
    case 0:  *(u32 *)(e + 0xc8) = 0; break;
    case 1:  *(u32 *)(e + 0xc8) = 0x40000000; break;
    case 2:  *(u32 *)(e + 0xc8) = 0x80000000; break;
    case 3:  *(u32 *)(e + 0xc8) = 0xc0000000; break;
    case 4:  *(u32 *)(e + 0xc8) = 0x4000; break;
    case 5:  *(u32 *)(e + 0xc8) = 0x40004000; break;
    case 6:  *(u32 *)(e + 0xc8) = 0x80004000; break;
    case 7:  *(u32 *)(e + 0xc8) = 0xc0004000; break;
    case 8:  *(u32 *)(e + 0xc8) = 0x8000; break;
    case 9:  *(u32 *)(e + 0xc8) = 0x40008000; break;
    case 10: *(u32 *)(e + 0xc8) = 0x80008000; break;
    case 11: *(u32 *)(e + 0xc8) = 0xc0008000; break;
    default: *(u32 *)(e + 0xc8) = 0; break;
    }

    *(u32 *)(e + 0xe0) = (u32)sub_02062440((void *)*(u32 *)(e + 0xdc), *(u16 *)(e + 0xc6), e + 0xc4);
    *(u16 *)(e + 0xc0) = *(u16 *)(*(u32 *)(e + 0xe0) + 0xa);
    *(s16 *)(e + 0xc2) = -1;
    *(u16 *)(e + 0xd4) = 0x2f;

    cb = g_arm9_cb_0218A86C;
    *(u16 *)(e + 0xcc) = (cb != 0) ? *(u16 *)(cb + 0x28) : 3;
    *(u16 *)(e + 0xce) = *(u16 *)(e + 0x86) + 1;
    }
    return r4;
}
