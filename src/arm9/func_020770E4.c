#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u8 pad12[2];
    s32 w14;
    s16 h18;
    s16 h1a;
} Cfg_020770E4;

extern void sub_0204a3a4(Cfg_020770E4 *);

void func_arm9_020770E4(void)
{
    Cfg_020770E4 c;
    c.b0 = 2;
    c.h2 = 0;
    c.h4 = 0;
    c.h6 = 0;
    c.h8 = 2;
    c.ha = 0;
    c.hc = 0;
    c.he = 0x20;
    c.h10 = 2;
    c.w14 = 0;
    c.h18 = 0x20;
    c.h1a = 0x20;
    sub_0204a3a4(&c);
}
