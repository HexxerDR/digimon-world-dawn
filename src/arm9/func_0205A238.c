#include "types.h"
#include "arm9_d.h"

extern u8 g_arm9_0216FB80[];
extern u8 *func_arm9_02032AE4(s32);

void func_arm9_0205A238(s32 idx, s32 id, s16 a, s16 b)
{
    u8 *p = g_arm9_0216FB80 + idx * 0x28;
    u8 *e = func_arm9_02032AE4(id);

    *(s16 *)(g_arm9_0216FB80 + idx * 0x28) = a;
    *(s16 *)(p + 4) = a;
    *(s16 *)(p + 2) = *(s32 *)(e + 0x3c);
    *(s16 *)(p + 6) = *(s32 *)(e + 0x40);
    *(s16 *)(p + 0xa) = b;
    *(s16 *)(p + 8) = *(s16 *)(e + 0x44);
    *(s16 *)(p + 0xc) = *(s16 *)(e + 0x46);
    p[0x11] = 0xff;
    p[0x10] = 0xff;
    p[0x12] = *(s16 *)(e + 0x76);
    *(s32 *)(p + 0x14) = id;
    if (*(s16 *)(p + 4) == *(s16 *)(p + 2)) {
        p[0xe] = 0;
    } else {
        p[0xe] = 0x1e;
        *(s32 *)(p + 0x18) = 0;
        *(s16 *)(p + 0x1a) = *(s16 *)(p + 4);
        *(s16 *)(p + 0x1e) = *(s16 *)(p + 2) - *(s16 *)(p + 4);
        *(s32 *)(p + 0x1c) = *(s32 *)(p + 0x1c) / p[0xe];
    }
    if (*(s16 *)(p + 0xa) == *(s16 *)(p + 8)) {
        p[0xf] = 0;
    } else {
        p[0xf] = 0x1e;
        *(s32 *)(p + 0x20) = 0;
        *(s16 *)(p + 0x22) = *(s16 *)(p + 0xa);
        *(s16 *)(p + 0x26) = *(s16 *)(p + 8) - *(s16 *)(p + 0xa);
        *(s32 *)(p + 0x24) = *(s32 *)(p + 0x24) / p[0xf];
    }
}
