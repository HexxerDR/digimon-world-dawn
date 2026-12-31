#include "types.h"
#include "ov07_u.h"

void func_0204C8AC(s16, s16, s16);
void func_0202B404(s32);
void func_0207AC54(s32);

void func_ov07_02298DF0(u8 *p)
{
    func_0204C8AC(0x37, 5, 0);
    if (*(s32 *)(p + 0x58) != -1) {
        func_0202B404(*(s32 *)(p + 0x58));
        *(s32 *)(p + 0x58) = -1;
    }
    func_0207AC54(*(s32 *)(*(u8 **)(p + 0x24) + 0x34c));
}
