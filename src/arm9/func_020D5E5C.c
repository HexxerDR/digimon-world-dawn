#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
} O020D5E5C;

typedef struct {
    s32 (*a)(void);
    s32 (*b)(void);
    s32 (*c)(void);
} T020D5E5C;

extern O020D5E5C *sub_0208245c(void);
extern s32 sub_020d5b58(void);
extern s32 sub_020d9a54(void);
extern void sub_020d5b40(s32, s32, s32);
extern void sub_020d5b70(s32);
extern void sub_020d9a2c(void);
extern void sub_020d5b88(void);
extern s32 sub_020d5ba0(void);
extern void func_arm9_020823D8(u8 *);
extern void sub_02049a58(void);
extern void sub_02049ab4(void);
extern void sub_020823e8(s32);
extern T020D5E5C g_arm9_0212EC40[];
extern T020D5E5C g_arm9_0212EC88[];
extern s32 g_arm9_021F817C;

void func_arm9_020D5E5C(void)
{
    O020D5E5C *o;
    s32 r;

    o = sub_0208245c();
    r = sub_020d5b58();
    switch (o->w1c) {
    case 0:
        if (g_arm9_0212EC40[o->w24].a == 0) {
            o->w1c = 5;
            return;
        }
        g_arm9_0212EC40[o->w24].a();
        o->w1c = 2;
        return;
    case 2:
        if (g_arm9_0212EC88[o->w24].a() != 0) {
            if (sub_020d9a54() != 0) {
                o->w1c = 0x270f;
            } else {
                o->w1c = 5;
            }
        }
        return;
    case 5:
        sub_020d5b40(o->w24, o->w28, 0);
        o->w1c = 10;
        return;
    case 10:
        if (r == 1) {
            g_arm9_0212EC40[o->w24].b();
            o->w1c = 0x14;
            return;
        }
        if (r == 3) {
            sub_020d5b70(1);
            o->w1c = 100;
            return;
        }
        if (r == 2) {
            sub_020d9a2c();
            o->w1c = 100;
        }
        return;
    case 0x14:
        if (g_arm9_0212EC88[o->w24].b() == 1) {
            if (sub_020d9a54() != 0) {
                sub_020d5b70(1);
            } else {
                sub_020d5b70(2);
            }
            o->w1c = 100;
        }
        return;
    case 100:
        if (r == 2) {
            sub_020d5b88();
            o->w1c = 0x6e;
        }
        return;
    case 0x6e:
        if (sub_020d5ba0() != 0) {
            if (sub_020d9a54() != 0) {
                o->w1c = 0x270f;
                return;
            }
            if (g_arm9_0212EC40[o->w24].c == 0) {
                o->w1c = 0x270f;
                return;
            }
            if (o->w20 != 0) {
                func_arm9_020823D8((u8 *)o->w20);
                o->w20 = 0;
            }
            sub_02049a58();
            sub_02049ab4();
            g_arm9_0212EC40[o->w24].c();
            o->w1c = 0x78;
        }
        return;
    case 0x78:
        if (g_arm9_0212EC88[o->w24].c() != 0) {
            o->w1c = 0x270f;
        }
        return;
    case 0x270f:
        sub_020823e8(g_arm9_021F817C);
        return;
    }
}
