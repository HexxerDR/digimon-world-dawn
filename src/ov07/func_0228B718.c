#include "types.h"
#include "ov07_i.h"

void func_0207AC54(s32);

void func_ov07_0228B718(u8 *p)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        func_0207AC54(((s32 *)*(u8 **)(p + 0x1c))[i + 0x160 / 4]);
    }
}
