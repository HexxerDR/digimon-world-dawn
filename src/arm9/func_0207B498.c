#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[8];
    s32 w10;
    s32 w14;
} Q0207B498;

typedef struct {
    s16 h0;
    u8 pad2[2];
    s32 w4[8];
    Q0207B498 *p24[8];
    u8 pad44[0x10];
    u16 h54[8];
    u8 pad64[8];
    s8 c6c[8];
    u8 b74[8];
    u8 pad7c[8];
    u8 b84[8];
} S0207B498;

typedef struct {
    u8 pad0[0x1e];
    s16 h1e;
    u8 pad20[4];
    s16 h24;
    s16 h26;
    u8 pad28[0x1c];
    s32 *w44;
} O0207B498;

extern s32 sub_0207b1f4(s16);
extern s32 sub_0207b1b8(void);
extern S0207B498 *sub_0207b154(s16);
extern s16 sub_0207b10c(s32);
extern void sub_0208031c(s32 *, u8 *, s32);
extern void sub_020c7a10(s32, Q0207B498 **);
extern void sub_0207d22c(s32, u8, s32);
extern s32 sub_0204b90c(u8, s32);
extern u8 g_arm9_02126CAC[];

s32 func_arm9_0207B498(O0207B498 *o, s32 id, u32 key)
{
    s32 r;
    s32 t4;
    s32 t14;
    S0207B498 *p;
    s32 i;
    Q0207B498 *q;

    r = sub_0207b1f4(id);
    if (r == -1) {
        r = sub_0207b1b8();
        if (r == -1) {
            return 0;
        }
    }
    p = sub_0207b154(r);
    p->h0 = sub_0207b10c(id);
    i = 0;
    o->h1e = p->h0;
    do {
        if (key == p->b74[i] || p->b74[i] == 0xff) {
            break;
        }
        i++;
    } while (i < 8);
    if (i >= 8) {
        return 0;
    }
    if (p->p24[i] == 0) {
        p->b74[i] = key;
        sub_0208031c(&p->w4[i], g_arm9_02126CAC, p->h0);
        sub_020c7a10(p->w4[i], &p->p24[i]);
        q = p->p24[i];
        t4 = q->w4;
        t14 = q->w14;
        if (t4 == 4) {
            sub_0207d22c(t14, key, q->w10);
        }
    }
    if (p->h54[i] == 0xffff) {
        p->h54[i] = sub_0204b90c(4, ((u32)p->p24[i]->w10 >> 7) + 1);
    }
    p->c6c[i] = p->c6c[i] + 1;
    p->b84[i] = 1;
    o->h1e = p->h0;
    o->w44 = (s32 *)p->p24[i];
    o->h24 = p->h54[i];
    o->h26 = i;
    return 1;
}
