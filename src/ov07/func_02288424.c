#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
} St02288424;

typedef struct {
    u8 pad0[0x30];
    St02288424 *p30;
    u8 pad1[0x3c - 0x34];
    s32 w3c;
    u8 pad2[0x6c - 0x40];
    s32 w6c;
    s32 w70;
    u8 pad3[0x80 - 0x74];
    s16 *p80;
    u8 pad4[0x9a - 0x84];
    u16 h9a;
} Obj02288424;

extern Obj02288424 *g_022A4780;
extern s16 g_022A433C[];

s32 func_020824B8(s32);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
s32 sub_020778ac(s32);
u32 sub_02080aec(void);
s32 sub_02073428(s16 *, s32);
void sub_0204bfa4(s32);
void sub_020778c4(s32, s32);
void sub_0207c21c(s32, s32);
void sub_0207c284(s32, s32);
void sub_020720dc(s32, s32, s32);
void sub_020719dc(s32, u16);
void func_0204C8AC(s32, s16, s16);
u32 func_02080ABC(void);
s32 sub_0202b828(s32);

void func_ov07_02288424(s32 a, s32 b, s32 c)
{
    s32 q;
    s32 f;
    Obj02288424 *o;

    o = g_022A4780;
    q = func_020824B8(c);
    f = 0;
    sub_0208118c();
    sub_0208119c();
    if (o->w3c != -1) {
        o->p30->h2 = sub_020778ac(o->w3c);
        switch (o->p30->h8) {
        case 0:
            if (o->p30->h2 > 0 && (sub_02080aec() & 0x40) != 0 && sub_02073428(g_022A433C, o->p30->hc) != 1) {
                o->p30->h2 = o->p30->h2 - 1;
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->p30->h2);
                f = 1;
            }
            break;
        case 5:
            if (o->p30->h2 < o->p30->h6 && (sub_02080aec() & 0x80) != 0 && sub_02073428(g_022A433C, o->p30->hc) != 1) {
                o->p30->h2 = o->p30->h2 + 1;
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->p30->h2);
                f = 1;
            }
            break;
        }
        if ((sub_02080aec() & 0x20) != 0) {
            if (o->p30->h2 > 0) {
                o->p30->h2 = o->p30->h2 - 5;
                if (o->p30->h2 <= 0) {
                    o->p30->h2 = 0;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->p30->h2);
                f = 1;
            }
        } else if ((sub_02080aec() & 0x10) != 0) {
            if (o->p30->h2 < o->p30->h6) {
                o->p30->h2 = o->p30->h2 + 5;
                if (o->p30->h2 >= o->p30->h6) {
                    o->p30->h2 = o->p30->h6;
                }
                sub_0204bfa4(0);
                sub_020778c4(o->w3c, o->p30->h2);
                f = 1;
            }
        }
        if (o->p30->h2 <= 0) {
            sub_0207c21c(o->w6c, 0x10);
        } else {
            sub_0207c284(o->w6c, 0x10);
        }
        if (o->p30->h2 >= o->p30->h6) {
            sub_0207c21c(o->w70, 0x10);
        } else {
            sub_0207c284(o->w70, 0x10);
        }
    }
    switch (a) {
    case 0:
        if (o->p30->h8 != a) {
            o->p30->ha = o->p30->h8;
            f = 1;
            o->p30->h8 = a;
        }
        break;
    case 1:
        if (o->p30->h8 != a) {
            o->p30->ha = o->p30->h8;
            f = 1;
            o->p30->h8 = a;
        }
        break;
    case 2:
        if (o->p30->h8 != a) {
            o->p30->ha = o->p30->h8;
            f = 1;
            o->p30->h8 = a;
        }
        break;
    case 3:
        if (o->p30->h8 != a) {
            o->p30->ha = o->p30->h8;
            f = 1;
            o->p30->h8 = a;
        }
        break;
    case 4:
        if (o->p30->h8 != a) {
            o->p30->ha = o->p30->h8;
            f = 1;
            o->p30->h8 = a;
        }
        break;
    case 5:
        if (o->p30->h8 != a) {
            o->p30->ha = o->p30->h8;
            f = 1;
            o->p30->h8 = a;
        }
        break;
    }
    if (o->p30->h4 != o->p30->h2) {
        sub_020720dc(0, 0, o->p30->h2);
        f = 1;
        o->p30->h4 = o->p30->h2;
    }
    if (f == 1) {
        sub_020719dc(0, o->p80[o->p30->h2 + o->p30->h8] + 0x21 + 0x100);
        o->h9a = o->p80[o->p30->h2 + o->p30->h8] + 0x21 + 0x100;
        func_0204C8AC(0x31, 6, 0);
        func_0204C8AC(o->p30->h8 + 0x31, 1, 8);
    }
    if ((func_02080ABC() & 1) == 0) {
        sub_0202b828(q);
    }
}
