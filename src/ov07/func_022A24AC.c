#include "types.h"
#include "ov07_i.h"

void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_022A24AC(u8 *p)
{
    if (*(s32 *)(p + 0x40) != -1) {
        func_0202B404(*(s32 *)(p + 0x40));
        *(s32 *)(p + 0x40) = -1;
    }
    func_0207AC54(0xc);
    func_0207AC54(0xd);
}
