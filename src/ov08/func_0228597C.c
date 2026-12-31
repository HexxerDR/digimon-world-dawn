#include "types.h"
#include "ov08_x.h"

void func_0204F384(s32);
void func_0204F99C(s32);

void func_ov08_0228597C(u8 *p, s32 i)
{
    func_0204F384(((s8 *)(p + i))[0xCE]);
    func_0204F99C((p + i)[0xCA]);
    (p + i)[0xD2] = 0;
}
