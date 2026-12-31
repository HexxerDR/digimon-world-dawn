#include "types.h"
#include "ov00_t.h"

extern void func_ov00_021FF5C0(s32);

void func_ov00_021FF580(void)
{
    s32 i = 0;
    do {
        func_ov00_021FF5C0(i);
        i++;
    } while (i < 0x30);
}
