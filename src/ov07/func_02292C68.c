#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x1c];
    s16 h1c;
    u8 pad1[0x34 - 0x1e];
    s16 h34;
} Res02292C68;

extern struct { s32 w0; s32 w4; } g_022A4790;
void sub_0207c034(s16, s16, s32);
s32 sub_0208113c(void);
s32 sub_0208115c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
s32 sub_0202b828(s32);
u32 func_02080ABC(void);
s32 func_020824B8(s32);

void func_ov07_02292C68(s32 a, s32 b, s32 c)
{
    s32 ch;
    Res02292C68 *r;
    s32 h;
    r = (Res02292C68 *)func_02082478(g_022A4790.w4);
    h = func_020824B8(c);
    ch = 0;
    if ((func_02080ABC() & 1) != 0 && sub_0208113c() == 0) {
        r->h1c = 0x708;
    } else if (sub_0202b828(h) != 0) {
        r->h1c = 0x708;
    }
    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
    }
    switch (a) {
    case 0:
        if (r->h34 != a) {
            r->h34 = a;
            ch = 1;
        }
        break;
    case 1:
        if (r->h34 != a) {
            r->h34 = a;
            ch = 1;
        }
        break;
    case 2:
        if (r->h34 != a) {
            r->h34 = a;
            ch = 1;
        }
        break;
    }
    if (ch != 1) return;
    sub_0207c034(0, 0, -1);
    sub_0207c034(1, 2, -1);
    sub_0207c034(2, 4, -1);
    switch (r->h34) {
    case 0:
        sub_0207c034(0, 1, -1);
        break;
    case 1:
        sub_0207c034(1, 3, -1);
        break;
    case 2:
        sub_0207c034(2, 5, -1);
        break;
    }
}
