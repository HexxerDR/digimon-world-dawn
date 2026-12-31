#include "types.h"
#include "ov07_i.h"

void func_0202B7D4(s32);
void func_02077880(s32);

void func_ov07_022863A8(u8 *p)
{
    func_0202B7D4(*(s32 *)(p + 0x44));
    if (*(s32 *)(p + 0x3c) == -1) {
        return;
    }
    func_02077880(*(s32 *)(p + 0x3c));
    func_0202B7D4(*(s32 *)(p + 0x48));
}
