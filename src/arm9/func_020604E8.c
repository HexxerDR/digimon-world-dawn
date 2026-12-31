#include "types.h"
#include "arm9_j.h"

extern u8 g_02170F38[];

void sub_020823e8(s32);
void sub_0204b934(u8, u16);

void func_arm9_020604E8(void)
{
    s32 h;
    h = *(s32 *)(g_02170F38 + 0x1c);
    if (h == -1) {
        return;
    }
    sub_020823e8(h);
    *(s32 *)(g_02170F38 + 0x1c) = -1;
    sub_0204b934(4, *(u16 *)(g_02170F38 + 0x12));
}
