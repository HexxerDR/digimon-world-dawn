#include "types.h"
#include "ov07_u.h"

void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_0229CF24(u8 *p)
{
    func_0207AC54(1);
    func_0207AC54(2);
    func_0207AC54(3);
    func_0207AC54(4);
    func_0207AC54(5);
    if (*(s32 *)(p + 0x48) == -1) {
        return;
    }
    func_0202B404(*(s32 *)(p + 0x48));
    *(s32 *)(p + 0x48) = -1;
}
