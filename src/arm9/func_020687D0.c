#include "types.h"

typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    s8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg020687D0;

extern s8 g_arm9_0217EA10[];
extern s16 g_arm9_02119220[];
extern s32 sub_0204f510(Cfg020687D0 *);

s32 func_arm9_020687D0(s32 k, s32 flags, s32 a, s32 b)
{
    Cfg020687D0 c;
    s32 odd = flags & 1;

    if (odd != 0) {
        if (g_arm9_0217EA10[1] == -1) {
            return 0xff;
        }
    } else {
        if (g_arm9_0217EA10[0] == -1) {
            return 0xff;
        }
    }
    c.f0 = flags;
    c.f4 = a;
    c.f8 = b;
    c.fc = odd ? g_arm9_0217EA10[1] : g_arm9_0217EA10[0];
    c.f10 = g_arm9_02119220[k * 4];
    c.f14 = g_arm9_02119220[k * 4 + 1];
    c.f18 = g_arm9_02119220[k * 4 + 2];
    c.f1c = g_arm9_02119220[k * 4 + 3];
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0xffff;
    c.f26 = 0xffff;
    c.f28 = 0xffff;
    c.f2c = 0;
    return sub_0204f510(&c);
}
