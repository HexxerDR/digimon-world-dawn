#include "types.h"
#include "ov07_i.h"

void func_0202B404(s32);

void func_ov07_0228B350(u8 *p)
{
    if (*(s32 *)(p + 0x4c) == -1) {
        return;
    }
    func_0202B404(*(s32 *)(p + 0x4c));
    *(s32 *)(p + 0x4c) = -1;
}
