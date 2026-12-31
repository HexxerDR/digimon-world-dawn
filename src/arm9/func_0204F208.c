#include "types.h"
#include "arm9_ca.h"

extern u16 *sub_0204F4FC(u32);
extern void sub_0204f384(s32);

void func_arm9_0204F208(u32 key)
{
    s32 i = 0;
    do {
        u16 *p = sub_0204F4FC(i);
        u16 f = p[0];
        if ((f & 1) && !(f & 4) && (f & 0x10) && p[1] == key) {
            sub_0204f384(i);
        }
        i++;
    } while (i < 0x18);
}
