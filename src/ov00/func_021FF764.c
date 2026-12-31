#include "types.h"
#include "ov00_t.h"

extern u8 D_02215174[];
extern u8 D_022172A4[];

void func_ov00_021FF764(u32 i)
{
    if (i >= 0x30) {
        return;
    }
    if (*(u32 *)(D_02215174 + i * 0x58 + 0x20) & 1) {
        D_022172A4[i] = 1;
    }
}
