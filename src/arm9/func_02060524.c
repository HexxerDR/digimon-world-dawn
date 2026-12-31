#include "types.h"
#include "arm9_j.h"

extern u8 g_02170F38[];

void sub_020823e8(s32);
void sub_0204b99c(u8, u16);

void func_arm9_02060524(void)
{
    s32 h;
    h = *(s32 *)(g_02170F38 + 0x20);
    if (h == -1) {
        return;
    }
    sub_020823e8(h);
    *(s32 *)(g_02170F38 + 0x20) = -1;
    sub_0204b99c(4, *(u16 *)(g_02170F38 + 0xe));
}
