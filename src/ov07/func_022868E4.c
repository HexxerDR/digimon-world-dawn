#include "types.h"
#include "ov07_u.h"

void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_022868E4(u8 *p)
{
    func_0207AC54(*(s32 *)(p + 0x6c));
    *(s32 *)(p + 0x6c) = -1;
    func_0207AC54(*(s32 *)(p + 0x70));
    *(s32 *)(p + 0x70) = -1;
    if (*(s32 *)(p + 0x48) == -1) {
        return;
    }
    func_0202B404(*(s32 *)(p + 0x48));
    *(s32 *)(p + 0x48) = -1;
}
