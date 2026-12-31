#include "types.h"

typedef struct Hc5G {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1c[0x2c - 0x1c];
    s32 f2c;
    s32 f30;
} Hc5G;

typedef struct Hc5Arg {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} Hc5Arg;

typedef struct { s32 a, b; } W2_0202981C;

extern Hc5G g_arm9_02134984;

extern u8 g_arm9_0202A390[];
extern u8 g_arm9_0202A400[];
extern u8 g_arm9_0202A478[];
extern u8 g_arm9_0202A4E8[];

s32 sub_0200eb7c(void);
void sub_0200f6ac(void);
s32 sub_02029d18(void);
void sub_0200eb18(u16);
s32 sub_0200f20c(s32);
s32 sub_0200eb68(void);
void sub_0200eb08(u16);

s32 func_arm9_0202981C(s32 a, Hc5Arg *q)
{
    s32 r;
    Hc5G *g = &g_arm9_02134984;

    *(W2_0202981C *)&g->f2c = *(W2_0202981C *)&q->f10;
    if (sub_0200eb7c() == 0) {
        sub_0200f6ac();
    }
    if (sub_02029d18() == 0) {
        g_arm9_02134984.f00 = -1;
        g_arm9_02134984.f04 = 1;
        return 0;
    }
    sub_0200eb18((u16)g_arm9_02134984.f10);
    g_arm9_02134984.f0c = a;
    r = sub_0200f20c(a);
    if (r == 0) {
        g_arm9_02134984.f00 = -1;
        g_arm9_02134984.f04 = 2;
        g_arm9_02134984.f08 = sub_0200eb68();
    } else {
        g_arm9_02134984.f00 = 1;
        g_arm9_02134984.f04 = 0;
        switch (g_arm9_02134984.f0c) {
        case 0x901:
        case 0xd01:
        case 0x1001:
            g_arm9_02134984.f14 = (s32)g_arm9_0202A390;
            g_arm9_02134984.f18 = (s32)g_arm9_0202A400;
            break;
        case 0x1202:
            g_arm9_02134984.f14 = (s32)g_arm9_0202A478;
            g_arm9_02134984.f18 = (s32)g_arm9_0202A4E8;
            break;
        case 0:
        default:
            g_arm9_02134984.f14 = 0;
            g_arm9_02134984.f18 = 0;
            break;
        }
    }
    sub_0200eb08((u16)g_arm9_02134984.f10);
    return r;
}
