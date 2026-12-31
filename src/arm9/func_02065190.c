#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u16 h6;
    u8 pad8[2];
    u16 ha;
} R02065190;

typedef struct {
    u8 pad0[0x28];
    s16 h28;
    s16 h2a;
    s16 h2c;
    u8 pad2e[2];
    s16 h30;
    u8 b32;
} S02065190;

typedef struct {
    u8 pad0[0x24];
    u32 w24;
    u8 pad28[2];
    s16 h2a;
    s16 h2c;
    u8 pad2e[0x46];
    u16 h74;
    u8 pad76[2];
    u8 b78[2];
    u16 h7a;
    u8 pad7c[0x18];
    s32 w94;
    R02065190 *w98;
    u8 pad9c[0x54];
    S02065190 s;
} O02065190;

extern u8 g_02173DC0[];
extern void sub_02064548(u8 *, u8 *, u8, s16, s16, s8);
extern void sub_0206470c(u8 *, u8 *, u8, s16, s16, s8);
extern s32 sub_020649e8(u8 *);
extern void sub_02062a64(u8 *, u8);
extern void sub_02062b9c(u8 *, s32);
extern void sub_02062b8c(u8 *, s32);
extern void sub_02062bb4(u8 *);
extern R02065190 *sub_02062440(s32, u16, u8 *);

void func_arm9_02065190(O02065190 *p)
{
    S02065190 *s;
    s32 pc;
    s16 *tab;

    s = &p->s;
    tab = (s16 *)(g_02173DC0 + s->b32 * 0x200);
    pc = s->h2c;
    switch (tab[pc]) {
    case 0:
        sub_02064548((u8 *)s + 4, (u8 *)p, tab[pc + 1], tab[pc + 2], tab[pc + 3], tab[pc + 4]);
        s->h2c = s->h2c + 5;
        break;
    case 11:
        sub_0206470c((u8 *)s + 4, (u8 *)p, tab[pc + 1], tab[pc + 2], tab[pc + 3], tab[pc + 4]);
        s->h2c = s->h2c + 5;
        break;
    case 1:
        sub_02064548((u8 *)s + 4, (u8 *)p, tab[pc + 1], tab[pc + 2], tab[pc + 3], tab[pc + 4]);
        s->h2c = s->h2c + 5;
        break;
    case 2:
        if (sub_020649e8((u8 *)s + 4) == 3) {
            s->h2c = s->h2c + 1;
        }
        break;
    case 3:
        s->h30 = s->h30 + 1;
        if (s->h30 >= tab[s->h2c + 1]) {
            s->h30 = 0;
            s->h2c = s->h2c + 2;
        }
        break;
    case 4:
        sub_02062a64((u8 *)p, tab[pc + 1]);
        s->h2c = s->h2c + 2;
        break;
    case 5:
        if (p->w24 & 1) {
            p->w24 = p->w24 & ~0x4000;
        }
        s->h2c = s->h2c + 1;
        break;
    case 6:
        if (p->w24 & 1) {
            p->w24 = p->w24 | 0x4000;
        }
        s->h2c = s->h2c + 1;
        break;
    case 7:
        sub_02062b9c((u8 *)p, tab[pc + 1]);
        s->h2c = s->h2c + 2;
        break;
    case 8:
        if (p->w24 & 1) {
            p->w24 = p->w24 & ~0x8000;
        }
        s->h2c = s->h2c + 1;
        break;
    case 9:
        if (p->w24 & 1) {
            p->w24 = p->w24 | 0x8000;
        }
        s->h2c = s->h2c + 1;
        break;
    case 10:
        sub_02062b8c((u8 *)p, tab[pc + 1]);
        s->h2c = s->h2c + 2;
        break;
    case -1:
        s->h2a = s->h2a + 1;
        if (s->h28 != -1) {
            if (s->h28 >= s->h2a) {
                *(s32 *)((u8 *)p + 0xec) = 0;
                return;
            }
        } else {
            s->h2c = 0;
            s->h2a = 0;
        }
        break;
    }
    if ((p->w24 & 0x4000) == 0) {
        sub_02062bb4((u8 *)p);
    }
    if ((p->w24 & 0x8000) == 0) {
        p->w98 = sub_02062440(p->w94, p->h7a, p->b78);
        p->h74 = p->w98->ha;
    }
    p->h2a = p->w98->h4 >> 1;
    p->h2c = p->w98->h6 >> 1;
}
