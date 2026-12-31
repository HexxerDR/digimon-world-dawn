#include "types.h"
#include "ov07_i.h"

void func_0207AC54(s32);
void func_0202B404(void);

void func_ov07_02286E3C(u8 *p)
{
    func_0207AC54(*(s32 *)(p + 0x78));
    *(s32 *)(p + 0x78) = -1;
    if (*(s32 *)(p + 0x4c) == -1) {
        return;
    }
    func_0202B404();
    *(s32 *)(p + 0x4c) = -1;
}
