#include "types.h"
#include "ov07_i.h"

void func_0204C8AC(s16, s16, s16);
void func_0207AC54(s32);
void func_0202B404(s32);

void func_ov07_022989F8(u8 *p)
{
    func_0204C8AC(0x31, 6, 0);
    if (*(s32 *)(p + 0x58) != -1) {
        func_0202B404(*(s32 *)(p + 0x58));
        *(s32 *)(p + 0x58) = -1;
    }
    func_0207AC54(*(s32 *)(p + 0x9c));
}
