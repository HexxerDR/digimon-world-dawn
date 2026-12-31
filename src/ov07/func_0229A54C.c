#include "types.h"
#include "ov07_i.h"

void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_0229A54C(u8 *p)
{
    func_0207AC54(*(s32 *)(*(u8 **)(p + 0x24) + 0x33c));
    if (*(s32 *)(p + 0x60) == -1) {
        return;
    }
    func_0202B404(*(s32 *)(p + 0x60));
    *(s32 *)(p + 0x60) = -1;
}
