#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s32 w14;
    s16 h18;
    s16 h1a;
} Cfg02074B08;

typedef struct {
    u8 pad0[0xc];
    s32 wc;
    u8 pad10[0x1c];
    u8 *w2c;
    u8 *w30;
    s32 w34;
} G02074B08;

typedef struct {
    u8 pad[0x10];
    s32 w10;
} N02074B08;

extern G02074B08 g_arm9_02180F84;
extern void sub_0207d958_r(s32, void *, s32, s32);
extern void sub_0207d91c(s32, void *);
extern void sub_0204a3a4_r(Cfg02074B08 *);

void func_arm9_02074B08(void)
{
    Cfg02074B08 c;

    if (g_arm9_02180F84.w30 != 0) {
        sub_0207d958_r(0, g_arm9_02180F84.w30, 0, ((N02074B08 *)g_arm9_02180F84.w30)->w10);
    }
    if (g_arm9_02180F84.w2c != 0) {
        sub_0207d91c(0, g_arm9_02180F84.w2c);
    }
    if (g_arm9_02180F84.w34 != 0) {
        c.b0 = 0;
        c.h2 = 0;
        c.h4 = 0;
        c.h6 = 0;
        c.h8 = 0;
        c.ha = 0;
        c.hc = 0;
        c.he = 0x20;
        c.h10 = 0x20;
        c.w14 = g_arm9_02180F84.wc;
        c.h18 = 0x20;
        c.h1a = 0x20;
        sub_0204a3a4_r(&c);
    }
}
