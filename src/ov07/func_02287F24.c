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
} Desc02287F24;

typedef struct {
    u8 pad0[0xc];
    s32 c;
    s32 x10;
    s32 x14;
} Inf02287F24;

typedef struct {
    u8 pad0[0x48];
    s32 s48;
    u8 pad1[0x54 - 0x4c];
    Inf02287F24 *i54;
    Inf02287F24 *i58;
} Sub02287F24;

typedef struct {
    u8 pad[0x94];
    Sub02287F24 *sub;
} Root02287F24;

extern Root02287F24 *g_022A4780;

s32 sub_02002500(void);
void sub_02049f5c(Desc02287F24 *);
u32 sub_0207e2e4(s32, Inf02287F24 *);
void sub_0204cba0(s32, u16, s32);

void func_ov07_02287F24(void)
{
    Root02287F24 *root;
    Inf02287F24 *inf;
    Desc02287F24 d = {0};

    root = g_022A4780;
    inf = root->sub->i58;
    d.f04 = inf->x14;
    d.f08 = sub_02002500() + 0x3000;
    d.f14 = inf->x10;
    if (d.f14 >= 0x1000) {
        d.f14 = 0x1000;
    }
    sub_02049f5c(&d);
    inf = root->sub->i54;
    sub_0204cba0(0x60, sub_0207e2e4(root->sub->s48, inf) >> 1, inf->c);
}
