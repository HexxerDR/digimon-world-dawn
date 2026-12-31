#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 ha;
    s32 wc;
    s32 w10;
    u8 pad14[6];
    s16 h1a;
    u16 h1c;
    u16 h1e;
} Ent0206E014;

typedef struct {
    u8 pad[0xe];
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
} Rec0206E014;

extern s32 g_0217EA10[];
extern Ent0206E014 g_arm9_0217ED74[];
extern u8 *func_arm9_02032E70(u16 id);
extern s32 sub_0207c338(s32);
extern s32 sub_0207c2f4(s32);
extern Rec0206E014 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0204ff40(u8);
extern s32 sub_0203d800(s16);
extern s32 sub_0203d818(s16);
extern void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, u16);

void func_arm9_0206E014(void)
{
    Rec0206E014 *r;
    Ent0206E014 *e;
    s16 *t;

    e = g_arm9_0217ED74;

    if ((((u8 *)g_0217EA10)[0x365] & 1) == 0) {
        return;
    }
    func_arm9_02032E70(e->ha);
    if (e->b0 == 0xff) {
        if (e->h1e & 1) {
            t = (s16 *)sub_0207c338(e->w10);
        } else {
            t = (s16 *)sub_0207c2f4(e->w10);
        }
        if (t != 0) {
            t[1] = e->h2 << 3;
            t[3] = (e->h4 + 10) << 3;
        }
    } else {
        r = sub_0204fbdc(e->b0);
        if (e->h1e & 1) {
            t = (s16 *)sub_0207c338(e->w10);
        } else {
            t = (s16 *)sub_0207c2f4(e->w10);
        }
        if (t != 0) {
            t[1] = (r->he + e->h2) << 3;
            t[3] = (r->h10 + (e->h4 + 10)) << 3;
        }
    }
    if ((e->b1 & 2) == 0) {
        return;
    }
    e->b1 = e->b1 & ~2;
    sub_0204fe74(e->b0, 0, 0, r->h12, r->h14, 0);
    if (e->ha == 0xffff || e->ha == 0xff) {
        sub_0204ff40(e->b0);
        return;
    }
    {
        s32 v = sub_0203d800(e->ha);
        sub_02051724(e->b0, e->h6, e->h8, 9, 2, v, e->h1a + 0x10001, e->h1c, e->h1e | 0x80);
        v = sub_0203d818(e->ha);
        sub_02051724(e->b0, e->h2, e->h4, 0xe, 10, v, e->h1a + 0x10013, e->h1c, e->h1e | 0x80);
    }
}
