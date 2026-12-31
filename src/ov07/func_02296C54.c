#include "types.h"
#include "ov07_i.h"

void func_0206A030(s32, s32);

void func_ov07_02296C54(u8 *p)
{
    s32 *sub = *(s32 **)(p + 0x24);
    func_0206A030(0, sub[0x1c4 / 4]);
}
