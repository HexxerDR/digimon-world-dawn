#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x28];
    s32 w28;
    u8 pad1[0x66 - 0x2c];
    s16 h66;
    u8 pad2[0x6a - 0x68];
    s16 h6a;
} Obj022A1694;

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
} Res022A1694;

extern u8 g_022A4880[];
extern s16 g_022A46BC[];

s32 sub_022a2aa4(s16 *, s32);
s32 sub_0208113c(void);
u32 sub_02080aec(void);
void sub_020778c4(s32, s32);
void sub_0229fd44(void);
void sub_0204bfa4(s32);

void func_ov07_022A1694(s32 a, s32 b, Res022A1694 *r)
{
    Obj022A1694 *o = *(Obj022A1694 **)(g_022A4880 + 0x14);

    if (sub_022a2aa4(g_022A46BC, 2) == 0) {
        if (sub_0208113c() != 0) {
            return;
        }
        if ((sub_02080aec() & 0x20) != 0 || (sub_02080aec() & 0x10) != 0) {
            if ((sub_02080aec() & 0x20) != 0) {
                if (o->h66 <= 0) {
                    return;
                }
                o->h66 = o->h66 - 7;
                if (o->h66 < 0) {
                    o->h66 = 0;
                }
                sub_020778c4(o->w28, o->h66);
                sub_0229fd44();
                sub_0204bfa4(0);
                return;
            }
            if ((sub_02080aec() & 0x10) != 0) {
                if (o->h66 >= o->h6a) {
                    return;
                }
                o->h66 = o->h66 + 7;
                if (o->h66 > o->h6a) {
                    o->h66 = o->h6a;
                }
                sub_020778c4(o->w28, o->h66);
                sub_0229fd44();
                sub_0204bfa4(0);
                return;
            }
        }
        return;
    }
    if (a == -1) {
        r->h50 = 0x20;
        r->h52 = 0x20;
    }
    switch (a) {
    case 0:
        if (o->h66 <= 0) {
            return;
        }
        r->h50 = r->h50 + 1;
        if (r->h50 < r->h52) {
            return;
        }
        o->h66 = o->h66 - 7;
        if (o->h66 < 0) {
            o->h66 = 0;
        }
        sub_020778c4(o->w28, o->h66);
        sub_0229fd44();
        r->h50 = 0;
        r->h52 = r->h52 - 8;
        if (r->h52 < 4) {
            r->h52 = 4;
        }
        return;
    case 1:
        if (o->h66 >= o->h6a) {
            return;
        }
        r->h50 = r->h50 + 1;
        if (r->h50 < r->h52) {
            return;
        }
        o->h66 = o->h66 + 7;
        if (o->h66 > o->h6a) {
            o->h66 = o->h6a;
        }
        sub_020778c4(o->w28, o->h66);
        sub_0229fd44();
        r->h50 = 0;
        r->h52 = r->h52 - 8;
        if (r->h52 < 4) {
            r->h52 = 4;
        }
        return;
    }
}
