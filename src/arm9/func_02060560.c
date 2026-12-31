#include "types.h"

typedef struct Ent {
    u8 pad00[2];
    s16 w02;
    u8 pad04[2];
    s16 w06;
    u8 pad08[0x16];
    u16 w1e;
    u32 idx;
    u32 flags;
    u8 pad28[2];
    s16 s2a;
    s16 s2c;
    s16 s2e;
    s16 s30;
    u8 pad32[2];
    u8 cfg[0x40];
    u16 w74;
    s16 s76;
    u16 w78;
    u16 w7a;
    u32 w7c;
    u32 w80;
    u16 w84;
    u16 w86;
    u16 w88;
    u16 w8a;
    u16 w8c;
    u16 w8e;
    u32 w90;
    u16 *p94;
    u16 *p98;
    u8 *p9c;
    u8 pad_a0[6];
    s16 wa6;
    u8 pad_a8[2];
    s16 waa;
    u8 pad_ac[0x12];
    u16 wbe;
    u16 wc0;
    s16 sc2;
    u16 wc4;
    u16 wc6;
    u32 wc8;
    u16 wcc;
    u16 wce;
    u16 wd0;
    u16 wd2;
    u16 wd4;
    u8 pad_d6[2];
    u32 wd8;
    u16 *pdc;
    u16 *pe0;
    u8 *pe4;
    u8 pad_e8[4];
    u32 wec;
    u8 pad_f0[0x3e];
} Ent;

extern u8 g_arm9_0217DAE0[];
extern u8 g_arm9_0217A310[];
extern u8 g_arm9_020FEDD8[];
extern u32 g_arm9_02172FD8[];
extern u8 g_arm9_020FEDDA[];
extern u32 g_arm9_021721F0[];
extern u8 g_arm9_020FEDDC[];
extern u8 g_arm9_02174DC0[];
extern u32 g_arm9_0218A868[];

u16 sub_020307b4(s32);
u16 sub_02061e10(s32, s32);
void sub_02061f90(s32, u32);
void sub_02061ff0(s32, s32);
void sub_02062128(s32);
void *sub_02062440(s32, u16, u8 *);
void sub_0207d54c(u8 *, s32);

s32 func_arm9_02060560(u16 a0, s16 a1, s16 a2, u16 a3)
{
    s32 i;
    Ent *p;
    s32 slot;
    Ent *e;
    u32 g;

    a0 = sub_020307b4(a0);
    p = (Ent *)g_arm9_0217DAE0;
    i = 0x2f;
    for (;;) {
        if ((p->flags & 1) == 0) {
            slot = i;
            break;
        }
        p--;
        i--;
        if (i < 0) {
            break;
        }
    }
    if (i == 0x30) {
        return -1;
    }

    e = ((Ent *)g_arm9_0217A310) + slot;
    e->w02 = a1;
    e->w06 = a2;
    e->w1e = a0;
    e->idx = slot;
    e->w7a = 7;
    e->w78 = 0;
    e->flags |= 1;
    g = sub_02061e10(a0, a3);
    e->w8a = 0;
    e->w88 = g;
    e->w8e = 0;
    e->w80 = 0;
    e->wec = 0;
    sub_02061f90(a0, 0);
    sub_02061ff0(a0, a3);
    sub_02062128(a0);

    e->w90 = g_arm9_02172FD8[*(u16 *)&g_arm9_020FEDD8[e->w1e * 8]];
    e->p94 = (u16 *)g_arm9_021721F0[*(u16 *)&g_arm9_020FEDDA[e->w1e * 8]];
    e->p98 = (u16 *)((u8 *)e->p94 + 0xa);
    e->p9c = g_arm9_02174DC0 + *(u16 *)&g_arm9_020FEDDC[e->w1e * 8] * 8;

    e->s2e = e->p98[2] >> 1;
    e->s30 = e->p98[3] >> 1;
    e->s2a = e->p98[2] >> 1;
    e->s2c = e->p98[3] >> 1;

    switch (e->p94[0]) {
    case 0:
        e->w7c = 0;
        break;
    case 1:
        e->w7c = 0x40000000;
        break;
    case 2:
        e->w7c = 0x80000000;
        break;
    case 3:
        e->w7c = 0xC0000000;
        break;
    case 4:
        e->w7c = 0x4000;
        break;
    case 5:
        e->w7c = 0x40004000;
        break;
    case 6:
        e->w7c = 0x80004000;
        break;
    case 7:
        e->w7c = 0xC0004000;
        break;
    case 8:
        e->w7c = 0x8000;
        break;
    case 9:
        e->w7c = 0x40008000;
        break;
    case 10:
        e->w7c = 0x80008000;
        break;
    case 11:
        e->w7c = 0xC0008000;
        break;
    default:
        e->w7c = 0;
        break;
    }

    e->p98 = (u16 *)sub_02062440((s32)e->p94, e->w7a, (u8 *)&e->w78);
    e->w74 = e->p98[5];
    e->s76 = -1;
    g = g_arm9_0218A868[0];
    e->w8c = a3;
    e->w84 = g != 0 ? *(u16 *)(g + 0x28) : 3;
    e->w86 = 0x40;
    sub_0207d54c(e->cfg, 3);
    e->wbe = 0xffff;

    if (e->p94[1] != 0xffff) {
        e->wa6 = a1;
        e->waa = a2 + e->s2c;
        e->wbe = e->p94[1] + 0x382;
        e->wc6 = 0;
        e->wc4 = 0;
        g = sub_02061e10(e->wbe, 0x2f);
        e->wd2 = 0;
        e->wd0 = g;
        sub_02061f90((u16)(e->p94[1] + 0x382), 0);
        sub_02061ff0((u16)(e->p94[1] + 0x382), 0x2f);
        sub_02062128((u16)(e->p94[1] + 0x382));

        e->wd8 = g_arm9_02172FD8[*(u16 *)&g_arm9_020FEDD8[e->wbe * 8]];
        e->pdc = (u16 *)g_arm9_021721F0[*(u16 *)&g_arm9_020FEDDA[e->wbe * 8]];
        e->pe0 = (u16 *)((u8 *)e->pdc + 0xa);
        e->pe4 = g_arm9_02174DC0 + *(u16 *)&g_arm9_020FEDDC[e->wbe * 8] * 8;

        switch (e->pdc[0]) {
        case 0:
            e->wc8 = 0;
            break;
        case 1:
            e->wc8 = 0x40000000;
            break;
        case 2:
            e->wc8 = 0x80000000;
            break;
        case 3:
            e->wc8 = 0xC0000000;
            break;
        case 4:
            e->wc8 = 0x4000;
            break;
        case 5:
            e->wc8 = 0x40004000;
            break;
        case 6:
            e->wc8 = 0x80004000;
            break;
        case 7:
            e->wc8 = 0xC0004000;
            break;
        case 8:
            e->wc8 = 0x8000;
            break;
        case 9:
            e->wc8 = 0x40008000;
            break;
        case 10:
            e->wc8 = 0x80008000;
            break;
        case 11:
            e->wc8 = 0xC0008000;
            break;
        default:
            e->wc8 = 0;
            break;
        }

        e->pe0 = (u16 *)sub_02062440((s32)e->pdc, e->wc6, (u8 *)&e->wc4);
        e->wc0 = e->pe0[5];
        e->sc2 = -1;
        e->wd4 = 0x2f;
        g = g_arm9_0218A868[0];
        e->wcc = g != 0 ? *(u16 *)(g + 0x28) : 3;
        e->wce = e->w86 + 1;
    }
    return slot;
}
