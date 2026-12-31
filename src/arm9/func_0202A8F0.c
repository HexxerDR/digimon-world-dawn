#include "types.h"
#include "arm9_bb.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 fl;
    u16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
} Ent0202A8F0;

typedef struct {
    u8 pad0[0x22];
    u16 h22;
    u8 pad24[2];
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 b2c[32];
} O0202A8F0;

typedef struct {
    u16 a0;
    u16 a1;
    u16 a2;
} Oam0202A8F0;

typedef struct {
    u16 cnt;
    u16 pad2;
    Oam0202A8F0 *recs;
} L0202A8F0;

typedef struct {
    u8 pad0[0x2c];
    L0202A8F0 *l;
} I0202A8F0;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x44];
    I0202A8F0 *p4c;
} R0202A8F0;

extern Ent0202A8F0 g_arm9_02134A58[];
extern u16 g_arm9_02100A40[4][4];
extern u16 g_arm9_02100A28[4][4];
extern s32 sub_0208113c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern R0202A8F0 *sub_0207c338(s32);
extern R0202A8F0 *sub_0207c2f4(s32);
extern void sub_0204bfa4(s32);
extern void sub_0202ad38(O0202A8F0 *);

void func_arm9_0202A8F0(O0202A8F0 *o)
{
    s32 i;
    s16 found;
    s32 swap;
    s32 mx;
    s32 my;
    u32 idx;
    Ent0202A8F0 *e;
    R0202A8F0 *r;
    L0202A8F0 *l;
    s32 k;
    u16 fl;

    swap = (reg_GX_POWCNT & 0x8000) >> 15;
    found = -1;
    if (sub_0208113c() != 0) {
        mx = sub_0208118c();
        my = sub_0208119c();
        i = 0;
        do {
            idx = o->b2c[i];
            if (idx != 0xff) {
                e = &g_arm9_02134A58[idx];
                fl = e->fl;
                if ((fl & 0x20) == 0) {
                    if ((fl & 1) != 0) {
                        if (mx >= e->h4 && my >= e->h6) {
                            if (mx < e->h4 + e->h8 && my < e->h6 + e->ha) {
                                found = (s16)i;
                                break;
                            }
                        }
                    } else if ((fl & 2) != 0) {
                        if (swap == 1) {
                            r = sub_0207c338(e->h2);
                        } else {
                            r = sub_0207c2f4(e->h2);
                        }
                        l = r->p4c->l;
                        for (k = 0; k < l->cnt; k++) {
                            u16 a0;
                            u16 a1;
                            s32 x;
                            s32 y;
                            s32 left;
                            s32 top;
                            s32 sh;
                            s32 sz;
                            s32 w;
                            s32 h;

                            a0 = l->recs[k].a0;
                            a1 = l->recs[k].a1;
                            y = a0 & 0xff;
                            if (y & 0xff80) {
                                y |= ~0x7f;
                            }
                            x = a1 & 0x1ff;
                            top = y + r->h6;
                            if (x & 0xff00) {
                                x |= ~0xff;
                            }
                            left = x + r->h2;
                            sh = a0 >> 14;
                            sz = a1 >> 14;
                            w = g_arm9_02100A40[sh][sz];
                            h = g_arm9_02100A28[sh][sz];
                            if (mx >= left && my >= top && mx < left + w && my < top + h) {
                                found = i;
                            }
                        }
                    } else if ((fl & 4) == 0 && (fl & 0x10) != 0) {
                        if (mx >= e->h4 && my >= e->h6) {
                            if (mx < e->h4 + e->h8 && my < e->h6 + e->ha) {
                                found = (s16)i;
                                break;
                            }
                        }
                    }
                    if (found != -1) {
                        break;
                    }
                }
            }
            i++;
        } while (i < 0x20);
        if (o->h26 != found) {
            if (found != -1 && found != o->h28 && (o->h22 & 8) == 0 && (g_arm9_02134A58[(s16)o->b2c[found]].fl & 8) == 0) {
                sub_0204bfa4(0);
            }
        } else {
            o->h2a = o->h2a + 1;
        }
        o->h26 = found;
        if (found == -1) {
            return;
        }
        if ((g_arm9_02134A58[(s16)o->b2c[found]].fl & 8) != 0) {
            return;
        }
        o->h28 = found;
    } else {
        o->h26 = -1;
        o->h2a = 0;
        sub_0202ad38(o);
    }
}
