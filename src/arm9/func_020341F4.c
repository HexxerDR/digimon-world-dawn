#include "types.h"

typedef struct { u16 a; u16 b; } P;

extern u8 g_arm9_02135A00[];
extern void func_arm9_020342E4(u8 *, u8 *);

void func_arm9_020341F4(u8 *p, u8 *a, u8 *b, u8 *c, u8 *d)
{
    *(u16 *)(p + 0x12c) = *(s32 *)(a + 4);
    func_arm9_020342E4(p + 0x12e, b);
    *(u16 *)(p + 0x134) = *(s32 *)(c + 4);
    func_arm9_020342E4(p + 0x136, d);
    ((P *)(p + 0x13c))[0] = ((P *)(a + 0x12c))[0];
    ((P *)(p + 0x13c))[1] = ((P *)(a + 0x12c))[1];
    ((P *)(p + 0x13c))[2] = ((P *)(a + 0x12c))[2];
    ((P *)(p + 0x13c))[3] = ((P *)(a + 0x12c))[3];
    ((P *)(p + 0x13c))[4] = ((P *)(c + 0x12c))[0];
    ((P *)(p + 0x13c))[5] = ((P *)(c + 0x12c))[1];
    ((P *)(p + 0x13c))[6] = ((P *)(c + 0x12c))[2];
    ((P *)(p + 0x13c))[7] = ((P *)(c + 0x12c))[3];
    func_arm9_020342E4(p + 0x15c, g_arm9_02135A00);
}
