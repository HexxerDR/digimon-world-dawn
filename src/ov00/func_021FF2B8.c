#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8;
typedef struct { u16 lo; u16 hi; } P16;
typedef struct { s16 a; s16 b; u16 c; u16 d; u16 type; } Spr;
typedef struct {
    u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; u8 pad8[0x10]; s32 f18; u8 pad1c[2]; u16 idx;
    u32 flags; u8 pad24[2]; s16 f26; s16 f28; s16 frame; s16 f2c; s16 cnt; s16 f30; u16 f32;
    u32 f34; u16 f38; u16 f3a; u16 f3c; u16 f3e; u16 f40; u16 f42; u16 f44; u8 pad46[2];
    s32 f48; s32 f4c; Spr *spr; u8 pad54[4];
} Slot;
typedef struct { u8 pad[0x28]; u16 h28; } Cfg;
extern Slot D_02215174[48];
extern Row8 D_020FEDD8[];
extern Row8 D_020FEDDA[];
extern s32 D_02172FD8[];
extern s32 D_021721F0[];
extern Cfg *D_0218A86C;
extern u32 func_ov00_021FF908(s32, u16);
extern void func_ov00_021FFAC0(s32);
extern s16 sub_021ffe04(void *, u16, s16 *);

s32 func_ov00_021FF2B8(s32 id, s32 x, s32 y, s32 d)
{
    s32 i;
    s32 r;
    Slot *s;
    Slot *p;
    u32 q;
    Cfg *c;
    s32 dd;
    p = &D_02215174[47];
    i = 0x2f;
    do {
        if ((p->flags & 1) == 0) {
            r = i;
            break;
        }
        p--;
        i--;
    } while (i >= 0);
    if (i == 0x30) {
        return -1;
    }
    s = &D_02215174[i];
    s->x = x;
    s->y = y;
    s->f18 = i;
    s->idx = id;
    s->f32 = 8;
    s->cnt = 0;
    s->f30 = 0;
    dd = d + 0x30;
    s->flags = s->flags | 1;
    s->f44 = 0;
    q = func_ov00_021FF908(id, dd);
    s->f40 = (q & 0xffff0000) >> 16;
    s->f3e = q;
    s->f48 = D_02172FD8[D_020FEDD8[s->idx].id];
    func_ov00_021FFAC0(id);
    s->f4c = D_021721F0[D_020FEDDA[s->idx].id];
    s->spr = (Spr *)(s->f4c + 10);
    s->f26 = s->spr->c >> 1;
    s->f28 = s->spr->d >> 1;
    switch (*(u16 *)s->f4c) {
    case 0:
        s->f34 = 0;
        s->f3c = 1;
        break;
    case 1:
        s->f34 = 0x40000000;
        s->f3c = 2;
        break;
    case 2:
        s->f34 = 0x80000000;
        s->f3c = 8;
        break;
    case 3:
        s->f34 = 0xc0000000;
        s->f3c = 0x20;
        break;
    case 4:
        s->f34 = 0x4000;
        s->f3c = 1;
        break;
    case 5:
        s->f34 = 0x40004000;
        s->f3c = 2;
        break;
    case 6:
        s->f34 = 0x80004000;
        s->f3c = 4;
        break;
    case 7:
        s->f34 = 0xc0004000;
        s->f3c = 0x10;
        break;
    case 8:
        s->f34 = 0x8000;
        s->f3c = 1;
        break;
    case 9:
        s->f34 = 0x40008000;
        s->f3c = 2;
        break;
    case 10:
        s->f34 = 0x80008000;
        s->f3c = 4;
        break;
    case 11:
        s->f34 = 0xc0008000;
        s->f3c = 0x10;
        break;
    default:
        s->f34 = 0;
        s->f3c = 1;
        break;
    }
    s->frame = sub_021ffe04(&s->spr, s->f32, &s->cnt);
    s->f2c = -1;
    s->f42 = dd;
    c = D_0218A86C;
    if (c != 0) {
        s->f38 = c->h28;
    } else {
        s->f38 = 3;
    }
    s->f3a = 0x40;
    return r;
}
