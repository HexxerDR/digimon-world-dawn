#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x160];
    s32 w160[4];
} In0228B9F4;

typedef struct {
    u8 pad0[8];
    s16 h8;
} Cur0228B9F4;

typedef struct {
    u8 pad0[0x1c];
    In0228B9F4 *p1c;
    u8 pad1[0x28 - 0x20];
    Cur0228B9F4 *p28;
    u8 pad2[0x34 - 0x2c];
    s32 w34;
    u8 pad3[0x3c - 0x38];
    s32 w3c;
    u8 pad4[0x44 - 0x40];
    s16 h44;
} Task0228B9F4;

extern struct {
    s32 w0;
    Task0228B9F4 *t;
} g_022A4784;

s32 func_020824B8(s32);
void sub_0207c034(s32, s32, s32);
s32 sub_0228d218(Task0228B9F4 *);
s32 sub_0228d30c(Task0228B9F4 *);
s32 sub_0228d45c(Task0228B9F4 *);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);
void sub_0204bfa4(s32);
s32 sub_0202eafc(s16);
void sub_020677e0(void);

void func_ov07_0228B9F4(s32 a, s32 b, s32 c)
{
    Task0228B9F4 *t;
    s32 q;
    s32 f;
    s32 i;

    t = g_022A4784.t;
    q = func_020824B8(c);
    f = 0;
    if (a != -1) {
        Cur0228B9F4 *p = t->p28;
        if (a != p->h8) {
            f = 1;
            p->h8 = a;
        }
    }
    if (f == 1) {
        for (i = 0; i < 4; i++) {
            sub_0207c034(t->p1c->w160[i], 0, -1);
            if (i == 0 && t->w34 == t->w3c) {
                sub_0207c034(t->p1c->w160[i], 2, -1);
            }
            if (i == 1 && (sub_0228d218(t) == 0 || sub_0228d30c(t) == 0)) {
                sub_0207c034(t->p1c->w160[i], 2, -1);
            }
            if (i == 2 && sub_0228d45c(t) == 0) {
                sub_0207c034(t->p1c->w160[i], 2, -1);
            }
        }
        sub_0207c034(t->p1c->w160[t->p28->h8], 1, -1);
        if (t->p28->h8 == 0 && t->w34 == t->w3c) {
            sub_0207c034(t->p1c->w160[t->p28->h8], 3, -1);
        }
        if (t->p28->h8 == 1 && (sub_0228d218(t) == 0 || sub_0228d30c(t) == 0)) {
            sub_0207c034(t->p1c->w160[t->p28->h8], 3, -1);
        }
        if (t->p28->h8 == 2 && sub_0228d45c(t) == 0) {
            sub_0207c034(t->p1c->w160[t->p28->h8], 3, -1);
        }
    }
    if ((func_02080ABC() & 1) != 0 || sub_0202b828(q) != 0) {
        switch (t->p28->h8) {
        case 0:
            if (t->w34 != t->w3c) {
                sub_0204bfa4(1);
                f = 0xff;
            }
            break;
        case 1:
            if (sub_0202eafc(0xe6b) == 0) {
                if (sub_0228d218(t) != 0 && sub_0228d30c(t) != 0) {
                    sub_0204bfa4(1);
                    f = 0xff;
                }
            } else {
                f = 0xff;
            }
            break;
        case 2:
            if (sub_0202eafc(0xe6b) == 0) {
                if (sub_0228d45c(t) != 0) {
                    sub_0204bfa4(1);
                    f = 0xff;
                }
            } else {
                f = 0xff;
            }
            break;
        case 3:
            t->h44 = 0x238c;
            f = 0;
            sub_020677e0();
            break;
        }
        if (f == 0xff) {
            t->h44 = 0x44c;
        }
    }
}
