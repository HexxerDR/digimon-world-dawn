#include "types.h"
#include "ov07_i.h"

void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_022A198C(u8 *p)
{
    if (*(s32 *)(p + 0x34) != -1) {
        func_0202B404(*(s32 *)(p + 0x34));
        *(s32 *)(p + 0x34) = -1;
    }
    func_0207AC54(3);
    func_0207AC54(4);
}
