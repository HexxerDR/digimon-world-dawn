#include "types.h"
#include "arm9_j.h"

void func_arm9_02062B8C(u8 *p, u16 v)
{
    if (*(u32 *)(p + 0x24) & 1) {
        *(u16 *)(p + 0x74) = v;
    }
}
