#include "types.h"

typedef struct {
    u32 fl;
    u8 pad4[4];
    u16 h8;
    u8 padA[2];
    s32 w0c;
    u16 h10;
    u16 h12;
    u8 pad14[2];
    u16 h16;
    u16 h18;
    u16 h1a;
    u8 pad1c[0xc];
    u8 b28;
    u8 b29;
    u16 h2a;
} E02058B9C;

extern E02058B9C g_arm9_0216CF6C[];
extern u8 *func_arm9_02058E64(s32);

static inline s32 Used(E02058B9C *p)
{
    s32 r;
    if (p->fl & 1) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

s32 func_arm9_02058B9C(u16 a, u16 b, u16 c, u16 d, u16 e, s32 id)
{
    s32 i;
    E02058B9C *p;

    if (id != 0xff && id != 0xfe) {
        if (func_arm9_02058E64(id) != 0) {
            return id;
        }
    }
    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        if (Used(p) == 0) {
            p->fl = 0; p->fl |= 1;
            p->h8 = a;
            p->h16 = b;
            p->h18 = 0;
            p->h1a = c;
            p->h18 = 0;
            p->h10 = d;
            p->h12 = e;
            p->b28 = 0;
            p->b29 = 0;
            p->h2a = 0;
            p->w0c = id;
            p->fl |= 0x90000;
            return i;
        }
        p++;
    }
    return -1;
}
