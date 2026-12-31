#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; } S02292E84;
extern S02292E84 *sub_02292dc4(void);
extern void sub_02290df0(s32, s32, s32);
extern void sub_02290058(s32, s32, s32, s32);
extern void sub_02290138(s32);
extern u32 sub_02080aac(void);
extern s32 sub_0208113c(void);
extern s32 sub_02290ef4(void);
extern s32 sub_02290ee4(void);
extern s32 sub_02290f30(void);
extern s32 sub_02290f5c(void);
extern void sub_0228cebc(void);
extern void sub_0228ce1c(void);
extern void sub_020cd894(s32, s32);
extern void sub_020cd978(s32);
extern void sub_020cdea4(s32);
extern void sub_0204bfa4(u8);
extern void sub_0228ce64(s32, void *);
extern void sub_0228cda8(s32, void *, s32);
extern void sub_02290ea8(void);
extern s32 sub_02290ec8(void);
extern void sub_02290128(void);
extern void sub_022900ec(void);
extern s32 sub_0229010c(void);
extern void sub_020823e8(s32);
extern u8 g_021393dc[];
extern u8 g_02135a50[];
extern s32 g_02298b4c;

void func_ov06_02292E84(void)
{
    S02292E84 *o = sub_02292dc4();
    s32 r;
    switch (o->f1c) {
    case 0:
        sub_02290df0(o->f20, o->f30, o->f2c);
        o->f1c = 5;
        return;
    case 5:
        sub_02290058(o->f20, 8, 10, 0);
        sub_02290138(o->f24);
        o->f1c = 10;
        return;
    case 10:
        if ((sub_02080aac() & 0xf0) == 0 && sub_0208113c() == 0) {
            if (o->f28 > 0) {
                o->f28 = o->f28 - 1;
            }
        } else {
            o->f28 = 10;
        }
        if (o->f28 == 0) {
            r = sub_02290ef4();
            if (r != o->f24) {
                sub_02290138(r);
                o->f24 = r;
            }
        }
        r = sub_02290ee4();
        if (r == 4) {
            o->f1c = 100;
            return;
        }
        if ((u32)(r - 1) > 2) {
            return;
        }
        o->f2c = sub_02290f30();
        o->f30 = sub_02290f5c();
        if (o->f20 != 0) {
            sub_0228cebc();
            sub_0228ce1c();
        }
        if (r == 1) {
            sub_020cd894(o->f20, o->f2c);
        } else if (r == 2) {
            sub_020cd978(o->f2c);
        } else if (r == 3) {
            sub_020cdea4(o->f2c);
            o->f2c = 0;
        }
        sub_0204bfa4(0x8b);
        if (o->f20 != 0) {
            sub_0228ce64(o->f20 + 0x30, g_021393dc);
            sub_0228cda8(o->f20 + 0x50, g_02135a50, 1);
        }
        sub_02290ea8();
        o->f1c = 20;
        return;
    case 20:
        if (sub_02290ec8() == 0) {
            return;
        }
        sub_02290128();
        sub_02290138(-1);
        o->f24 = -1;
        o->f1c = 30;
        return;
    case 30:
        sub_02290df0(o->f20, o->f30, o->f2c);
        o->f1c = 10;
        return;
    case 100:
        sub_022900ec();
        sub_02290ea8();
        o->f1c = 110;
        return;
    case 110:
        if (sub_0229010c() == 0) {
            return;
        }
        if (sub_02290ec8() == 0) {
            return;
        }
        sub_020823e8(g_02298b4c);
        return;
    }
}
