#include "types.h"
#include "arm9_j.h"

extern u16 data_02139EC0[];
extern s32 sub_0205f4f4(u32);

s32 func_arm9_0205F56C(u32 a)
{
    u16 *b;
    s32 i;
    b = data_02139EC0;
    i = sub_0205f4f4(a);
    if (i != -1) {
        b[i] = 0xffff;
        return 1;
    }
    return 0;
}
