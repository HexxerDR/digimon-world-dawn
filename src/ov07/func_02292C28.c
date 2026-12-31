#include "types.h"
#include "ov07_i.h"

void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_02292C28(u8 *p)
{
    if (*(s32 *)(p + 0x30) != -1) {
        func_0202B404(*(s32 *)(p + 0x30));
        *(s32 *)(p + 0x30) = -1;
    }
    func_0207AC54(0);
    func_0207AC54(1);
    func_0207AC54(2);
}
