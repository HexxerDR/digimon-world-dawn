#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02058E64(s32);

typedef struct {
    s32 c;
    s32 d;
} S02058F78;

typedef struct {
    S02058F78 cd;
    u16 e;
    u16 pad1;
    u16 f;
    u16 pad2;
} T02058F78;

void func_arm9_02058F78(s32 a, s32 b, T02058F78 s)
{
    u8 *p = func_arm9_02058E64(b);
    if (p != 0) {
        *(S02058F78 *)(p + 0x1c) = s.cd;
        *(u16 *)(p + 0x24) = s.e;
        *(u16 *)(p + 0x26) = s.f;
        *(u32 *)p |= 4;
        if (s.e < 0xffff)
            *(u32 *)p |= 0x200000;
        if (a == 1)
            *(u32 *)p |= 0x400000;
    }
}