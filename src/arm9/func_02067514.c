#include "types.h"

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
} Cfg;

extern void sub_0204a3d0(Cfg *);
extern void sub_0204a3a4(Cfg *);

void func_arm9_02067514(u8 a, u32 f)
{
    Cfg c;
    c.b0 = a;
    c.h2 = 0;
    c.h4 = 0;
    c.h6 = 0x12;
    c.h8 = 0xf;
    c.ha = 0;
    c.hc = 0;
    c.he = 0xc;
    c.h10 = 4;
    c.w14 = 0;
    c.h18 = 0x20;
    c.h1a = 0x20;
    if ((f & 1) != 0) {
        sub_0204a3d0(&c);
    } else {
        sub_0204a3a4(&c);
    }
}
