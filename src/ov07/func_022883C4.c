#include "types.h"
#include "ov07_i.h"

void func_0202B7B8(s32);
void func_02077854(s32);

void func_ov07_022883C4(u8 *p)
{
    func_0202B7B8(*(s32 *)(p + 0x54));
    if (*(s32 *)(p + 0x3c) == -1) {
        return;
    }
    func_02077854(*(s32 *)(p + 0x3c));
    func_0202B7B8(*(s32 *)(p + 0x48));
}
