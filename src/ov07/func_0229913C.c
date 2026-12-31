#include "types.h"
#include "ov07_i.h"

void func_0204C8AC(s16, s16, s16);
void func_0202B404(s32);

void func_ov07_0229913C(u8 *p)
{
    func_0204C8AC(0x37, 4, 0);
    if (*(s32 *)(p + 0x5c) == -1) {
        return;
    }
    func_0202B404(*(s32 *)(p + 0x5c));
    *(s32 *)(p + 0x5c) = -1;
}
