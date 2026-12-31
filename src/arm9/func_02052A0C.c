#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u32 w0;
    u8 pad4[8];
    u16 hC;
    u8 padE[2];
    u16 h10;
    s16 h12;
    u8 pad14[2];
    s16 h16;
    s16 h18;
} Obj02052A0C;

typedef struct { u8 pad0[6]; u16 h6; } P18_02052A0C;

typedef struct {
    u8 pad0[0x18];
    P18_02052A0C *p18;
} Src02052A0C;

extern u16 g_arm9_021699EC;
extern Src02052A0C *sub_0204f324(s32);
extern Src02052A0C *sub_0204f2c8(s32);
extern s32 sub_0203dab8(u16 *);
extern s32 sub_0203db04(u16 *, Obj02052A0C *);
extern void sub_02052174(Obj02052A0C *, s32);
extern s32 sub_02051c64(Obj02052A0C *);

static inline void calc02052A0C(Obj02052A0C *o, u16 *s)
{
    s32 n;
    if ((o->w0 & 4) != 0) {
        if ((o->w0 & 2) != 0) {
            n = sub_0203dab8(s);
            o->h16 = (o->h12 * 8 - n * o->h10) / 2;
        } else {
            n = sub_0203db04(s, o);
            o->h16 = (o->h12 * 8 - n) / 2;
        }
    }
    if ((o->w0 & 8) != 0) {
        if ((o->w0 & 2) != 0) {
            n = sub_0203dab8(s);
            o->h16 = o->h12 * 8 - n * o->h10;
        } else {
            n = sub_0203db04(s, o);
            o->h16 = o->h12 * 8 - n;
        }
        if (o->h16 < 0) {
            o->h16 = 0;
        }
    }
}

u16 func_arm9_02052A0C(Obj02052A0C *o, u16 *str, u16 idx, s32 limit)
{
    Src02052A0C *src;
    u16 *g;
    s32 go;
    s32 cnt;
    P18_02052A0C *q;

    if ((o->w0 & 1) != 0) {
        src = sub_0204f324(o->hC);
    } else {
        src = sub_0204f2c8(o->hC);
    }
    go = 1;
    idx = idx & 0xfff;
    q = src->p18;
    g = &g_arm9_021699EC;
    cnt = 0;
    calc02052A0C(o, str + idx);
    do {
        switch (str[idx]) {
        case 0xffff:
            idx = 0;
            go = 0;
            break;
        case 0xfffe:
            idx = 0x4000;
            go = 0;
            break;
        case 0xfffd:
            o->h16 = 0;
            o->h18 = o->h18 + q->h6;
            calc02052A0C(o, str + (idx + 1));
            idx = idx + 1;
            break;
        case 0xfff0:
        case 0xfff1:
        case 0xfff2:
        case 0xfff3:
        case 0xfff4:
        case 0xfff5:
        case 0xfff6:
        case 0xfff7:
        case 0xfff8:
            idx = idx + 1;
            break;
        case 0xffef:
            if ((*g & 0x10) != 0) {
                *g = *g & ~0x10;
                sub_02052174(o, 2);
            } else {
                *g = *g | 0x10;
                sub_02052174(o, 1);
            }
            idx = idx + 1;
            break;
        case 0xffee:
            if ((*g & 0x20) != 0) {
                *g = *g & ~0x20;
            } else {
                *g = *g | 0x20;
            }
            idx = idx + 1;
            break;
        case 0xffeb:
            if ((*g & 0x40) != 0) {
                *g = *g & ~0x40;
            } else {
                *g = *g | 0x40;
            }
            idx = idx + 1;
            break;
        case 0xffe9:
            if ((*g & 0x80) != 0) {
                *g = *g & ~0x80;
            } else {
                *g = *g | 0x80;
            }
            idx = idx + 1;
            break;
        case 0xffea:
            if ((*g & 0x100) != 0) {
                *g = *g & ~0x100;
            } else {
                *g = *g | 0x100;
            }
            idx = idx + 1;
            break;
        case 0xffe8:
            if ((*g & 0x200) != 0) {
                *g = *g & ~0x200;
            } else {
                *g = *g | 0x200;
            }
            idx = idx + 1;
            break;
        case 0xffe6:
            if ((*g & 0x400) != 0) {
                *g = *g & ~0x400;
            } else {
                *g = *g | 0x400;
            }
            idx = idx + 1;
            break;
        default:
            if (sub_02051c64(o) == 0) {
                idx = idx | 0x8000;
                go = 0;
            } else {
                cnt = cnt + 1;
                idx = idx + 1;
            }
            break;
        }
        if (cnt >= limit) {
            go = 0;
        }
    } while (go != 0);
    return idx;
}


