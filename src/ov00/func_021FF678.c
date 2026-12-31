#include "types.h"
#include "ov00_t.h"

extern u8 D_022161F4[];
extern u8 D_02217274[];

void func_ov00_021FF678(u32 i)
{
    if (i >= 0x30) {
        return;
    }
    if (*(u32 *)(D_022161F4 + i * 0x58 + 0x20) & 1) {
        D_02217274[i] = 1;
    }
}
