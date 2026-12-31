#include "types.h"
#include "ov07_u.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    u16 f14;
    u16 f16;
} Desc0229A94C;

typedef struct {
    u8 pad0[0xc];
    s32 c;
    s32 x10;
    s32 x14;
} Inf0229A94C;

typedef struct {
    u8 pad0[0x48];
    s32 s48;
    u8 pad1[0x54 - 0x4c];
    Inf0229A94C *i54;
    Inf0229A94C *i58;
} Sub0229A94C;

typedef struct {
    u8 pad[0x24];
    Sub0229A94C *sub;
} Root0229A94C;

extern s32 g_022A4828[];

Root0229A94C *func_02082478(s32);
s32 sub_0200238c(void);
void sub_02049f5c(Desc0229A94C *);
u32 sub_0207e2e4(s32, Inf0229A94C *);
void sub_0204cba0(s32, u16, s32);

void func_ov07_0229A94C(void)
{
    Root0229A94C *root;
    Inf0229A94C *inf;

    root = func_02082478(g_022A4828[0]);
    {
        Desc0229A94C d = {0};

        inf = root->sub->i58;
        d.f04 = inf->x14;
        d.f08 = sub_0200238c() + 0x3000;
        d.f14 = inf->x10;
        if (d.f14 >= 0x1000) {
            d.f14 = 0x1000;
        }
        sub_02049f5c(&d);
    }
    inf = root->sub->i54;
    sub_0204cba0(0x60, sub_0207e2e4(root->sub->s48, inf) >> 1, inf->c);
}
