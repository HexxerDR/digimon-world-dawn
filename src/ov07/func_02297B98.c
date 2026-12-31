#include "types.h"
#include "ov07_i.h"

void func_02067514(s32, s32);
void *func_02082478(s32);

void func_ov07_02297B98(u8 *p)
{
    u8 *r;
    func_02067514(2, 0);
    r = func_02082478(*(s32 *)(p + 0x54));
    r[0x50] = 0x14;
}
