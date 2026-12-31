#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x10];
    s16 h18;
    u16 h1a;
    u8 b1c;
    u8 b1d;
    u8 pad1e[0xc];
    s16 h2a;
    s16 h2c;
    s16 h2e;
    u8 b30;
    u8 pad31;
    s16 h32;
    s16 h34;
    s16 h36;
    s16 h38;
    u8 pad3a[2];
    s32 w3c;
    s32 w40;
    s32 *w44;
    u8 pad48[0x10];
} Ent7A6A4;
extern Ent7A6A4 g_arm9_02187770[];
extern Ent7A6A4 g_arm9_0218A318;
extern void sub_0207b320(Ent7A6A4 *, s32, u16, s32);
extern void sub_0207b610(Ent7A6A4 *, s32);
extern void sub_0207b7b4(Ent7A6A4 *, s32, s32, u16);
extern void sub_0207b97c(Ent7A6A4 *, s32, s32, u16);

s32 func_arm9_0207A944(s32 a, s16 b, s16 c, s32 d, u16 e)
{
    Ent7A6A4 *q;
    Ent7A6A4 *p;
    s32 i;

    i = 0x7f;
    q = &g_arm9_0218A318;
    do {
        if ((q->h1a & 1) == 0) {
            break;
        }
        q--;
        i--;
    } while (i >= 0);
    if (i >= 0x80) {
        return -1;
    }
    p = &g_arm9_02187770[i];
    p->h2 = b;
    p->h6 = c;
    p->h18 = a;
    p->h1a |= 1;
    p->b1c = 0;
    p->b1d = 0x7f;
    p->h2c = 0;
    p->b30 = 0;
    p->h2e = 0;
    p->h34 = -1;
    p->h36 = 0;
    p->h38 = 0;
    p->w3c = 0x10000;
    p->w40 = 0x10000;
    sub_0207b320(p, a, e, 0x10000);
    sub_0207b610(p, a);
    p->h2a = 1;
    if (p->w44[1] == 4) {
        sub_0207b7b4(p, a, d, e);
    } else {
        sub_0207b97c(p, a, d, e);
    }
    switch (p->w44[2]) {
    case 0x10:
        p->h32 = 0x20;
        break;
    case 0x100010:
        p->h32 = 0x40;
        break;
    case 0x200010:
        p->h32 = 0x80;
        break;
    case 0x300010:
        p->h32 = 0x100;
        break;
    }
    return i;
}
