#include "types.h"
#include "ov06_v.h"

typedef struct {
    u8 pad0[0x1c]; s32 f1c; s32 *f20; s32 f24; s32 f28; u8 pad2c[8]; s32 f34; u8 pad38[4]; s32 f3c; u8 f40; u8 pad41;
    s16 f42; s16 f44; s16 f46; s16 f48;
} S02295A4C;
extern S02295A4C *sub_02295660(void);
extern s32 sub_0208113c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_020cfb40(s32, s32, s32, s32);
extern s32 sub_0208114c(void);
extern s32 sub_0208117c(void);
extern s32 sub_02080abc(void);
extern s32 sub_02080aec(void);
extern s32 sub_020cf9a8(s32, s32, s32);
extern void sub_0204bfa4(u8);
extern void sub_0228cb8c(void);
extern void sub_020823e8(s32);
extern s32 sub_02295d88(S02295A4C *, s32, s32);
extern void sub_02295e64(void);
extern s32 sub_0203e578(s32);
extern s32 sub_020cf91c(s32, s32);
extern void sub_0203ec14(u8, u16);
extern s32 sub_0203e924(u8);
extern s32 sub_0203deb4(s32);
extern void sub_0202c1ec(s32, s32, s16, s8, s8);
extern s32 sub_0202cbc4(void);
extern void sub_0202cb34(void);
extern s32 g_02298b60;
extern s32 g_0229897c;

void func_ov06_02295A4C(void)
{
    S02295A4C *o = sub_02295660();
    s32 idx;
    s32 k = 0;
    s32 r;
    s32 d;
    s32 v;
    switch (o->f28) {
    case 0:
        idx = o->f3c;
        if (sub_0208113c() != 0) {
            r = sub_020cfb40(o->f34, -1, sub_0208118c(), sub_0208119c());
            if (sub_0208114c() != 0) {
                o->f42 = sub_0208118c();
                o->f44 = sub_0208119c();
                if (r == 8) {
                    k = 2;
                }
            }
            o->f46 = sub_0208118c();
            o->f48 = sub_0208119c();
            d = o->f48 - o->f44;
            if (k != 0 || o->f46 < 0xcc) {
                d = 0;
            }
            if (d >= 0) {
                v = d;
            } else {
                v = -d;
            }
            if (v >= 20) {
                if (d > 0) {
                    idx = o->f3c - 1;
                } else {
                    idx = o->f3c + 1;
                }
            }
        } else if (sub_0208117c() != 0) {
            r = sub_020cfb40(o->f34, o->f3c, sub_0208118c(), sub_0208119c());
            if (r != -1) {
                k = 1;
            }
        } else if ((sub_02080abc() & 2) != 0) {
            k = 2;
        } else if ((sub_02080abc() & 1) != 0) {
            k = 1;
        } else if ((sub_02080aec() & 0x40) != 0) {
            idx = o->f3c - 1;
        } else if ((sub_02080aec() & 0x80) != 0) {
            idx = o->f3c + 1;
        }
        if (k == 1) {
            if (sub_020cf9a8(o->f34, -1, 6) == 0) {
                sub_0204bfa4(1);
                sub_0228cb8c();
                o->f28 = 100;
                break;
            }
        } else if (k == 2) {
            sub_0204bfa4(3);
            o->f1c = -1;
            sub_020823e8(g_02298b60);
            break;
        }
        v = o->f24 - 1;
        if (idx >= v) {
            idx = v;
        } else if (idx <= 0) {
            idx = 0;
        }
        if (idx != o->f3c) {
            o->f3c = sub_02295d88(o, idx, 0);
            o->f42 = o->f46;
            o->f44 = o->f48;
            sub_0204bfa4(0);
        }
        o->f1c = o->f20[o->f3c];
        break;
    case 100:
        sub_02295e64();
        o->f40 = sub_0203e578(0xe6);
        sub_0203ec14(o->f40, sub_020cf91c(o->f34, o->f3c));
        o->f28 = 0x6e;
        break;
    case 0x6e:
        if (sub_0203e924(o->f40) != 1) {
            o->f1c = o->f20[o->f3c];
            sub_020823e8(g_02298b60);
        }
        break;
    case 1000:
        sub_0202c1ec(sub_0203deb4(0x15b), 1, 9, 0xd, 2);
        sub_0204bfa4(4);
        o->f28 = 0x3f2;
        break;
    case 0x3f2:
        if (sub_0202cbc4() != -1) {
            sub_0202cb34();
            o->f1c = -1;
            sub_020823e8(g_02298b60);
        }
        break;
    }
    g_0229897c = o->f1c;
}
