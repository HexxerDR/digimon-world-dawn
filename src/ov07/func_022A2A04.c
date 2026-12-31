#include "types.h"
#include "ov07_i.h"

void func_0202B404(s32);
void func_021FD994(s32, s32, s32, s32);

void func_ov07_022A2A04(u8 *p)
{
    if (*(s32 *)(p + 0x44) != -1) {
        func_0202B404(*(s32 *)(p + 0x44));
        *(s32 *)(p + 0x44) = -1;
    }
    func_021FD994(0, 0, -1, 0);
}
