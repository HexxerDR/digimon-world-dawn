#include "types.h"


typedef struct Hc5Oam { u32 w0; u16 h4; u16 h6; } Hc5Oam;

typedef struct { u8 s5; u8 s6; } Sh8628;

extern Sh8628 g_arm9_0211BD54[][4];

u32 sub_020c98b4(u8 *);

static inline u32 CountLeadingZeros(u32 x)
{
    asm { clz x, x }
    return x;
}

static inline s32 GetFitSizeLog2(s32 size)
{
    return size >= 8 ? 3 : 31 - CountLeadingZeros(size);
}

static inline void SetObjPosition(Hc5Oam *oam, s32 x, s32 y)
{
    oam->w0 = (oam->w0 & ~0x01ff00ff) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetObjShape(Hc5Oam *oam, u32 shape)
{
    oam->w0 = (oam->w0 & ~0xc000c000) | shape;
}

static inline void SetObjCharName(Hc5Oam *oam, s32 name)
{
    oam->h4 = (oam->h4 & ~0x3ff) | name;
}

static inline void SetObjColorMode(Hc5Oam *oam, s32 mode)
{
    oam->w0 = (oam->w0 & ~0x2000) | (mode << 13);
}
s32 func_arm9_020C8628(Hc5Oam *o, s32 w, s32 h, s32 bx, s32 by, s32 flag, s32 ctr, s32 shift);

s32 func_arm9_020C8628(Hc5Oam *o, s32 w, s32 h, s32 bx, s32 by, s32 flag, s32 ctr, s32 shift)
{
    s32 lw;
    s32 lh;
    s32 cw;
    s32 ch;
    u32 wfull;
    u32 hfull;
    s32 mult;
    s32 count;
    s32 nx;
    s32 ny;
    long step;
    s32 i;
    s32 j;
    s32 rx;
    s32 ry;
    s32 r;
    u32 attr;
    u32 rw;
    u32 rh;
    Sh8628 *e;

    lw = GetFitSizeLog2(w);
    lh = GetFitSizeLog2(h);
    e = &g_arm9_0211BD54[lh][lw];
    cw = e->s5;
    ch = e->s6;
    wfull = w & (-1 << cw);
    hfull = h & (-1 << ch);
    mult = flag == 0 ? 1 : 2;
    count = 0;
    attr = sub_020c98b4((u8 *)e);
    nx = (s32)w >> cw;
    ny = (s32)h >> ch;
    step = ((mult << cw) << ch) >> shift;
    for (j = 0; j < ny; j++) {
        ry = by + ((j << ch) << 3);
        for (i = 0; i < nx; i++) {
            SetObjPosition(o, bx + ((i << cw) << 3), ry);
            SetObjShape(o, attr);
            SetObjCharName(o, ctr);
            ctr += step;
            SetObjColorMode(o, flag);
            o++;
        }
    }
    count += nx * ny;
    if (wfull < w) {
        rw = w - wfull;
        rx = bx + (wfull << 3);
        r = func_arm9_020C8628(o, rw, hfull, rx, by, flag, ctr, shift);
        o += r;
        ctr += (u32)(mult * rw * hfull) >> shift;
        count += r;
    }
    if (hfull < h) {
        rh = h - hfull;
        r = func_arm9_020C8628(o, wfull, rh, bx, by + (hfull << 3), flag, ctr, shift);
        o += r;
        ctr += (u32)(mult * wfull * rh) >> shift;
        count += r;
    }
    if (wfull < w && hfull < h) {
        r = func_arm9_020C8628(o, w - wfull, h - hfull, bx + (wfull << 3), by + (hfull << 3), flag, ctr, shift);
        count += r;
    }
    return count;
}
