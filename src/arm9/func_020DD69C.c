#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 f0 : 1;
    u16 f1 : 1;
    u16 f2 : 1;
    u16 f3 : 2;
    u16 f5 : 1;
    u16 f6 : 1;
    u16 f7 : 1;
    u16 f8 : 1;
    u16 f9 : 7;
} Flg020DD69C;

typedef struct {
    s32 w0;
    Flg020DD69C fl;
    u8 pad6[0x42a];
    u8 b430[0xdfc];
    s32 w122c;
    s32 w1230;
    s32 w1234;
} Obj020DD69C;

extern Obj020DD69C *g_arm9_021FA884;
extern u8 g_arm9_0212F8A4[];
extern u8 g_arm9_0212F8B0[];
extern u8 g_arm9_0212F8C4[];
extern u8 g_arm9_0212F8CC[];
extern u8 g_arm9_0212F8D4[];
extern u8 g_arm9_0212F8F4[];
extern u8 g_arm9_0212F8FC[];
extern void sub_0209b8a4(void);
extern void sub_020dde88(void);
extern void sub_020dc448(u8);
extern Obj020DD69C *sub_020dbda0(s32, s32);
extern void sub_020ddd3c(void);
extern void sub_0209bb1c(void (*)(void), void (*)(void));
extern s32 sub_020ddec0(void);
extern void sub_0209bf68(u8 *);
extern void sub_0209bf04(s32);
extern void sub_0209be54(void);
extern void sub_020a7eac(s32, u8 *, u8 *);
extern void sub_020a7fe8(s32, u8 *, u8 *);
extern void sub_0209d404(s32, u8 *, void (*)(void), s32, void (*)(void), u8 *);
extern void sub_0209d258(s32, s32, s32, s32, void (*)(void), s32, void (*)(void), u8 *);
extern s32 sub_020a8120(void);
extern void sub_020a817c(void);
extern void sub_0209d4a4(s32, void (*)(void), s32, void (*)(void), s32, void (*)(void), s32);
extern void sub_0209fb3c(void (*)(void), s32);
extern void sub_020dd308(void);
extern void sub_020dd33c(void);
extern void sub_020de4d4(void);
extern void sub_020de3e0(void);
extern void sub_020de2fc(void);
extern void sub_020de33c(void);
extern void sub_020de284(void);
extern void sub_020de31c(void);

s32 func_arm9_020DD69C(u8 *p, s32 state)
{
    s32 ret;
    Obj020DD69C *g;

    ret = 1;
    if (p[2] == 10 && g_arm9_021FA884->w122c != 0) {
        g_arm9_021FA884->w122c = 0;
        sub_0209b8a4();
    }
    switch (state) {
    case 6:
        if (p[2] != 0) {
            ret = 0;
        } else {
            sub_020dde88();
        }
        break;
    case 1:
        if (p[2] != 0) {
            ret = 0;
        } else {
            sub_020dc448(p[1]);
            g_arm9_021FA884 = sub_020dbda0(0x123c, 0x20);
            sub_020ddd3c();
            sub_0209bb1c(sub_020dd308, sub_020dd33c);
            g_arm9_021FA884->fl.f0 = 0;
            g_arm9_021FA884->fl.f1 = 0;
            g_arm9_021FA884->fl.f3 = 0;
            g_arm9_021FA884->fl.f5 = 0;
            g_arm9_021FA884->fl.f6 = 0;
            g_arm9_021FA884->fl.f7 = 0;
            g_arm9_021FA884->fl.f8 = 0;
            g_arm9_021FA884->w1234 = 0;
            g_arm9_021FA884->w122c = 0;
            sub_0209b8a4();
            g = g_arm9_021FA884;
            g->w0 = sub_020ddec0();
            p[2] = 0xc;
        }
        break;
    case 4:
        p[2] = 0xb;
        break;
    case 7:
        g = g_arm9_021FA884;
        if (g->fl.f0 != 0) {
            ret = 0;
        } else {
            sub_0209bf68(g->b430);
            sub_0209bf04(2);
            sub_0209be54();
            p[2] = 0xd;
        }
        break;
    case 9:
        if (p[2] != 0xf) {
            ret = 0;
        } else {
            g = g_arm9_021FA884;
            if (g->fl.f2 == 0) {
                ret = 0;
            } else {
                g->fl.f3 = 0;
                sub_020a7eac(0, g_arm9_0212F8A4, g_arm9_0212F8B0);
                sub_020a7fe8(0, g_arm9_0212F8C4, p + 4);
                sub_020a7fe8(0, g_arm9_0212F8CC, p + 8);
                sub_0209d404(2, g_arm9_0212F8D4, sub_020de3e0, 0, sub_020de4d4, p);
                p[2] = 0x10;
            }
        }
        break;
    case 10:
        if (p[2] != 0xf) {
            ret = 0;
        } else {
            g = g_arm9_021FA884;
            if (g->fl.f2 == 0) {
                ret = 0;
            } else {
                g->fl.f3 = 0;
                sub_020a7fe8(0, g_arm9_0212F8F4, p + 4);
                sub_020a7fe8(0, g_arm9_0212F8FC, p + 8);
                sub_0209d258(0, 0, 2, 0, sub_020de3e0, 0, sub_020de4d4, p);
                p[2] = 0x10;
            }
        }
        break;
    case 11:
        if (sub_020a8120() == 0) {
            ret = 0;
        } else {
            sub_020a817c();
        }
        break;
    case 8:
        g = g_arm9_021FA884;
        g->fl.f2 = 0;
        sub_0209d4a4(0, sub_020de33c, 0, sub_020de284, 0, sub_020de2fc, 0);
        sub_0209fb3c(sub_020de31c, 0);
        break;
    }
    return ret;
}
