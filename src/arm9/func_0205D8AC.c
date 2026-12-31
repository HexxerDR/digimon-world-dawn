#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x4c];
    s32 w4c;
    s16 h50;
} O0205D8AC;

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
    s16 h54;
    s16 h56;
    s16 h58;
    s16 h5a;
    s16 h5c;
} R0205D8AC;

extern s16 g_arm9_02119180[];
extern void sub_0205dbc4(void);
extern void sub_0207a6a4(u16, s16, s16, u16, u16, s32);
extern void sub_0207c21c(s32, s32);
extern void sub_0207d260(s32, u16);
extern void sub_0207c034(s32, s16, s32);
extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern void sub_0202b93c(s32, s32, s32, s32, s32, s32);
extern R0205D8AC *func_arm9_02082478(s32);
extern void sub_0207d320(u16, u16);

void func_arm9_0205D8AC(O0205D8AC *o)
{
    R0205D8AC *r;
    s32 i;
    s32 j;

    sub_0207a6a4(0x1f9, 0xa4, 0x32, 0, 0, 5);
    sub_0207a6a4(0x1f9, 0xb0, 0x54, 0, 0, 4);
    sub_0207a6a4(0x1f9, 0xd8, 0x54, 0, 0, 3);
    sub_0207a6a4(0x1f9, 0xe4, 0x32, 0, 0, 2);
    sub_0207a6a4(0x1f9, 0xc4, 0x1c, 0, 0, 1);
    sub_0207c21c(1, 0x10);
    sub_0207c21c(2, 0x10);
    sub_0207c21c(3, 0x10);
    sub_0207c21c(4, 0x10);
    sub_0207c21c(5, 0x10);
    sub_0207d260(1, 0);
    sub_0207d260(2, 0);
    sub_0207d260(3, 0);
    sub_0207d260(4, 0);
    sub_0207d260(5, 0);
    sub_0207c034(1, 0, -1);
    sub_0207c034(2, 6, -1);
    sub_0207c034(3, 0xc, -1);
    sub_0207c034(4, 9, -1);
    sub_0207c034(5, 5, -1);
    o->w4c = sub_0202a7c4(0x38, o->h50, sub_0205dbc4);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(g_arm9_02119180[j], g_arm9_02119180[j + 1], g_arm9_02119180[j + 2], g_arm9_02119180[j + 3], 0, o->w4c);
        i = i + 1;
        j = j + 4;
    } while (i < 4);
    r = func_arm9_02082478(o->w4c);
    r->h50 = 0;
    r->h52 = 1;
    r->h54 = 2;
    r->h56 = 3;
    r->h58 = 4;
    sub_0207d320(1, r->h50 + 0x40);
    sub_0207d320(2, r->h52 + 0x40);
    sub_0207d320(3, r->h54 + 0x40);
    sub_0207d320(4, r->h56 + 0x40);
    sub_0207d320(5, r->h58 + 0x40);
    r->h5a = 0;
    r->h5c = 0;
}
