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
} Cfg0207EEE8;

extern u16 sub_0207ee70(void);
extern void sub_0204a3d0(void *);

void func_arm9_0207EEE8(s16 a, s16 b, s16 c, s16 d)
{
    Cfg0207EEE8 cfg;
    cfg.b0 = sub_0207ee70();
    cfg.h2 = 0;
    cfg.h4 = 0;
    cfg.h6 = a;
    cfg.h8 = b;
    cfg.ha = 0;
    cfg.hc = 0;
    cfg.he = c;
    cfg.h10 = d;
    cfg.w14 = 0;
    cfg.h18 = 0x20;
    cfg.h1a = 0x20;
    sub_0204a3d0(&cfg);
}
