#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[4];
    s16 h8;
    u8 padA[0x22];
    s32 w2c;
} S020DB47C;

extern S020DB47C g_arm9_021F81E0;
extern void sub_02006e00(u16 *);
extern s32 sub_020db53c(s32);

s32 func_arm9_020DB47C(void)
{
    u16 t[3];
    s32 r;
    s32 s;
    sub_02006e00(t);
    s = *(s32 *)0x027ffc3c;
    s = t[0] + s + t[1] + t[2];
    g_arm9_021F81E0.w2c = s * 0x10dcd + 0x3039;
    g_arm9_021F81E0.h8 = 0;
    g_arm9_021F81E0.h2 = 0x65;
    sub_020da294(3);
    r = sub_020db53c(1);
    if (r == 0x18) {
        sub_020da2f8(0x18);
        sub_020da294(9);
        return 0;
    }
    if (r == 2) {
        return 1;
    }
    sub_020da2f8(r);
    sub_020da294(9);
    return 0;
}

