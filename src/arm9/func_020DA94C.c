#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u8 pad6[6];
    u16 hc;
    u8 padE[2];
    s32 w10;
    s32 w14;
    u8 pad18[0x6c];
    u16 h84;
    u8 pad86[2];
    u16 h88;
    u16 h8a;
    u16 h8c;
} S020DA94C;

typedef struct {
    u16 a;
    u16 b;
    u16 c;
} A020DA94C;

extern S020DA94C g_arm9_021F81E0 __attribute__((aligned(4)));
extern s32 sub_020da9d0(void);

s32 func_arm9_020DA94C(s32 a, A020DA94C *p, u16 q)
{
    (g_arm9_021F81E0.w10 == 1) || (sub_02006fdc(), 0);
    sub_020da294(2);
    g_arm9_021F81E0.w14 = a;
    g_arm9_021F81E0.h4 = q;
    g_arm9_021F81E0.h84 = 0;
    g_arm9_021F81E0.hc = 0;
    g_arm9_021F81E0.h8c = p->c;
    g_arm9_021F81E0.h8a = p->b;
    g_arm9_021F81E0.h88 = p->a;
    if (sub_020da9d0() != 0) {
        return 1;
    }
    sub_020da294(9);
    return 0;
}


