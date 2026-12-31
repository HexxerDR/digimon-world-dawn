#include "types.h"
#include "ov00_t.h"

extern void func_ov00_021FF6AC(s32);

void func_ov00_021FF5A0(void)
{
    s32 i = 0;
    do {
        func_ov00_021FF6AC(i);
        i++;
    } while (i < 0x30);
}
